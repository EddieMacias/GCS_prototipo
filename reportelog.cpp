#include "reportelog.h"
#include "graficarespuesta.h"

#include <QDateTime>
#include <QFileInfo>
#include <QPageSize>
#include <QPainter>
#include <QPainterPath>
#include <QPdfWriter>
#include <QSaveFile>
#include <QTextStream>
#include <algorithm>
#include <cmath>

namespace {
const QColor kColores[] = {QColor("#1F77B4"), QColor("#D95319"), QColor("#2CA02C"), QColor("#9467BD"),
                           QColor("#EDB120"), QColor("#17BECF"), QColor("#8C564B"), QColor("#7F7F7F")};
const QColor kColoresPantalla[] = {QColor("#36B8C4"), QColor("#E9B44C"), QColor("#48B881"), QColor("#E56B6F"),
                                   QColor("#6FA8DC"), QColor("#C792EA"), QColor("#F78C6C"), QColor("#B0BEC5")};

QString ultimoTramo(const QString &nombre)
{
    return nombre.section('.', -1).toLower();
}

bool valido(double lat, double lon)
{
    return std::isfinite(lat) && std::isfinite(lon) && !(std::fabs(lat) < 1e-6 && std::fabs(lon) < 1e-6)
           && std::fabs(lat) <= 90 && std::fabs(lon) <= 180;
}

// Puntos de una columna en [desde, hasta] para dibujar: con muchos, mínimo y máximo por grupo
QVector<QPointF> puntos(const TablaLog &tabla, int c, int desde, int hasta, int maximo = 3000)
{
    QVector<QPointF> pts;
    const double t0 = tabla.t[desde];
    const int n = hasta - desde + 1, grupo = std::max(1, n / (maximo / 2));
    for (int i = desde; i <= hasta; i += grupo) {
        int jmin = -1, jmax = -1;
        for (int j = i; j < std::min(i + grupo, hasta + 1); ++j) {
            const double v = tabla.cols[c][j];
            if (!std::isfinite(v))
                continue;
            if (jmin < 0 || v < tabla.cols[c][jmin]) jmin = j;
            if (jmax < 0 || v > tabla.cols[c][jmax]) jmax = j;
        }
        if (jmin < 0)
            continue;
        const int a = std::min(jmin, jmax), b = std::max(jmin, jmax);
        pts << QPointF(tabla.t[a] - t0, tabla.cols[c][a]);
        if (b != a)
            pts << QPointF(tabla.t[b] - t0, tabla.cols[c][b]);
    }
    return pts;
}

bool cambia(const TablaLog &tabla, int c, int desde, int hasta)
{
    double mn = 1e300, mx = -1e300;
    for (int i = desde; i <= hasta; ++i) {
        const double v = tabla.cols[c][i];
        if (std::isfinite(v)) {
            mn = std::min(mn, v);
            mx = std::max(mx, v);
        }
    }
    return mx > mn;
}
} // namespace

// ---------- Vista de la trayectoria ----------

VistaTrayectoria::VistaTrayectoria(QWidget *parent)
    : QWidget(parent)
{
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
}

void VistaTrayectoria::setDatos(const QVector<double> &lat, const QVector<double> &lon, const QString &titulo)
{
    m_lat = lat;
    m_lon = lon;
    m_titulo = titulo;
    update();
}

