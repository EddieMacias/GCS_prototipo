#include "checklistmision.h"
#include "tema.h"

#include "saludsistema.h"

#include <QCheckBox>
#include <QComboBox>
#include <QCryptographicHash>
#include <QDoubleSpinBox>
#include <QGroupBox>
#include <QMap>
#include <QSettings>
#include <QSpinBox>
#include <QTimer>
#include <QWidget>
#include <cmath>
#include <algorithm>

namespace {
// Rangos válidos de los umbrales (los mismos que las casillas de la pestaña Checklist).
// Un ajuste corrupto no puede dejar el mínimo de satélites en 0 ni la batería mínima en 0 V.
constexpr int kMinSatelitesMin = 4, kMinSatelitesMax = 30, kMinSatelitesDefecto = 6;
constexpr double kMinVoltajeMin = 3.0, kMinVoltajeMax = 60.0, kMinVoltajeDefecto = 11.1;
const int kEsperaAckMs = 3000;        // sin confirmación en 3 s → envío fallido
const int kTelemetriaVieja = 3000;    // GPS / batería sin actualizar en 3 s → no vale
const int kOrigenViejo = 15000;       // GPS_GLOBAL_ORIGIN llega cada 5 s: sin él en 15 s → no vale
}

ChecklistMision::ChecklistMision(SaludSistema *salud, QObject *parent)
    : QObject(parent), m_salud(salud)
{
    m_estados.resize(NumPuntos);
    m_estados[Sensores].titulo            = "Sensores en verde (Estado del sistema)";
    m_estados[Home].titulo                = "Home fijado";
    m_estados[Waypoints].titulo           = "Waypoints recibidos por el vehículo";
    m_estados[Plataforma].titulo          = "Plataforma recibida (geometría, motores…)";
    m_estados[Ganancias].titulo           = "Ganancias de los controladores recibidas";
    m_estados[Seguridad].titulo           = "Límites y failsafe recibidos";
    m_estados[GananciasBloqueadas].titulo = "Ganancias validadas y bloqueadas";
    m_estados[Gps].titulo                 = "GPS con fix 3D o mejor";
    m_estados[Origen].titulo              = "Origen WP0 fijado por el vehículo";
    m_estados[Bateria].titulo             = "Batería sobre el mínimo";
    m_envios.resize(NumEnvios);

    QSettings ajustes;
    bool ok = false;
    const int sat = ajustes.value("checklist/minSatelites", kMinSatelitesDefecto).toInt(&ok);
    m_minSatelites = ok ? std::clamp(sat, kMinSatelitesMin, kMinSatelitesMax) : kMinSatelitesDefecto;
    const double volt = ajustes.value("checklist/minVoltaje", kMinVoltajeDefecto).toDouble(&ok);
    m_minVoltaje = (ok && std::isfinite(volt)) ? std::clamp(volt, kMinVoltajeMin, kMinVoltajeMax) : kMinVoltajeDefecto;
    m_exigirRtk = ajustes.value("checklist/exigirRtkFixed", false).toBool();

    // Se revisa con el mismo ritmo que System Health (5 veces por segundo)
    connect(salud, &SaludSistema::actualizado, this, &ChecklistMision::evaluar);
}

QString ChecklistMision::nombreEnvio(int envio)
{
    switch (envio) {
    case EnvWaypoints:  return "Waypoints";
    case EnvPlataforma: return "Plataforma";
    case EnvGanancias:  return "Ganancias";
    default:            return "Límites y failsafe";
    }
}

bool ChecklistMision::todoOk() const
{
    for (const Estado &e : m_estados)
        if (!e.ok)
            return false;
    return true;
}

void ChecklistMision::setMinSatelites(int n)
{
    m_minSatelites = std::clamp(n, kMinSatelitesMin, kMinSatelitesMax);
    QSettings().setValue("checklist/minSatelites", m_minSatelites);
    evaluar();
}

void ChecklistMision::setExigirRtkFixed(bool exigir)
{
    m_exigirRtk = exigir;
    QSettings().setValue("checklist/exigirRtkFixed", exigir);
    evaluar();
}

bool ChecklistMision::gpsReciente(int receptor) const
{
    const QElapsedTimer &t = m_gnss[receptor].ultimo;
    return t.isValid() && t.elapsed() < kTelemetriaVieja;
}

