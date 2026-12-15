#include "logtramas.h"

#include <QFile>
#include <QHash>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QMap>
#include <QRegularExpression>
#include <QTextStream>
#include <algorithm>
#include <cmath>
#include <limits>

namespace {
const double kNan = std::numeric_limits<double>::quiet_NaN();
const QRegularExpression &reEtiqueta()
{
    // «SSTM:t,…» (tramas con dos puntos) o «GUCTL,tick,…» (estilo NMEA, ya sin el '$')
    static const QRegularExpression re("^([A-Za-z][A-Za-z0-9_]{1,11})[:,](.*)$");
    return re;
}

// Número decimal o hexadecimal («0x01FF»)
double aNumero(const QString &texto, bool *ok)
{
    const QString v = texto.trimmed();
    if (v.startsWith("0x", Qt::CaseInsensitive))
        return double(v.mid(2).toULongLong(ok, 16));
    return v.toDouble(ok);
}

// Quita el '$' y comprueba el checksum NMEA opcional «*hh». Devuelve 0 si no lleva, 1 si es correcto, -1 si no
int limpiarLinea(QString &l)
{
    if (l.startsWith('$'))
        l.remove(0, 1);
    const int asterisco = l.lastIndexOf('*');
    if (asterisco <= 0 || asterisco != l.size() - 3)
        return 0;
    bool okHex = false;
    const int esperado = l.mid(asterisco + 1).toInt(&okHex, 16);
    int x = 0;
    for (int i = 0; i < asterisco; ++i)
        x ^= l.at(i).toLatin1();
    l.truncate(asterisco);
    return okHex && x == esperado ? 1 : -1;
}

// Lazos de GRIFO_TUNING_LOOP
QString nombreLazo(const QString &v)
{
    static const QHash<QString, QString> n = {
        {"0", "rueda izquierda"}, {"1", "rueda derecha"}, {"2", "velocidad"}, {"3", "dirección"},
        {"10", "rate de roll"}, {"11", "rate de pitch"}, {"12", "rate de yaw"},
        {"13", "ángulo de roll"}, {"14", "ángulo de pitch"}};
    return n.value(v, "lazo " + v);
}

// Texto legible de una trama asíncrona
QString textoEvento(const FormatoTramas::Trama *def, const QString &etiqueta, const QStringList &v)
{
    const QString tipo = etiqueta.right(3);
    auto c = [&](int i) { return v.value(i).trimmed(); };
    auto resultado = [&](int i) { return c(i).isEmpty() || c(i) == "0" ? QString() : QString(" · RECHAZADO (%1)").arg(c(i)); };
    if (tipo == "EVT")
        return c(1).isEmpty() ? "Evento " + c(0) : c(1);
    if (tipo == "PAR")
        return QString("Parámetro %1 = %2").arg(c(0), c(1)) + resultado(2);
    if (tipo == "CMD") {
        // Los MAV_CMD que usa GRIFO (ICD 4)
        static const QHash<QString, QString> nombres = {
            {"176", "Cambiar modo"}, {"400", "Armar / desarmar"}, {"300", "Iniciar misión"}, {"252", "Pausar / seguir"},
            {"20", "Volver a Home"}, {"183", "Mover servo"}, {"512", "Pedir mensaje"}};
        const QString n = nombres.value(c(0));
        return QString("Comando %1%2 (%3, %4)").arg(c(0), n.isEmpty() ? QString() : " · " + n, c(1), c(2)) + resultado(3);
    }
    if (tipo == "MIS")
        return QString("Misión recibida: %1 waypoints, CRC %2").arg(c(0), c(1)) + resultado(2);
    if (tipo == "WPT")
        return QString("Waypoint %1: %2, %3").arg(c(0), c(1), c(2));
    if (tipo == "REF")
        return c(2) == "255" ? QString("Prueba %1: fin del bypass").arg(c(0))
                             : QString("Prueba %1: %2 → consigna %3").arg(c(0), nombreLazo(c(2)), c(3))
                                   + (c(4).toDouble() != 0 ? QString(" (avance %1 m/s)").arg(c(4)) : QString());
    if (tipo == "HDR")
        return QString("Log abierto · firmware %1 · %2 Hz · %3").arg(c(0), c(1), c(2));
    QStringList partes;
    for (int i = 0; i < v.size(); ++i) {
        const QString nombre = def && i + 1 < def->campos.size() ? def->campos[i + 1] : QString("c%1").arg(i + 2);
        partes << nombre + "=" + c(i);
    }
    return (def && !def->descripcion.isEmpty() ? def->descripcion : etiqueta) + ": " + partes.join(", ");
}

// Pone el tiempo desde 0 y calcula la frecuencia de la tabla
void cerrarTiempo(TablaLog &tabla, int columnaTiempo, double escala, const QString &origen)
{
    const int n = tabla.cols.isEmpty() ? 0 : tabla.cols[0].size();
    tabla.t.resize(n);
    const double t0 = (columnaTiempo >= 0 && n) ? tabla.cols[columnaTiempo][0] : 0.0;
    for (int i = 0; i < n; ++i)
        tabla.t[i] = columnaTiempo >= 0 ? (tabla.cols[columnaTiempo][i] - t0) * escala : i * 0.01;
    tabla.origenTiempo = columnaTiempo >= 0 ? origen : QString("sin columna de tiempo: se supone 100 Hz");
}
} // namespace