void VistaTrayectoria::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);
    const QColor fondo = m_impresion ? QColor(Qt::white) : QColor(13, 17, 23);
    const QColor rejilla = m_impresion ? QColor(215, 218, 222) : QColor(48, 54, 61);
    const QColor texto = m_impresion ? QColor(30, 30, 30) : QColor(201, 209, 217);
    const QColor linea = m_impresion ? kColores[0] : kColoresPantalla[0];
    p.fillRect(rect(), fondo);
    const QFontMetrics fm = p.fontMetrics();
    QFont negrita = font();
    negrita.setBold(true);
    p.setPen(texto);
    p.setFont(negrita);
    p.drawText(QPointF(10, fm.height() + 2), m_titulo.isEmpty() ? QString("Trayectoria (vista superior)") : m_titulo);
    p.setFont(font());
    // Recorrido y waypoints válidos
    QVector<WaypointLog> wps;
    for (const WaypointLog &w : m_wps)
        if (valido(w.lat, w.lon))
            wps << w;
    if (m_lat.size() < 2 && wps.size() < 2) {
        p.drawText(rect(), Qt::AlignCenter, "El log no tiene posiciones válidas (latitud y longitud)");
        return;
    }
    // Proyección local en metros (equirectangular alrededor del centro): misma escala en x e y
    QVector<double> todasLat = m_lat, todasLon = m_lon;
    for (const WaypointLog &w : wps) {
        todasLat << w.lat;
        todasLon << w.lon;
    }
    const auto [latMin, latMax] = std::minmax_element(todasLat.begin(), todasLat.end());
    const auto [lonMin, lonMax] = std::minmax_element(todasLon.begin(), todasLon.end());
    const double lat0 = (*latMin + *latMax) / 2, lon0 = (*lonMin + *lonMax) / 2;
    const double mLat = 111320.0, mLon = 111320.0 * std::cos(qDegreesToRadians(lat0));
    const double anchoM = std::max(1.0, (*lonMax - *lonMin) * mLon), altoM = std::max(1.0, (*latMax - *latMin) * mLat);
    const QRectF zona(60, fm.height() * 2 + 10, width() - 80, height() - fm.height() * 4 - 20);
    if (zona.width() < 20 || zona.height() < 20)
        return;
    const double escala = std::min(zona.width() / anchoM, zona.height() / altoM) * (wps.isEmpty() ? 0.92 : 0.82);
    auto aPantalla = [&](double la, double lo) {
        return QPointF(zona.center().x() + (lo - lon0) * mLon * escala, zona.center().y() - (la - lat0) * mLat * escala);
    };
    // Rejilla cada «paso» metros, con la escala abajo
    double paso = 1;
    while (std::max(anchoM, altoM) / paso > 8)
        paso *= (QString::number(paso).startsWith('2') ? 2.5 : 2);
    p.setPen(QPen(rejilla, 1));
    const double xm = zona.width() / escala / 2, ym = zona.height() / escala / 2;
    for (double x = -std::floor(xm / paso) * paso; x <= xm; x += paso) {
        const double px = zona.center().x() + x * escala;
        p.drawLine(QPointF(px, zona.top()), QPointF(px, zona.bottom()));
    }
    for (double y = -std::floor(ym / paso) * paso; y <= ym; y += paso) {
        const double py = zona.center().y() - y * escala;
        p.drawLine(QPointF(zona.left(), py), QPointF(zona.right(), py));
    }
    p.drawRect(zona);
    p.setPen(texto);
    p.drawText(QRectF(zona.left(), zona.bottom() + 4, zona.width(), fm.height()), Qt::AlignLeft,
               QString("Cuadrícula: %1 m · centro %2, %3 · extensión %4 × %5 m")
                   .arg(paso, 0, 'g', 4).arg(lat0, 0, 'f', 6).arg(lon0, 0, 'f', 6)
                   .arg(anchoM, 0, 'f', 0).arg(altoM, 0, 'f', 0));
    // Misión: línea discontinua entre waypoints, círculo de llegada y número (H = Home)
    const QColor cWp = m_impresion ? QColor(200, 120, 0) : QColor(233, 180, 76);
    if (!wps.isEmpty()) {
        p.save();
        p.setClipRect(zona);
        p.setPen(QPen(cWp, 1.2, Qt::DashLine));
        for (int i = 1; i < wps.size(); ++i)
            p.drawLine(aPantalla(wps[i - 1].lat, wps[i - 1].lon), aPantalla(wps[i].lat, wps[i].lon));
        for (const WaypointLog &w : wps) {
            const QPointF c = aPantalla(w.lat, w.lon);
            const double r = std::max(4.0, w.radio * escala);
            p.setPen(QPen(cWp, 1));
            p.setBrush(QColor(cWp.red(), cWp.green(), cWp.blue(), 40));
            p.drawEllipse(c, r, r);
        }
        p.restore();
        p.setPen(cWp);   // números fuera del recorte, para que no se corten en el borde
        for (const WaypointLog &w : wps) {
            const QPointF c = aPantalla(w.lat, w.lon);
            const double r = std::max(4.0, w.radio * escala);
            p.drawText(c + QPointF(r * 0.7 + 3, -r * 0.7 - 3), w.seq == 0 ? QString("H") : QString::number(w.seq));
        }
    }
    if (m_lat.size() < 2)
        return;
    // Recorrido
    QPainterPath camino;
    const int salto = std::max(1, int(m_lat.size() / 20000));
    camino.moveTo(aPantalla(m_lat[0], m_lon[0]));
    for (int i = salto; i < m_lat.size(); i += salto)
        camino.lineTo(aPantalla(m_lat[i], m_lon[i]));
    p.save();
    p.setClipRect(zona);
    p.setPen(QPen(linea, 1.6));
    p.setBrush(Qt::NoBrush);
    p.drawPath(camino);
    p.restore();
    // Inicio (verde) y fin (rojo)
    p.setPen(Qt::NoPen);
    p.setBrush(QColor("#48B881"));
    p.drawEllipse(aPantalla(m_lat.first(), m_lon.first()), 5, 5);
    p.setBrush(QColor("#E56B6F"));
    p.drawEllipse(aPantalla(m_lat.last(), m_lon.last()), 5, 5);
    p.setPen(texto);
    p.drawText(QRectF(zona.left(), zona.bottom() + 4 + fm.height(), zona.width(), fm.height()), Qt::AlignLeft,
               wps.isEmpty() ? QString("● inicio (verde) · ● fin (rojo) · N arriba")
                             : QString("● inicio (verde) · ● fin (rojo) · ○ waypoints de la misión (H = Home) · N arriba"));
}