bool ChecklistMision::receptorEnFalla(int receptor) const
{
    const QString clave = receptor == Gps1 ? "gps" : "gps2";
    for (int s = 0; s < m_salud->numSensores(); ++s)
        if (m_salud->info(s).clave == clave)
            return m_salud->presente(s) && !m_salud->sano(s);
    return false;
}

bool ChecklistMision::gps2Instalado() const
{
    for (int s = 0; s < m_salud->numSensores(); ++s)
        if (m_salud->info(s).clave == "gps2")
            return m_salud->presente(s);
    return false;
}

QString ChecklistMision::nombreModoGnss(int tipoFix)
{
    switch (tipoFix) {
    case 2:  return "2D";
    case 3:  return "GPS 3D";
    case 4:  return "DGPS (SBAS)";
    case 5:  return "RTK float";
    case 6:  return "RTK fixed";
    case 7:  return "Estático";
    case 8:  return "PPP";
    default: return "Sin fix";
    }
}

bool ChecklistMision::bateriaReciente() const
{
    return m_ultimaBateria.isValid() && m_ultimaBateria.elapsed() < kTelemetriaVieja;
}

QString ChecklistMision::colorModoGnss(int tipoFix)
{
    if (tipoFix <= 2) return Tema::hex(Tema::Error);        // rojo: no sirve para navegar
    if (tipoFix == 5) return Tema::hex(Tema::Precaucion);   // ámbar: RTK todavía sin resolver (decímetros)
    if (tipoFix == 6) return Tema::hex(Tema::Info);         // azul: RTK resuelto (centímetros)
    return Tema::hex(Tema::Ok);                             // verde: GPS 3D / DGPS (metros)
}

QString ChecklistMision::resumenGnssHtml(int receptor) const
{
    const QString nombre = receptor == Gps1 ? "GPS1 · M9N" : "GPS2 · F9P";
    if (receptor == Gps2 && !gps2Instalado())
        return QString("<span style='color:" + Tema::hex(Tema::TextoSec) + "'><b>%1:</b> no instalado</span>").arg(nombre);
    // System Health manda: si el receptor no da tramas, su último dato ya no vale
    if (receptorEnFalla(receptor))
        return QString("<b>%1:</b> <span style='color:" + Tema::hex(Tema::Error) + "'><b>● En falla</b></span> (sin tramas: ver Estado del sistema)").arg(nombre);
    if (!gpsReciente(receptor))
        return QString("<b>%1:</b> <span style='color:" + Tema::hex(Tema::Error) + "'><b>● Sin datos</b></span>").arg(nombre);
    const Gnss &g = m_gnss[receptor];
    QString t = QString("<b>%1:</b> <span style='color:%2'><b>● %3</b></span> · %4 sat")
                    .arg(nombre, colorModoGnss(g.fix), nombreModoGnss(g.fix)).arg(g.satelites);
    if (!qIsNaN(g.incertidumbreM) && g.fix >= 2)
        t += g.incertidumbreM < 1.0 ? QString(" · ±%1 cm").arg(g.incertidumbreM * 100, 0, 'f', 1)
                                    : QString(" · ±%1 m").arg(g.incertidumbreM, 0, 'f', 1);
    if (!qIsNaN(g.edadCorreccionS) && g.fix >= 4)
        t += QString(" · corrección hace %1 s").arg(g.edadCorreccionS, 0, 'f', 1);
    return t;
}

QString ChecklistMision::resumenFuenteHtml() const
{
    if (m_fuenteGnss < 0 || !m_ultimoSelect.isValid() || m_ultimoSelect.elapsed() > kTelemetriaVieja)
        return "<b>En uso para navegar:</b> —";
    const QString fuente = m_fuenteGnss == 1 ? "GPS1 (M9N)" : m_fuenteGnss == 2 ? "GPS2 (F9P)" : "ninguno";
    QString t = QString("<b>En uso para navegar:</b> <span style='color:%1'><b>%2</b></span>")
                    .arg(m_fuenteGnss == 0 ? Tema::hex(Tema::Error) : Tema::hex(Tema::Ok), fuente);
    if (!qIsNaN(m_diferenciaGnssM)) {
        // Diferencia normal entre un M9N (metros) y un F9P: hasta ~3 m. Más que eso, algo anda mal
        const QString color = m_diferenciaGnssM <= 3 ? Tema::hex(Tema::TextoSec) : m_diferenciaGnssM <= 10 ? Tema::hex(Tema::Precaucion) : Tema::hex(Tema::Error);
        t += QString(" · <span style='color:%1'>diferencia entre receptores %2 m</span>")
                 .arg(color).arg(m_diferenciaGnssM, 0, 'f', 2);
    }
    return t;
}