bool FormatoTramas::cargar(const QString &rutaArchivo, QString *error)
{
    QFile f(rutaArchivo);
    if (!f.open(QIODevice::ReadOnly)) {
        if (error)
            *error = f.errorString();
        return false;
    }
    if (!cargarJson(f.readAll(), error))
        return false;
    ruta = rutaArchivo;
    return true;
}

const FormatoTramas &FormatoTramas::grifoUgv()
{
    static const FormatoTramas f = [] {
        FormatoTramas r;
        QFile q(":/formatos/grifo_ugv.json");
        if (q.open(QIODevice::ReadOnly))
            r.cargarJson(q.readAll());
        r.ruta = QString();   // incluido en el programa
        return r;
    }();
    return f;
}

bool FormatoTramas::cargarJson(const QByteArray &json, QString *error)
{
    QJsonParseError pe;
    const QJsonDocument doc = QJsonDocument::fromJson(json, &pe);
    if (!doc.isObject()) {
        if (error)
            *error = "JSON no válido: " + pe.errorString();
        return false;
    }
    const QJsonObject o = doc.object();
    *this = FormatoTramas();
    nombre = o.value("nombre").toString();
    escalaTiempo = o.value("escala_tiempo").toDouble(1.0);
    if (escalaTiempo <= 0)
        escalaTiempo = 1.0;
    for (const QJsonValue &v : o.value("tramas").toArray()) {
        const QJsonObject t = v.toObject();
        Trama tr;
        tr.etiqueta = t.value("etiqueta").toString();
        tr.descripcion = t.value("descripcion").toString();
        tr.tipo = t.value("tipo").toString();
        for (const QJsonValue &c : t.value("campos").toArray())
            tr.campos << c.toString();
        for (const QJsonValue &c : t.value("unidades").toArray())
            tr.unidades << c.toString();
        if (!tr.etiqueta.isEmpty())
            tramas << tr;
    }
    const QJsonObject tray = o.value("trayectoria").toObject();
    lat = tray.value("lat").toString();
    lon = tray.value("lon").toString();
    alt = tray.value("alt").toString();
    for (const QJsonValue &v : o.value("reporte").toArray()) {
        const QJsonObject fo = v.toObject();
        FiguraReporte fig;
        fig.titulo = fo.value("titulo").toString();
        fig.tipo = fo.value("tipo").toString();
        for (const QJsonValue &g : fo.value("graficas").toArray()) {
            QStringList vars;
            if (g.isArray())
                for (const QJsonValue &x : g.toArray())
                    vars << x.toString();
            else
                vars << g.toString();
            fig.graficas << vars;
        }
        reporte << fig;
    }
    return true;
}

const FormatoTramas::Trama *FormatoTramas::buscar(const QString &etiqueta) const
{
    for (const Trama &t : tramas)
        if (t.etiqueta == etiqueta)
            return &t;
    return nullptr;
}