// ---------- Trayectoria y KML ----------

ReporteLog::Trayectoria ReporteLog::trayectoria(const TablaLog &tabla, const FormatoTramas &formato, int desde, int hasta)
{
    Trayectoria tr;
    auto elegir = [&](const QString &preferida, const QStringList &nombres) {
        if (!preferida.isEmpty() && tabla.columna(preferida) >= 0)
            return preferida;
        // Entre las candidatas, la que tiene más valores distintos de 0
        QString mejor;
        int mejorCuenta = -1;
        for (const QString &n : tabla.nombres) {
            if (!nombres.contains(ultimoTramo(n)))
                continue;
            const int c = tabla.columna(n);
            int cuenta = 0;
            for (int i = desde; i <= hasta; ++i)
                if (std::isfinite(tabla.cols[c][i]) && std::fabs(tabla.cols[c][i]) > 1e-6)
                    ++cuenta;
            if (cuenta > mejorCuenta) {
                mejorCuenta = cuenta;
                mejor = n;
            }
        }
        return mejor;
    };
    tr.colLat = elegir(formato.lat, {"lat", "latitud", "latitude"});
    tr.colLon = elegir(formato.lon, {"lon", "lng", "longitud", "longitude"});
    tr.colAlt = elegir(formato.alt, {"alt", "altitud", "altitude", "alt_msl"});
    const int cLat = tabla.columna(tr.colLat), cLon = tabla.columna(tr.colLon), cAlt = tabla.columna(tr.colAlt);
    if (cLat < 0 || cLon < 0)
        return tr;
    double latPrev = 1e9, lonPrev = 1e9;
    for (int i = desde; i <= hasta; ++i) {
        const double la = tabla.cols[cLat][i], lo = tabla.cols[cLon][i];
        if (!valido(la, lo) || (la == latPrev && lo == lonPrev))
            continue;   // sin fix, o el mismo punto repetido (tramas más lentas que la base)
        latPrev = la;
        lonPrev = lo;
        tr.lat << la;
        tr.lon << lo;
        tr.alt << (cAlt >= 0 && std::isfinite(tabla.cols[cAlt][i]) ? tabla.cols[cAlt][i] : 0.0);
    }
    return tr;
}

QVector<QPair<double, QString>> ReporteLog::marcas(const TablaLog &tabla, int desde, int hasta)
{
    QVector<QPair<double, QString>> r;
    if (tabla.t.isEmpty() || hasta < desde)
        return r;
    const double a = tabla.t[desde], b = tabla.t[hasta], arranque = tabla.t.first() + 1.0;
    for (const EventoLog &ev : tabla.eventos) {
        const QString tipo = ev.etiqueta.right(3);
        if (ev.t < a || ev.t > b || tipo == "HDR" || (tipo == "PAR" && ev.t < arranque))
            continue;
        r << qMakePair(ev.t - a, ev.texto);
    }
    return r;
}