QString ChecklistMision::resumenGnssCompletoHtml(const QString &separador) const
{
    return resumenGnssHtml(Gps1) + separador + resumenGnssHtml(Gps2) + separador + resumenFuenteHtml();
}

void ChecklistMision::setMinVoltaje(double v)
{
    m_minVoltaje = std::isfinite(v) ? std::clamp(v, kMinVoltajeMin, kMinVoltajeMax) : kMinVoltajeDefecto;
    QSettings().setValue("checklist/minVoltaje", m_minVoltaje);
    evaluar();
}

QByteArray ChecklistMision::huellaDeFormulario(const QWidget *formulario)
{
    if (!formulario)
        return {};
    // QMap ordena por objectName: la huella no depende del orden de los widgets
    QMap<QString, QString> valores;
    for (const QDoubleSpinBox *c : formulario->findChildren<QDoubleSpinBox *>())
        valores[c->objectName()] = QString::number(c->value(), 'g', 10);
    for (const QSpinBox *c : formulario->findChildren<QSpinBox *>())
        valores[c->objectName()] = QString::number(c->value());
    for (const QCheckBox *c : formulario->findChildren<QCheckBox *>())
        valores[c->objectName()] = c->isChecked() ? "1" : "0";
    for (const QComboBox *c : formulario->findChildren<QComboBox *>())
        valores[c->objectName()] = c->currentText();

    QCryptographicHash h(QCryptographicHash::Sha1);
    for (auto it = valores.cbegin(); it != valores.cend(); ++it)
        h.addData((it.key() + '=' + it.value() + ';').toUtf8());
    return h.result();
}

QByteArray ChecklistMision::huellaDeGrupos(const QWidget *pestana, const QStringList &grupos)
{
    QCryptographicHash h(QCryptographicHash::Sha1);
    for (const QString &nombre : grupos)
        h.addData(nombre.toUtf8() + ':' + huellaDeFormulario(pestana->findChild<QGroupBox *>(nombre)));
    return h.result();
}

QString ChecklistMision::nombreCampo(int envio, int campo)
{
    if (envio == EnvWaypoints)
        return QStringList{"latitud", "longitud", "altura"}.value(campo, "campo");
    return "valor";
}

QString ChecklistMision::idParametro(const QString &objectName)
{
    // Quita el prefijo del widget (spn, chk, cmb) y deja hasta 16 letras: es el
    // tamaño máximo de param_id en MAVLink. Ej.: spnRateRollKp → RATEROLLKP
    QString id = objectName;
    for (const char *prefijo : {"spn", "chk", "cmb"})
        if (id.startsWith(prefijo)) {
            id = id.mid(3);
            break;
        }
    return id.toUpper().left(16);
}

QVector<ChecklistMision::Elemento> ChecklistMision::elementosDeGrupos(const QWidget *pestana, const QStringList &grupos)
{
    QVector<Elemento> lista;
    for (const QString &nombre : grupos) {
        const QWidget *g = pestana->findChild<QGroupBox *>(nombre);
        if (!g)
            continue;
        QMap<QString, double> valores;   // QMap: siempre en el mismo orden
        // Las casillas marcadas con la propiedad "soloGcs" son ayudas de la interfaz
        // (p. ej. "Pitch igual a Roll"): no son parámetros del vehículo y no se envían
        auto seEnvia = [](const QWidget *w) { return !w->property("soloGcs").toBool(); };
        for (const QDoubleSpinBox *c : g->findChildren<QDoubleSpinBox *>())
            if (seEnvia(c)) valores[idParametro(c->objectName())] = c->value();
        for (const QSpinBox *c : g->findChildren<QSpinBox *>())
            if (seEnvia(c)) valores[idParametro(c->objectName())] = c->value();
        for (const QCheckBox *c : g->findChildren<QCheckBox *>())
            if (seEnvia(c)) valores[idParametro(c->objectName())] = c->isChecked() ? 1 : 0;
        for (const QComboBox *c : g->findChildren<QComboBox *>())
            if (seEnvia(c)) valores[idParametro(c->objectName())] = c->currentIndex();
        for (auto it = valores.cbegin(); it != valores.cend(); ++it)
            lista.append({it.key(), {comoFloat32(it.value())}});   // PARAM_SET lleva un float32
    }
    return lista;
}