bool LogTramas::esDeTramas(const QString &ruta)
{
    QFile f(ruta);
    if (!f.open(QIODevice::ReadOnly | QIODevice::Text))
        return false;
    QTextStream in(&f);
    for (int i = 0; i < 20 && !in.atEnd(); ++i) {
        const QString l = in.readLine().trimmed();
        if (l.isEmpty() || l.startsWith('#'))
            continue;
        QString limpia = l;
        limpiarLinea(limpia);
        return reEtiqueta().match(limpia).hasMatch();
    }
    return false;
}

QStringList LogTramas::etiquetas(const QString &ruta, int lineas)
{
    QStringList r;
    QFile f(ruta);
    if (!f.open(QIODevice::ReadOnly | QIODevice::Text))
        return r;
    QTextStream in(&f);
    for (int i = 0; i < lineas && !in.atEnd(); ++i) {
        QString l = in.readLine().trimmed();
        if (l.isEmpty() || l.startsWith('#'))
            continue;
        limpiarLinea(l);
        const QRegularExpressionMatch m = reEtiqueta().match(l);
        if (m.hasMatch() && !r.contains(m.captured(1)))
            r << m.captured(1);
    }
    return r;
}

FormatoTramas LogTramas::formatoPara(const QString &ruta, const FormatoTramas &elegido)
{
    const QStringList et = etiquetas(ruta);
    auto encaja = [&](const FormatoTramas &f) {
        for (const QString &e : et)
            if (f.buscar(e))
                return true;
        return false;
    };
    if (!elegido.vacio() && encaja(elegido))
        return elegido;
    if (encaja(FormatoTramas::grifoUgv()))
        return FormatoTramas::grifoUgv();
    return elegido;
}