bool ReporteLog::exportarKml(const QString &ruta, const Trayectoria &tray, const QString &nombre, QString *error,
                             const QVector<WaypointLog> &waypoints)
{
    if (tray.lat.size() < 2) {
        if (error)
            *error = "No hay posiciones válidas para la trayectoria.";
        return false;
    }
    QSaveFile f(ruta);
    if (!f.open(QIODevice::WriteOnly | QIODevice::Text)) {
        if (error)
            *error = f.errorString();
        return false;
    }
    const QString n = nombre.toHtmlEscaped();
    const bool conAltura = !tray.colAlt.isEmpty();
    QTextStream out(&f);
    out << "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n"
           "<kml xmlns=\"http://www.opengis.net/kml/2.2\">\n  <Document>\n"
        << "    <name>" << n << "</name>\n    <open>1</open>\n"
        << "    <Style id=\"ruta\"><LineStyle><color>FFC4B836</color><width>3</width></LineStyle></Style>\n"
        << "    <Placemark>\n      <name>Trayectoria " << n << "</name>\n      <styleUrl>#ruta</styleUrl>\n"
        << "      <LineString>\n        <tessellate>1</tessellate>\n"
        << "        <altitudeMode>" << (conAltura ? "absolute" : "clampToGround") << "</altitudeMode>\n"
        << "        <coordinates>";
    // Hasta ~20 000 puntos (Google Earth se vuelve lento con más)
    const int salto = std::max(1, int(tray.lat.size() / 20000));
    for (int i = 0; i < tray.lat.size(); i += salto)
        out << QString::number(tray.lon[i], 'f', 7) << ',' << QString::number(tray.lat[i], 'f', 7) << ','
            << QString::number(tray.alt[i], 'f', 2) << ' ';
    out << "</coordinates>\n      </LineString>\n    </Placemark>\n";
    for (const auto &[texto, i] : {std::pair<QString, int>{"Inicio", 0}, {"Fin", int(tray.lat.size() - 1)}})
        out << "    <Placemark><name>" << texto << "</name><Point><altitudeMode>"
            << (conAltura ? "absolute" : "clampToGround") << "</altitudeMode><coordinates>"
            << QString::number(tray.lon[i], 'f', 7) << ',' << QString::number(tray.lat[i], 'f', 7) << ','
            << QString::number(tray.alt[i], 'f', 2) << "</coordinates></Point></Placemark>\n";
    // Waypoints de la misión (en el suelo)
    if (!waypoints.isEmpty()) {
        out << "    <Folder><name>Misión</name>\n";
        for (const WaypointLog &w : waypoints)
            out << "      <Placemark><name>" << (w.seq == 0 ? QString("Home") : QString("WP %1").arg(w.seq))
                << "</name><Point><coordinates>" << QString::number(w.lon, 'f', 7) << ','
                << QString::number(w.lat, 'f', 7) << ",0</coordinates></Point></Placemark>\n";
        out << "    </Folder>\n";
    }
    out << "  </Document>\n</kml>\n";
    if (!f.commit()) {
        if (error)
            *error = f.errorString();
        return false;
    }
    return true;
}

// ---------- Figuras del reporte ----------