QByteArray ChecklistMision::huellaDe(const QVector<Elemento> &elementos)
{
    QCryptographicHash h(QCryptographicHash::Sha1);
    for (const Elemento &e : elementos) {
        h.addData(e.id.toUtf8() + '=');
        for (double v : e.valores)
            h.addData(QByteArray::number(v, 'g', 17) + ',');
        h.addData(";");
    }
    return h.result();
}

QVector<ChecklistMision::Elemento> ChecklistMision::elementosActuales(int envio) const
{
    std::function<QVector<Elemento>()> f;
    switch (envio) {
    case EnvWaypoints:  f = m_prov.elementosMision; break;
    case EnvPlataforma: f = m_prov.elementosPlataforma; break;
    case EnvGanancias:  f = m_prov.elementosGanancias; break;
    default:            f = m_prov.elementosSeguridad; break;
    }
    return f ? f() : QVector<Elemento>();
}

void ChecklistMision::solicitarEnvio(int envio)
{
    if (envio < 0 || envio >= NumEnvios)
        return;
    const QVector<Elemento> elementos = elementosActuales(envio);
    if (envio == EnvWaypoints && (m_prov.numWaypoints ? m_prov.numWaypoints() : 0) == 0) {
        emit evento("No se envía la misión: no tiene waypoints");
        return;
    }
    if (elementos.isEmpty())
        return;
    emit evento(QString("Enviando %1 (%2 elementos, %3)…").arg(nombreEnvio(envio).toLower()).arg(elementos.size())
                    .arg(SaludSistema::nombreVehiculo(m_salud->vehiculo())));
    EstadoEnvio &e = m_envios[envio];
    // Un envío nuevo sobrescribe lo que tenía el vehículo: hasta verificar el eco no sabemos
    // qué tiene (si el envío falla a medias, podría quedarse con un dato corrupto)
    e.confirmada.clear();
    e.enviados = elementos;
    e.ecoOk = QVector<bool>(elementos.size(), false);
    e.espera.start();
    e.fallo = false;
    e.motivoFallo.clear();
    emit envioSolicitado(envio, elementos);
    QTimer::singleShot(kEsperaAckMs + 50, this, &ChecklistMision::evaluar);
    evaluar();
}

void ChecklistMision::solicitarEnvioParametros()
{
    solicitarEnvio(EnvPlataforma);
    solicitarEnvio(EnvGanancias);
    solicitarEnvio(EnvSeguridad);
}

void ChecklistMision::fallar(int envio, const QString &motivo)
{
    EstadoEnvio &e = m_envios[envio];
    e.espera.invalidate();
    e.fallo = true;
    e.motivoFallo = motivo;
    emit evento(QString("[ROJO]  %1 NO confirmado: %2").arg(nombreEnvio(envio), motivo));
}

void ChecklistMision::ecoRecibido(int envio, const Elemento &eco)
{
    if (envio < 0 || envio >= NumEnvios)
        return;
    EstadoEnvio &e = m_envios[envio];
    if (!e.espera.isValid())
        return;   // eco tardío de un envío que ya terminó: se ignora

    // ¿Qué elemento enviado es este?
    int i = -1;
    for (int k = 0; k < e.enviados.size(); ++k)
        if (e.enviados[k].id == eco.id) { i = k; break; }
    if (i < 0) {
        fallar(envio, "el vehículo devolvió un elemento que no se envió (" + eco.id + ")");
        evaluar();
        return;
    }

    // Comparación EXACTA, campo por campo: ambos lados están cuantizados igual
    const Elemento &enviado = e.enviados[i];
    for (int campo = 0; campo < enviado.valores.size(); ++campo) {
        const double v = enviado.valores[campo];
        const double r = eco.valores.value(campo, qQNaN());
        if (!(v == r)) {   // (así también detecta NaN)
            fallar(envio, QString("eco distinto en %1, %2: enviado %3, recibido %4")
                              .arg(enviado.id, nombreCampo(envio, campo))
                              .arg(v, 0, 'g', 10).arg(r, 0, 'g', 10));
            evaluar();
            return;
        }
    }
    e.ecoOk[i] = true;

    // ¿Ya llegaron todos los ecos?
    if (!e.ecoOk.contains(false)) {
        e.espera.invalidate();
        e.confirmada = huellaDe(e.enviados);
        e.hora = QDateTime::currentDateTime();
        emit evento(QString("[OK] Eco verificado: %1 (%2/%2 elementos iguales)").arg(nombreEnvio(envio)).arg(e.enviados.size()));
    }
    evaluar();
}