bool LogTramas::cargar(const QString &ruta, const FormatoTramas &formato, TablaLog &tabla, QString *error)
{
    QFile f(ruta);
    if (!f.open(QIODevice::ReadOnly | QIODevice::Text)) {
        if (error)
            *error = f.errorString();
        return false;
    }
    // 1) Leer cada trama por separado. El número de campos de cada etiqueta es el más frecuente
    //    (las tramas cortadas o de arranque se descartan).
    struct Filas { QVector<QVector<double>> filas; QHash<int, int> cuentaCampos; };
    QMap<QString, Filas> porEtiqueta;
    QVector<EventoLog> eventos;   // tiempo aún en las unidades del archivo
    QVector<double> tiemposEventos;
    int malasChecksum = 0, malasOtras = 0, conChecksum = 0, malasCampos = 0;
    QTextStream in(&f);
    while (!in.atEnd()) {
        QString l = in.readLine().trimmed();
        if (l.isEmpty() || l.startsWith('#'))
            continue;
        // Checksum opcional al estilo NMEA: «…*hh» = XOR de los caracteres entre el '$' y el '*'
        const int cs = limpiarLinea(l);
        if (cs < 0) {
            ++malasChecksum;
            continue;
        }
        if (cs > 0)
            ++conChecksum;
        const QRegularExpressionMatch m = reEtiqueta().match(l);
        if (!m.hasMatch()) {
            ++malasOtras;
            continue;
        }
        const QStringList partes = m.captured(2).split(',');
        const FormatoTramas::Trama *defLinea = formato.buscar(m.captured(1));
        if (defLinea && defLinea->asincrona()) {
            // Trama asíncrona: basta con que el tiempo sea un número; el resto puede ser texto
            bool okT = false;
            const double t = aNumero(partes.value(0), &okT);
            if (!okT || (!defLinea->campos.isEmpty() && partes.size() != defLinea->campos.size())) {
                ++malasOtras;
                continue;
            }
            EventoLog ev;
            ev.etiqueta = m.captured(1);
            ev.campos = partes.mid(1);
            ev.texto = textoEvento(defLinea, ev.etiqueta, ev.campos);
            eventos << ev;
            tiemposEventos << t;
            continue;
        }
        QVector<double> fila(partes.size());
        bool ok = true;
        for (int i = 0; i < partes.size() && ok; ++i)
            fila[i] = aNumero(partes[i], &ok);
        if (!ok) {
            ++malasOtras;   // un campo dañado (ruido en la línea serie): se descarta solo esta trama
            continue;
        }
        Filas &fs = porEtiqueta[m.captured(1)];
        fs.filas << fila;
        fs.cuentaCampos[fila.size()]++;
    }
    if (porEtiqueta.isEmpty()) {
        if (error)
            *error = "No hay tramas numéricas con etiqueta (ETIQUETA:t,valor,… o $ETIQ,t,valor,…*hh).";
        return false;
    }

    struct Serie { QString etiqueta; int campos = 0; QVector<QVector<double>> filas; };
    QVector<Serie> series;
    for (auto it = porEtiqueta.begin(); it != porEtiqueta.end(); ++it) {
        Serie s;
        s.etiqueta = it.key();
        int mejor = 0;
        for (auto c = it->cuentaCampos.begin(); c != it->cuentaCampos.end(); ++c)
            if (c.value() > mejor) {
                mejor = c.value();
                s.campos = c.key();
            }
        for (const QVector<double> &fila : it->filas) {
            if (fila.size() == s.campos)
                s.filas << fila;
            else
                ++malasCampos;   // trama cortada o con campos de más
        }
        // Ordenar por tiempo (por si el registro se reinició a mitad)
        std::stable_sort(s.filas.begin(), s.filas.end(),
                         [](const QVector<double> &a, const QVector<double> &b) { return a[0] < b[0]; });
        series << s;
    }
    // 2) La trama más frecuente marca las filas de la tabla
    int base = 0;
    for (int i = 1; i < series.size(); ++i)
        if (series[i].filas.size() > series[base].filas.size())
            base = i;
    std::swap(series[0], series[base]);

    tabla = TablaLog();
    QStringList resumen;
    const double durBase = series[0].filas.isEmpty() ? 0
                                                     : (series[0].filas.last()[0] - series[0].filas.first()[0]) * formato.escalaTiempo;
    tabla.nombres << "t_s";
    tabla.unidades << "s";
    for (const Serie &s : series) {
        const FormatoTramas::Trama *def = formato.buscar(s.etiqueta);
        for (int c = 1; c < s.campos; ++c) {
            const QString campo = (def && c < def->campos.size() && !def->campos[c].isEmpty()) ? def->campos[c]
                                                                                              : QString("c%1").arg(c + 1);
            tabla.nombres << s.etiqueta + "." + campo;
            tabla.unidades << ((def && c < def->unidades.size()) ? def->unidades[c] : QString());
        }
        const double hz = durBase > 0 ? s.filas.size() / durBase : 0;
        resumen << QString("%1 %2 Hz").arg(s.etiqueta).arg(hz, 0, 'f', hz < 2 ? 1 : 0);
    }
    const QVector<QVector<double>> &filasBase = series[0].filas;
    const int n = filasBase.size();
    tabla.cols.resize(tabla.nombres.size());
    for (QVector<double> &c : tabla.cols)
        c.resize(n);
    int col = 1;
    for (const Serie &s : series) {
        int k = -1;   // última fila de esta trama con tiempo <= el de la fila base
        for (int i = 0; i < n; ++i) {
            const double tb = filasBase[i][0];
            while (k + 1 < s.filas.size() && s.filas[k + 1][0] <= tb + 1e-6)
                ++k;
            for (int c = 1; c < s.campos; ++c)
                tabla.cols[col + c - 1][i] = k >= 0 ? s.filas[k][c] : kNan;
        }
        col += s.campos - 1;
    }
    const double escala = formato.escalaTiempo;
    for (int i = 0; i < n; ++i)
        tabla.cols[0][i] = filasBase[i][0] * escala;
    cerrarTiempo(tabla, 0, 1.0, escala == 1.0 ? QString("primer campo de cada trama (s)")
                                              : QString("primer campo de cada trama × %1 s").arg(escala));
    // Eventos y waypoints, en la misma escala de tiempo que la tabla. Si hay eventos antes de la
    // primera trama numérica (cabecera, parámetros), el cero del log pasa a ser el primer evento.
    double t0 = n ? tabla.cols[0][0] : 0.0;
    for (double te : tiemposEventos)
        t0 = std::min(t0, te * escala);
    if (n && t0 < tabla.cols[0][0])
        for (double &tt : tabla.t)
            tt += tabla.cols[0][0] - t0;
    for (int i = 0; i < eventos.size(); ++i)
        eventos[i].t = tiemposEventos[i] * escala - t0;
    std::stable_sort(eventos.begin(), eventos.end(), [](const EventoLog &a, const EventoLog &b) { return a.t < b.t; });
    for (const EventoLog &ev : eventos) {
        const FormatoTramas::Trama *def = formato.buscar(ev.etiqueta);
        if (def && def->tipo == "waypoint") {
            const int iSeq = def->campos.indexOf("seq") - 1, iLat = def->campos.indexOf("lat") - 1,
                      iLon = def->campos.indexOf("lon") - 1, iRad = def->campos.indexOf("radio") - 1;
            WaypointLog w;
            w.seq = ev.campos.value(iSeq).toInt();
            w.lat = ev.campos.value(iLat).toDouble();
            w.lon = ev.campos.value(iLon).toDouble();
            w.radio = ev.campos.value(iRad).toDouble();
            if (w.seq == 0)
                tabla.waypoints.clear();   // una misión nueva empieza por el Home
            tabla.waypoints << w;
        } else {
            tabla.eventos << ev;
        }
    }
    tabla.descripcion = QString("%1 tramas: %2").arg(series.size()).arg(resumen.join(", "));
    const int descartadas = malasChecksum + malasOtras + malasCampos;
    tabla.descartadas = descartadas;
    tabla.descripcion += descartadas
        ? QString(" · %1 tramas descartadas (%2 por checksum, %3 cortadas, %4 con campos dañados)")
              .arg(descartadas).arg(malasChecksum).arg(malasCampos).arg(malasOtras)
        : QString(" · ninguna trama descartada");
    if (conChecksum)
        tabla.descripcion += QString(" · %1 con checksum OK").arg(conChecksum);
    if (!tabla.eventos.isEmpty() || !tabla.waypoints.isEmpty())
        tabla.descripcion += QString(" · %1 eventos, %2 waypoints").arg(tabla.eventos.size()).arg(tabla.waypoints.size());
    if (!formato.nombre.isEmpty())
        tabla.descripcion += " · formato «" + formato.nombre + "»";
    else
        tabla.descripcion += " · sin definición (campos c2, c3…)";
    return true;
}