QVector<FiguraReporte> ReporteLog::figuras(const TablaLog &tabla, const FormatoTramas &formato, int desde, int hasta)
{
    QVector<FiguraReporte> figs;
    const bool hayTray = trayectoria(tabla, formato, desde, hasta).lat.size() >= 2;
    const bool hayEventos = !tabla.eventos.isEmpty();
    if (!formato.reporte.isEmpty()) {
        for (const FiguraReporte &f : formato.reporte)
            if ((f.tipo != "trayectoria" || hayTray || !tabla.waypoints.isEmpty()) && (f.tipo != "eventos" || hayEventos))
                figs << f;
        return figs;
    }
    if (hayTray)
        figs << FiguraReporte{"Trayectoria (vista superior)", "trayectoria", {}};

    // CSV del UGV (ICD 4.12): un lazo por figura
    const struct { const char *titulo; QVector<QStringList> graficas; } ugv[] = {
        {"Modos y origen de las referencias", {{"modo"}, {"ref_src"}, {"test_id"}}},
        {"Velocidad: referencia y medida", {{"v_ref", "v"}}},
        {"Rumbo y guiñada", {{"psi_ref", "psi"}, {"r_ref", "r"}}},
        {"Ruedas: referencia y medida", {{"wl_ref", "wl"}, {"wr_ref", "wr"}}},
        {"Salidas de los PID y servo", {{"u_l", "u_r"}, {"delta_ref"}, {"pwm_servo"}}},
        {"Guiado", {{"xte"}, {"wp"}}},
        {"Batería", {{"bat_mv"}, {"bat_ma"}}},
    };
    bool esUgv = false;
    for (const auto &f : ugv) {
        FiguraReporte fig{f.titulo, QString(), {}};
        for (const QStringList &g : f.graficas) {
            QStringList hay;
            for (const QString &v : g)
                if (tabla.columna(v) >= 0)
                    hay << v;
            if (!hay.isEmpty())
                fig.graficas << hay;
        }
        if (!fig.graficas.isEmpty()) {
            figs << fig;
            esUgv = true;
        }
    }
    if (esUgv) {
        if (hayEventos)
            figs << FiguraReporte{"Eventos", "eventos", {}};
        return figs;
    }

    // Tramas sin reporte definido: por cada trama, sus campos que cambian, de 4 en 4
    QMap<QString, QStringList> porTrama;
    QStringList orden;
    for (int c = 0; c < tabla.nombres.size(); ++c) {
        const QString &n = tabla.nombres[c];
        if (!n.contains('.') || !cambia(tabla, c, desde, hasta))
            continue;
        const QString et = n.section('.', 0, 0);
        if (!orden.contains(et))
            orden << et;
        porTrama[et] << n;
    }
    for (const QString &et : orden) {
        const QStringList &vars = porTrama[et];
        const FormatoTramas::Trama *def = formato.buscar(et);
        const QString nombreTrama = def && !def->descripcion.isEmpty() ? et + " · " + def->descripcion : et;
        const int partes = (vars.size() + 3) / 4;
        for (int k = 0; k < partes; ++k) {
            FiguraReporte fig;
            fig.titulo = partes > 1 ? QString("%1 (%2/%3)").arg(nombreTrama).arg(k + 1).arg(partes) : nombreTrama;
            for (int j = k * 4; j < std::min<int>(vars.size(), k * 4 + 4); ++j)
                fig.graficas << QStringList{vars[j]};
            figs << fig;
        }
    }
    if (hayEventos)
        figs << FiguraReporte{"Eventos", "eventos", {}};
    return figs;
}