void ChecklistMision::gpsRecibido(int receptor, int tipoFix, int satelites, double lat, double lon,
                                  double incertidumbreM, double edadCorreccionS)
{
    if (receptor != Gps1 && receptor != Gps2)
        return;
    Gnss &g = m_gnss[receptor];
    g.fix = tipoFix;
    g.satelites = satelites;
    g.lat = lat;
    g.lon = lon;
    g.incertidumbreM = incertidumbreM;
    g.edadCorreccionS = edadCorreccionS;
    g.ultimo.start();
}

void ChecklistMision::gnssSelectRecibido(int fuente, double diferenciaM)
{
    m_fuenteGnss = fuente;
    m_diferenciaGnssM = diferenciaM;
    m_ultimoSelect.start();
}

void ChecklistMision::bateriaRecibida(double voltios)
{
    m_voltios = voltios;
    m_ultimaBateria.start();
}

void ChecklistMision::origenRecibido(double lat, double lon, double altM)
{
    const bool nuevo = !hayOrigen() || lat != m_origenLat || lon != m_origenLon;
    m_origenLat = lat;
    m_origenLon = lon;
    m_origenAlt = altM;
    m_ultimoOrigen.start();
    if (nuevo)
        emit evento(QString("Origen WP0 recibido del vehículo: %1°, %2°").arg(lat, 0, 'f', 7).arg(lon, 0, 'f', 7));
}

bool ChecklistMision::hayOrigen() const
{
    return m_ultimoOrigen.isValid() && m_ultimoOrigen.elapsed() < kOrigenViejo && !qIsNaN(m_origenLat);
}

void ChecklistMision::olvidarOrigen()
{
    m_origenLat = m_origenLon = m_origenAlt = qQNaN();
    m_ultimoOrigen.invalidate();
    evaluar();
}

void ChecklistMision::olvidarEnvios()
{
    m_envios = QVector<EstadoEnvio>(NumEnvios);
    m_origenLat = m_origenLon = m_origenAlt = qQNaN();   // otro vehículo: su origen llegará de nuevo
    m_ultimoOrigen.invalidate();
    evaluar();
}

// Cada envío se refleja en el punto del checklist con su mismo nombre (Envio → Punto).
// Si alguien reordena los enums, esto no compila en vez de mostrar el eco en la fila equivocada.
static_assert(ChecklistMision::Waypoints + ChecklistMision::EnvWaypoints == ChecklistMision::Waypoints
              && ChecklistMision::Waypoints + ChecklistMision::EnvPlataforma == ChecklistMision::Plataforma
              && ChecklistMision::Waypoints + ChecklistMision::EnvGanancias == ChecklistMision::Ganancias
              && ChecklistMision::Waypoints + ChecklistMision::EnvSeguridad == ChecklistMision::Seguridad,
              "Punto y Envio deben ir en el mismo orden");