bool LogTramas::cargarCsv(const QString &ruta, TablaLog &tabla, QString *error)
{
    QFile f(ruta);
    if (!f.open(QIODevice::ReadOnly | QIODevice::Text)) {
        if (error)
            *error = f.errorString();
        return false;
    }
    QTextStream in(&f);
    tabla = TablaLog();
    QChar sep = ',';
    while (!in.atEnd()) {
        const QString linea = in.readLine().trimmed();
        if (linea.isEmpty() || linea.startsWith('#'))
            continue;   // comentarios: versión del firmware, ganancias, fecha…
        if (tabla.nombres.isEmpty()) {
            sep = linea.count(';') > linea.count(',') ? QChar(';') : QChar(',');
            for (QString nombre : linea.split(sep))
                tabla.nombres << nombre.trimmed().remove('"');
            tabla.cols.resize(tabla.nombres.size());
            continue;
        }
        const QStringList partes = linea.split(sep);
        if (partes.size() != tabla.nombres.size())
            continue;   // línea cortada (p. ej. la última si se cortó la alimentación)
        for (int i = 0; i < partes.size(); ++i) {
            bool ok = false;
            const double v = partes[i].trimmed().toDouble(&ok);
            tabla.cols[i] << (ok ? v : kNan);
        }
    }
    if (tabla.nombres.isEmpty() || tabla.cols.isEmpty() || tabla.cols[0].isEmpty()) {
        if (error)
            *error = "El archivo no tiene encabezado o no tiene datos.";
        return false;
    }
    for (int i = 0; i < tabla.nombres.size(); ++i)
        tabla.unidades << QString();
    // Eje de tiempo: t_s / t en segundos, tick (10 ms, ICD 4.6) o time_boot_ms
    const struct { const char *nombre; double escala; } candidatos[] = {
        {"t_s", 1.0}, {"t", 1.0}, {"tick", 0.01}, {"ticks", 0.01}, {"time_boot_ms", 0.001}};
    for (const auto &c : candidatos) {
        const int k = tabla.columna(c.nombre);
        if (k >= 0) {
            cerrarTiempo(tabla, k, c.escala, c.nombre);
            tabla.descripcion = "CSV";
            return true;
        }
    }
    cerrarTiempo(tabla, -1, 1.0, QString());
    tabla.descripcion = "CSV";
    return true;
}