bool ReporteLog::generarPdf(const QString &ruta, const TablaLog &tabla, const FormatoTramas &formato, int desde,
                            int hasta, const QString &archivoLog, QString *error)
{
    if (hasta <= desde) {
        if (error)
            *error = "El tramo no tiene datos.";
        return false;
    }
    const QVector<FiguraReporte> figs = figuras(tabla, formato, desde, hasta);
    QPdfWriter pdf(ruta);
    pdf.setPageSize(QPageSize(QPageSize::A4));
    pdf.setResolution(150);
    pdf.setTitle("Reporte por sistemas · " + QFileInfo(archivoLog).fileName());
    pdf.setCreator("GRIFO");
    QPainter p;
    if (!p.begin(&pdf)) {
        if (error)
            *error = "No se pudo crear el PDF (¿archivo abierto en otro programa?).";
        return false;
    }
    const QRect pagina(0, 0, pdf.width(), pdf.height());
    const int margen = 90, ancho = pagina.width() - 2 * margen;
    QFont fTitulo("Helvetica", 20, QFont::Bold), fSub("Helvetica", 13, QFont::Bold), fTexto("Helvetica", 9),
        fPeque("Helvetica", 7);
    const QString nombreArchivo = QFileInfo(archivoLog).fileName();
    const double duracion = tabla.t[hasta] - tabla.t[desde];
    const Trayectoria tray = trayectoria(tabla, formato, desde, hasta);
    const QVector<QPair<double, QString>> marcasTramo = marcas(tabla, desde, hasta);

    auto cabeceraYPie = [&](int numero) {
        p.setFont(fPeque);
        p.setPen(QColor(90, 90, 90));
        p.drawText(QRect(margen, 30, ancho, 30), Qt::AlignCenter, "Reporte por sistemas · " + nombreArchivo);
        p.drawLine(margen, 62, margen + ancho, 62);
        p.drawLine(margen, pagina.height() - 70, margen + ancho, pagina.height() - 70);
        p.drawText(QRect(margen, pagina.height() - 64, ancho, 30), Qt::AlignCenter, QString::number(numero));
        p.setPen(Qt::black);
    };
    auto renglones = [&](int y, int lineas, const QString &etiqueta) {
        p.setFont(fTexto);
        p.drawText(QPoint(margen, y), etiqueta);
        const int x0 = margen + p.fontMetrics().horizontalAdvance(etiqueta) + 6;
        p.setPen(QPen(QColor(120, 120, 120), 1));
        for (int k = 0; k < lineas; ++k)
            p.drawLine(k == 0 ? x0 : margen, y + k * 34, margen + int(ancho * 0.8), y + k * 34);
        p.setPen(Qt::black);
        return y + lineas * 34;
    };

    // 1) Portada: datos del log, notas del vuelo e índice
    cabeceraYPie(1);
    int y = 130;
    p.setFont(fTitulo);
    p.drawText(QRect(margen, y, ancho, 60), Qt::AlignHCenter, "Reporte por sistemas");
    y += 90;
    p.setFont(fTexto);
    const QStringList datos = {
        "Log: " + nombreArchivo,
        "Contenido: " + tabla.descripcion,
        QString("Tramo: %1 s a %2 s (%3 min) · %4 muestras")
            .arg(tabla.t[desde], 0, 'f', 1).arg(tabla.t[hasta], 0, 'f', 1).arg(duracion / 60, 0, 'f', 1).arg(hasta - desde + 1),
        tray.lat.size() >= 2 ? QString("Posiciones válidas: %1 (columnas %2 / %3)").arg(tray.lat.size()).arg(tray.colLat, tray.colLon)
                             : QString("Sin posiciones válidas"),
        "Generado por GRIFO el " + QDateTime::currentDateTime().toString("dd/MM/yyyy HH:mm"),
    };
    for (const QString &d : datos) {
        p.drawText(QRect(margen, y, ancho, 30), Qt::AlignLeft | Qt::TextWordWrap, d);
        y += 30;
    }
    y += 30;
    p.setFont(fSub);
    p.drawText(QPoint(margen, y), "Notas del vuelo");
    y = renglones(y + 50, 8, "COMENTS:") + 30;
    p.setFont(fSub);
    p.drawText(QPoint(margen, y), "Índice");
    y += 40;
    p.setFont(fTexto);
    for (int k = 0; k < figs.size(); ++k) {
        if (y > pagina.height() - 110)
            break;   // índice largo: lo que no cabe se ve en las páginas
        const QString linea = QString("Figura %1. %2").arg(k + 1).arg(figs[k].titulo);
        p.drawText(QRect(margen, y - 20, ancho - 60, 26), Qt::AlignLeft, linea);
        p.drawText(QRect(margen, y - 20, ancho, 26), Qt::AlignRight, QString::number(k + 2));
        y += 26;
    }

    // 2) Una página por figura
    const QSize tamGrafica(1100, 0);
    for (int k = 0; k < figs.size(); ++k) {
        pdf.newPage();
        cabeceraYPie(k + 2);
        const FiguraReporte &fig = figs[k];
        p.setFont(fSub);
        p.drawText(QRect(margen, 90, ancho, 40), Qt::AlignLeft, QString("Figura %1. %2").arg(k + 1).arg(fig.titulo));
        const QRect zona(margen, 140, ancho, int(pagina.height() * 0.62));
        if (fig.tipo == "eventos") {
            // Tabla de eventos, comandos, parámetros y pruebas (sigue en más páginas si no cabe)
            const double a = tabla.t[desde], b = tabla.t[hasta];
            const int alto = 30;
            int yy = zona.top();
            p.setFont(fTexto);
            auto cabeceraTabla = [&] {
                p.setPen(QColor(90, 90, 90));
                p.drawText(QRect(margen, yy, 160, alto), Qt::AlignLeft | Qt::AlignVCenter, "t (s)");
                p.drawText(QRect(margen + 170, yy, 150, alto), Qt::AlignLeft | Qt::AlignVCenter, "Trama");
                p.drawText(QRect(margen + 330, yy, ancho - 330, alto), Qt::AlignLeft | Qt::AlignVCenter, "Detalle");
                p.drawLine(margen, yy + alto, margen + ancho, yy + alto);
                p.setPen(Qt::black);
                yy += alto + 4;
            };
            cabeceraTabla();
            int pagExtra = 0;
            for (const EventoLog &ev : tabla.eventos) {
                if (ev.t < a || ev.t > b)
                    continue;
                if (yy > pagina.height() - 300) {
                    pdf.newPage();
                    cabeceraYPie(k + 2 + ++pagExtra);
                    p.setFont(fSub);
                    p.drawText(QRect(margen, 90, ancho, 40), Qt::AlignLeft,
                               QString("Figura %1. %2 (continuación)").arg(k + 1).arg(fig.titulo));
                    p.setFont(fTexto);
                    yy = zona.top();
                    cabeceraTabla();
                }
                p.drawText(QRect(margen, yy, 160, alto), Qt::AlignLeft | Qt::AlignVCenter, QString::number(ev.t, 'f', 2));
                p.drawText(QRect(margen + 170, yy, 150, alto), Qt::AlignLeft | Qt::AlignVCenter, ev.etiqueta);
                p.drawText(QRect(margen + 330, yy, ancho - 330, alto), Qt::AlignLeft | Qt::AlignVCenter,
                           p.fontMetrics().elidedText(ev.texto, Qt::ElideRight, ancho - 330));
                yy += alto;
            }
            renglones(std::max(zona.bottom() + 70, yy + 60), 5, "COMENTS:");
            continue;
        }
        if (fig.tipo == "trayectoria") {
            VistaTrayectoria v;
            v.setImpresion(true);
            v.setWaypoints(tabla.waypoints);
            v.setDatos(tray.lat, tray.lon, QString("Trayectoria · %1 / %2").arg(tray.colLat, tray.colLon));
            v.resize(1100, int(1100.0 * zona.height() / zona.width()));
            QImage img(v.size() * 2, QImage::Format_RGB32);   // sin alfa: el PDF la puede comprimir mejor
            img.setDevicePixelRatio(2);
            img.fill(Qt::white);
            v.render(&img);
            p.drawImage(zona, img);
        } else {
            const int n = std::max<int>(1, fig.graficas.size());
            const int alto = zona.height() / n;
            for (int g = 0; g < fig.graficas.size(); ++g) {
                GraficaRespuesta gr;
                gr.setImpresion(true);
                QStringList titulos;
                int serie = 0;
                for (const QString &var : fig.graficas[g]) {
                    const int c = tabla.columna(var);
                    if (c < 0)
                        continue;
                    const int s = gr.agregarSerie(var, kColores[serie++ % 8],
                                                  var.endsWith("_ref") ? GraficaRespuesta::Discontinua : GraficaRespuesta::Linea);
                    gr.setDatos(s, puntos(tabla, c, desde, hasta));
                    const QString u = tabla.unidades.value(c);
                    titulos << (u.isEmpty() ? var : var + " [" + u + "]");
                }
                gr.setTitulo(titulos.join(" · "), QString());
                gr.setDuracion(std::max(0.1, duracion));
                gr.setMarcas(marcasTramo);
                gr.resize(tamGrafica.width(), int(double(tamGrafica.width()) * alto / zona.width()));
                QImage img(gr.size() * 2, QImage::Format_RGB32);   // sin alfa: el PDF la puede comprimir mejor
                img.setDevicePixelRatio(2);
                img.fill(Qt::white);
                gr.render(&img);
                p.drawImage(QRect(zona.left(), zona.top() + g * alto, zona.width(), alto - 6), img);
            }
            p.setFont(fPeque);
            p.setPen(QColor(90, 90, 90));
            p.drawText(QRect(zona.left(), zona.bottom() + 4, zona.width(), 24), Qt::AlignRight,
                       QString("t (s) desde %1 s del log").arg(tabla.t[desde], 0, 'f', 1));
            p.setPen(Qt::black);
        }
        renglones(zona.bottom() + 70, 5, "COMENTS:");
    }
    p.end();
    return true;
}