void ChecklistMision::evaluar()
{
    // Huellas de lo que hay en pantalla: solo se recalculan si algo cambió
    if (m_huellasSucias) {
        for (int i = 0; i < NumEnvios; ++i)
            m_huellaActual[i] = huellaDe(elementosActuales(i));
        m_huellasSucias = false;
    }

    // ¿Venció la espera de algún eco? Se dice cuáles faltan
    for (int i = 0; i < NumEnvios; ++i) {
        EstadoEnvio &e = m_envios[i];
        if (e.espera.isValid() && e.espera.elapsed() > kEsperaAckMs) {
            QStringList faltan;
            for (int k = 0; k < e.enviados.size(); ++k)
                if (!e.ecoOk[k])
                    faltan << e.enviados[k].id;
            const QString lista = faltan.size() > 5 ? faltan.mid(0, 5).join(", ") + "…" : faltan.join(", ");
            fallar(i, faltan.size() == e.enviados.size()
                          ? QString("el vehículo no respondió en %1 s").arg(kEsperaAckMs / 1000.0, 0, 'g', 2)
                          : QString("sin eco de %1 de %2 elementos (%3)").arg(faltan.size()).arg(e.enviados.size()).arg(lista));
        }
    }

    // 1) Sensores
    Estado &sen = m_estados[Sensores];
    sen.ok = m_salud->sistemaSano();
    sen.detalle = sen.ok ? "Todos en verde" : "Fallan: " + m_salud->sensoresEnFalla().join(", ");

    // 2) Home
    Estado &home = m_estados[Home];
    home.ok = m_prov.hayHome && m_prov.hayHome();
    home.detalle = home.ok ? "Fijado" : "Clic derecho en el mapa de la pestaña Misión";

    // 3) Los cuatro envíos: eco verificado Y sin cambios desde entonces
    const int wp = m_prov.numWaypoints ? m_prov.numWaypoints() : 0;
    for (int i = 0; i < NumEnvios; ++i) {
        const EstadoEnvio &e = m_envios[i];
        Estado &p = m_estados[Waypoints + i];
        const bool sinWp = i == EnvWaypoints && wp == 0;
        p.ok = !sinWp && !e.confirmada.isEmpty() && m_huellaActual[i] == e.confirmada;
        if (sinWp)                       p.detalle = "La misión no tiene waypoints";
        else if (e.espera.isValid())     p.detalle = QString("Esperando eco… %1/%2").arg(e.ecoOk.count(true)).arg(e.enviados.size());
        else if (e.fallo)                p.detalle = "No confirmado: " + e.motivoFallo + ". Reintenta";
        else if (e.confirmada.isEmpty()) p.detalle = "No enviado";
        else if (!p.ok)                  p.detalle = "Cambió después de enviarlo: envíalo otra vez";
        else p.detalle = QString("Eco verificado: %1 elementos iguales · %2").arg(e.enviados.size()).arg(e.hora.toString("HH:mm:ss"));
    }

    // 4) Ganancias bloqueadas: fuera del modo sintonización
    Estado &blo = m_estados[GananciasBloqueadas];
    blo.ok = m_prov.gananciasBloqueadas && m_prov.gananciasBloqueadas(&blo.detalle);

    // 5) GPS: fix 3D (tipo ≥ 3) con suficientes satélites y dato reciente
    Estado &gps = m_estados[Gps];
    // Basta con UN receptor con fix 3D o mejor (el otro es respaldo). Con "Exigir RTK fixed",
    // tiene que ser el F9P en RTK fixed.
    auto bueno = [&](int r, int fixMin) {
        return !receptorEnFalla(r) && gpsReciente(r) && m_gnss[r].fix >= fixMin && m_gnss[r].satelites >= m_minSatelites;
    };
    const bool hayGps2 = gps2Instalado();
    gps.ok = m_exigirRtk ? (hayGps2 && bueno(Gps2, 6))
                         : (bueno(Gps1, 3) || (hayGps2 && bueno(Gps2, 3)));
    auto texto = [&](int r, const QString &nombre) {
        if (receptorEnFalla(r)) return nombre + ": en falla";
        return gpsReciente(r) ? QString("%1: %2 · %3 sat").arg(nombre, nombreModoGnss(m_gnss[r].fix)).arg(m_gnss[r].satelites)
                              : nombre + ": sin datos";
    };
    gps.detalle = texto(Gps1, "M9N") + (hayGps2 ? " · " + texto(Gps2, "F9P") : QString())
                  + QString(" (mín. %1 sat)").arg(m_minSatelites)
                  + (m_exigirRtk ? (hayGps2 ? " · se exige RTK fixed en el F9P" : " · se exige RTK fixed: falta el F9P") : "");

    // 6) Origen WP0: lo fija el vehículo (10 épocas GPS válidas seguidas) y lo repite cada 5 s
    Estado &ori = m_estados[Origen];
    ori.ok = hayOrigen();
    if (ori.ok)
        ori.detalle = QString("%1°, %2° · %3 m").arg(m_origenLat, 0, 'f', 7).arg(m_origenLon, 0, 'f', 7)
                          .arg(m_origenAlt, 0, 'f', 0);
    else if (m_ultimoOrigen.isValid())
        ori.detalle = QString("Sin GPS_GLOBAL_ORIGIN desde hace %1 s").arg(m_ultimoOrigen.elapsed() / 1000);
    else
        ori.detalle = "Esperando: el vehículo lo fija con 2 s de GPS 3D (≥ 6 sat, HDOP ≤ 2)";

    // 7) Batería
    Estado &bat = m_estados[Bateria];
    const bool batReciente = m_ultimaBateria.isValid() && m_ultimaBateria.elapsed() < kTelemetriaVieja;
    bat.ok = batReciente && m_voltios >= m_minVoltaje;
    bat.detalle = batReciente ? QString("%1 V (mín. %2 V)").arg(m_voltios, 0, 'f', 2).arg(m_minVoltaje, 0, 'f', 1)
                              : "Sin datos de batería";

    emit cambiado();
}
