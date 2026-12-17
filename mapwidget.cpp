#include "mapwidget.h"
#include "iconougv.h"

#include <QMouseEvent>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QPainter>
#include <QPainterPath>
#include <QWheelEvent>
#include <algorithm>
#include <QtMath>   // garantiza M_PI también en Windows (MSVC)
#include <cmath>
#if QT_CONFIG(ssl)
#include <QSslError>
#include <algorithm>
#endif

namespace {
constexpr int kCacheTeselasKB = 128 * 1024;   // ≈ 500 teselas de 256 × 256 en memoria
constexpr int kTiempoMaxRedMs = 15000;
// Sobre-zoom: niveles extra por encima del máximo del servidor. Se amplían las teselas del último
// nivel disponible (la imagen se ve más grande pero no tiene más detalle).
constexpr int kNivelesExtra = 2;
}

MapWidget::MapWidget(QWidget *parent)
    : QWidget{parent}
{
    setCursor(Qt::OpenHandCursor);   // manita abierta: "puedes arrastrarme"
    setMouseTracking(true);          // ⭐ NUEVO: recibir mouseMoveEvent aunque no haya botón pulsado
    m_red = new QNetworkAccessManager(this);
    m_teselas.setMaxCost(kCacheTeselasKB);
#if QT_CONFIG(ssl)
    // Errores de certificado: se registran y la tesela falla. Nunca se ignoran.
    connect(m_red, &QNetworkAccessManager::sslErrors, this, [](QNetworkReply *r, const QList<QSslError> &errores) {
        for (const QSslError &e : errores)
            qWarning("Mapa: error SSL en %s: %s", qPrintable(r->url().host()), qPrintable(e.errorString()));
    });
#endif
}

// ---------- Coordenadas ----------

QPointF MapWidget::latLonAPixelMundo(double lat, double lon) const
{
    const double tamMundo = kTesela * std::pow(2.0, m_zoom);   // el mundo mide 256·2^zoom píxeles
    const double latRad = lat * M_PI / 180.0;
    const double x = (lon + 180.0) / 360.0 * tamMundo;
    const double y = (1.0 - std::log(std::tan(latRad) + 1.0 / std::cos(latRad)) / M_PI) / 2.0 * tamMundo;
    return QPointF(x, y);
}

QPointF MapWidget::pixelMundoALatLon(QPointF pixel) const
{
    const double tamMundo = kTesela * std::pow(2.0, m_zoom);
    const double lon = pixel.x() / tamMundo * 360.0 - 180.0;
    const double lat = std::atan(std::sinh(M_PI * (1.0 - 2.0 * pixel.y() / tamMundo))) * 180.0 / M_PI;
    return QPointF(lon, lat);
}

QPointF MapWidget::mundoAPantalla(QPointF pixel) const
{
    // El centro de la pantalla corresponde a m_centro
    return pixel - m_centro + QPointF(width() / 2.0, height() / 2.0);
}

// ⭐ NUEVO: la operación inversa de mundoAPantalla (los signos al revés)
QPointF MapWidget::pantallaAPixelMundo(QPointF pantalla) const
{
    return pantalla + m_centro - QPointF(width() / 2.0, height() / 2.0);
}

QRectF MapWidget::limitesGeo() const
{
    const QPointF noroeste = pixelMundoALatLon(m_centro - QPointF(width() / 2.0, height() / 2.0));   // x = lon, y = lat
    const QPointF sureste = pixelMundoALatLon(m_centro + QPointF(width() / 2.0, height() / 2.0));
    return QRectF(noroeste, sureste);
}

// ---------- Navegación ----------

void MapWidget::centrarEn(double lat, double lon)
{
    m_centro = latLonAPixelMundo(lat, lon);
    update();
}

void MapWidget::irA(double lat, double lon, int zoom)
{
    zoom = std::clamp(zoom, 2, m_fuente.zoomMax + kNivelesExtra);
    const bool cambia = zoom != m_zoom;
    m_zoom = zoom;
    centrarEn(lat, lon);
    if (cambia)
        emit zoomCambiado(m_zoom);
}

void MapWidget::setUbicacionPc(bool visible, double lat, double lon, const QString &lugar, double precisionKm)
{
    m_hayPc = visible;
    m_pcLat = lat;
    m_pcLon = lon;
    m_pcLugar = lugar;
    m_pcPrecisionKm = precisionKm;
    update();
}

void MapWidget::setPartesUbicacionPc(bool cruz, bool circulo)
{
    m_pcVerCruz = cruz;
    m_pcVerCirculo = circulo;
    update();
}

void MapWidget::mover(double dx, double dy)
{
    m_centro += QPointF(dx, dy);
    update();   // pide a Qt que vuelva a dibujar el mapa
}

void MapWidget::acercar()
{
    cambiarZoom(m_zoom + 1);
}

void MapWidget::alejar()
{
    cambiarZoom(m_zoom - 1);
}

void MapWidget::cambiarZoom(int nuevoZoom)
{
    if (nuevoZoom < 2 || nuevoZoom > m_fuente.zoomMax + kNivelesExtra || nuevoZoom == m_zoom)
        return;   // fuera de límites o sin cambios: no hacer nada
    // Al subir un nivel de zoom el mundo mide el DOBLE: el centro también se duplica
    m_centro *= std::pow(2.0, nuevoZoom - m_zoom);
    m_zoom = nuevoZoom;
    update();
    emit zoomCambiado(m_zoom);   // avisar a quien esté escuchando
}


void MapWidget::setHome(bool activo, double lat, double lon)
{
    m_hayHome = activo;
    m_homeLat = lat;
    m_homeLon = lon;
    update();
}

void MapWidget::setOrigen(bool activo, double lat, double lon)
{
    if (activo == m_hayOrigen && (!activo || (lat == m_origenLat && lon == m_origenLon)))
        return;   // llega cada 5 s: solo se repinta si cambia
    m_hayOrigen = activo;
    m_origenLat = lat;
    m_origenLon = lon;
    update();
}

void MapWidget::dibujarCasita(QPainter &p, QPointF c)
{
    // Una casita: tejado (triángulo) + cuerpo (rectángulo) + puerta, centrada en el punto
    QPainterPath casa;
    casa.moveTo(c + QPointF(-13, -1));
    casa.lineTo(c + QPointF(0, -14));
    casa.lineTo(c + QPointF(13, -1));
    casa.lineTo(c + QPointF(9, -1));
    casa.lineTo(c + QPointF(9, 11));
    casa.lineTo(c + QPointF(-9, 11));
    casa.lineTo(c + QPointF(-9, -1));
    casa.closeSubpath();
    p.setPen(QPen(Qt::white, 2));
    p.setBrush(QColor(30, 140, 60));
    p.drawPath(casa);
    p.setPen(Qt::NoPen);
    p.setBrush(Qt::white);
    p.drawRect(QRectF(c + QPointF(-3, 3), QSizeF(6, 8)));   // puerta
    p.setBrush(Qt::NoBrush);
}

void MapWidget::setPuntos(const QList<PuntoMision> &puntos)
{
    m_puntos = puntos;
    update();   // redibujar con los puntos nuevos
}

// ---------- Descarga de teselas ----------

void MapWidget::setFuente(const FuenteMapa &fuente)
{
    if (fuente.id == m_fuente.id)
        return;                          // ① ¿mismo servidor? no hacer nada
    m_fuente = fuente;                   // ② guardar la ficha nueva
    m_teselas.clear();                   // ③ las imágenes eran del servidor anterior: tirarlas
    m_fallidas.clear();                  //    y olvidar las que fallaron
    if (m_zoom > m_fuente.zoomMax + kNivelesExtra)
        cambiarZoom(m_fuente.zoomMax + kNivelesExtra);   // ④ si estamos más cerca de lo que ofrece, retroceder
    update();                            // ⑤ redibujar
}

void MapWidget::pedirTesela(int z, int x, int y)
{
    const QString clave = QString("%1/%2/%3").arg(z).arg(x).arg(y);
    if (m_pendientes.contains(clave) || m_fallidas.contains(clave))
        return;   // ya se pidió, o ya falló: no insistir
    m_pendientes.insert(clave);

    // Rellenar la plantilla de la fuente con los números de esta tesela
    QString url = m_fuente.url;
    url.replace("{z}", QString::number(z));
    url.replace("{x}", QString::number(x));
    url.replace("{y}", QString::number(y));
    QNetworkRequest peticion((QUrl(url)));
    peticion.setTransferTimeout(kTiempoMaxRedMs);   // sin respuesta en 15 s: falla, no se queda colgada
    // OpenStreetMap exige que cada aplicación se identifique
    peticion.setHeader(QNetworkRequest::UserAgentHeader, "miniGcs-GRIFO/0.1 (Qt)");
    QNetworkReply *respuesta = m_red->get(peticion);

    // Cuando llegue la respuesta (unos milisegundos después), se ejecuta esta lambda
    const QString fuentePedida = m_fuente.id;   // recordar de qué servidor era esta petición
    connect(respuesta, &QNetworkReply::finished, this, [this, respuesta, clave, fuentePedida] {
        m_pendientes.remove(clave);
        if (fuentePedida != m_fuente.id) {
            // Llegó tarde: el usuario cambió de servidor mientras se descargaba
            respuesta->deleteLater();
            update();
            return;
        }
        QPixmap imagen;
        if (respuesta->error() == QNetworkReply::NoError && imagen.loadFromData(respuesta->readAll()))
            m_teselas.insert(clave, new QPixmap(imagen), (std::max)(1, imagen.width() * imagen.height() * 4 / 1024));
        else
            m_fallidas.insert(clave);
        respuesta->deleteLater();   // liberar la memoria de la respuesta
        update();                   // redibujar con la nueva imagen
    });
}

// ---------- Dibujo ----------

void MapWidget::mostrarBotonesZoom()
{
    if (m_btnAcercar)
        return;
    auto crear = [this](const QString &texto, const QString &ayuda) {
        auto *b = new QToolButton(this);
        b->setText(texto);
        b->setToolTip(ayuda);
        b->setFixedSize(34, 34);
        b->setCursor(Qt::PointingHandCursor);
        // Mismo estilo oscuro flotante que los controles de la pestaña Misión
        b->setStyleSheet("QToolButton { background: rgba(17,24,32,215); border: 1px solid rgba(52,67,79,230);"
                         " border-radius: 6px; font-size: 20px; font-weight: bold; color: #E6EDF2; }"
                         "QToolButton:hover { background: rgba(23,106,115,230); }");
        b->show();
        return b;
    };
    m_btnAcercar = crear("+", "Acercar (también con la rueda del ratón)");
    m_btnAlejar = crear("−", "Alejar");
    connect(m_btnAcercar, &QToolButton::clicked, this, &MapWidget::acercar);
    connect(m_btnAlejar, &QToolButton::clicked, this, &MapWidget::alejar);
    resizeEvent(nullptr);   // colocarlos ya
}

void MapWidget::resizeEvent(QResizeEvent *event)
{
    if (event)
        QWidget::resizeEvent(event);
    // Esquina superior derecha (arriba a la izquierda está el recuadro de zoom y centro)
    if (m_btnAcercar) {
        m_btnAcercar->move(width() - 44, 10);
        m_btnAlejar->move(width() - 44, 48);
    }
}

void MapWidget::setVehiculo(const Vehiculo &v)
{
    m_vehiculo = v;
    update();
}

void MapWidget::setTramoActivo(int objetivo)
{
    if (objetivo == m_tramoActivo)
        return;
    m_tramoActivo = objetivo;
    update();
}

void MapWidget::dibujarVehiculo(QPainter &p)
{
    const Vehiculo &v = m_vehiculo;
    const QPointF centro = mundoAPantalla(latLonAPixelMundo(v.lat, v.lon));

    // Escala real (metros por píxel de Web Mercator); con poco zoom, un tamaño mínimo para que se vea
    const double metrosPorPixel = 156543.03392 * std::cos(qDegreesToRadians(v.lat)) / (1 << m_zoom);
    const double proporcion = v.anchoM / std::max(v.largoM, 0.01);
    const double largo = (std::max)(v.largoM / metrosPorPixel, 34.0);

    dibujarIconoUgv(p, centro, largo, proporcion, v.rumboDeg, v.direccionDeg, v.viejo);

    // Posición vieja: decirlo, para no confundirla con la actual
    if (v.viejo) {
        const QString texto = QString("última posición hace %1 s").arg(v.edadS, 0, 'f', 0);
        const QRectF caja(centro.x() - 80, centro.y() + largo / 2 + 6, 160, 18);
        p.fillRect(caja, QColor(255, 255, 255, 220));
        p.setPen(QColor(198, 40, 40));
        p.drawText(caja, Qt::AlignCenter, texto);
    }
}

void MapWidget::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.fillRect(rect(), QColor(225, 225, 220));

    // 1) ¿Qué teselas caen dentro de la pantalla?
    const QPointF esquina = m_centro - QPointF(width() / 2.0, height() / 2.0);   // punto del mundo arriba-izquierda
    const int x0 = std::floor(esquina.x() / kTesela);
    const int y0 = std::floor(esquina.y() / kTesela);
    const int x1 = std::floor((esquina.x() + width()) / kTesela);
    const int y1 = std::floor((esquina.y() + height()) / kTesela);
    const int teselasPorLado = 1 << m_zoom;   // 2^zoom

    // 2) Dibujar cada tesela
    for (int ty = y0; ty <= y1; ++ty) {
        for (int tx = x0; tx <= x1; ++tx) {
            if (tx < 0 || ty < 0 || tx >= teselasPorLado || ty >= teselasPorLado)
                continue;   // fuera del mundo
            const QPointF posicion = mundoAPantalla(QPointF(tx * kTesela, ty * kTesela));
            // Sobre-zoom: usar la tesela "madre" del último nivel del servidor y ampliar su trozo
            const int extra = (std::max)(0, m_zoom - m_fuente.zoomMax);
            const int zs = m_zoom - extra, xs = tx >> extra, ys = ty >> extra;
            const QString clave = QString("%1/%2/%3").arg(zs).arg(xs).arg(ys);

            if (const QPixmap *tesela = m_teselas.object(clave)) {
                // Ya la tenemos: dibujar la imagen (o el trozo ampliado, en sobre-zoom)
                if (extra == 0) {
                    p.drawPixmap(posicion, *tesela);
                } else {
                    const double lado = double(tesela->width()) / (1 << extra);
                    const QRectF trozo((tx & ((1 << extra) - 1)) * lado, (ty & ((1 << extra) - 1)) * lado, lado, lado);
                    p.setRenderHint(QPainter::SmoothPixmapTransform);
                    p.drawPixmap(QRectF(posicion, QSizeF(kTesela + 0.5, kTesela + 0.5)), *tesela, trozo);
                }
            } else {
                // Aún no: dibujar el cuadro gris y pedirla a internet
                const QRectF r(posicion, QSizeF(kTesela, kTesela));
                p.setPen(QColor(185, 185, 180));
                p.drawRect(r);
                p.setPen(QColor(120, 120, 115));
                p.drawText(r, Qt::AlignCenter,
                           m_fallidas.contains(clave) ? clave + "\n(sin conexión)" : clave + "\ncargando…");
                pedirTesela(zs, xs, ys);
            }
        }
    }

    // Ruta y puntos de la misión
    p.setRenderHint(QPainter::Antialiasing);   // bordes suaves en círculos y líneas

    // a) Convertir cada punto (lat, lon) a su posición en pantalla
    QPolygonF ruta;
    for (const PuntoMision &punto : m_puntos)
        ruta << mundoAPantalla(latLonAPixelMundo(punto.lat, punto.lon));

    // b) La línea que une los puntos (discontinua)
    p.setPen(QPen(QColor(0, 160, 255), 2, Qt::DashLine));
    p.drawPolyline(ruta);

    // b1) Origen WP0 (lo fija el vehículo): cruz cian con su nombre, debajo de la misión
    if (m_hayOrigen) {
        const QPointF o = mundoAPantalla(latLonAPixelMundo(m_origenLat, m_origenLon));
        p.save();
        p.setRenderHint(QPainter::Antialiasing);
        p.setPen(QPen(QColor(20, 20, 20, 160), 5, Qt::SolidLine, Qt::RoundCap));
        p.drawLine(o + QPointF(-9, 0), o + QPointF(9, 0));
        p.drawLine(o + QPointF(0, -9), o + QPointF(0, 9));
        p.setPen(QPen(QColor(54, 184, 196), 2.5, Qt::SolidLine, Qt::RoundCap));
        p.drawLine(o + QPointF(-9, 0), o + QPointF(9, 0));
        p.drawLine(o + QPointF(0, -9), o + QPointF(0, 9));
        QFont f = p.font();
        f.setBold(true);
        p.setFont(f);
        p.setPen(QColor(20, 20, 20, 200));
        p.drawText(o + QPointF(12, -9), "WP0");
        p.setPen(QColor(54, 184, 196));
        p.drawText(o + QPointF(11, -10), "WP0");
        p.restore();
    }

    // b2) Home: tramo de despegue Home → punto 1 (punteado) y la casita
    if (m_hayHome) {
        const QPointF home = mundoAPantalla(latLonAPixelMundo(m_homeLat, m_homeLon));
        if (!ruta.isEmpty()) {
            p.setPen(QPen(QColor(30, 140, 60), 2, Qt::DotLine));
            p.drawLine(home, ruta.first());
        }
        dibujarCasita(p, home);
    }

    // b3) Tramo activo (el que está recorriendo el vehículo): punteado naranja, encima de la ruta
    if (m_tramoActivo >= 0 && m_tramoActivo < ruta.size()) {
        const bool desdeHome = m_tramoActivo == 0;
        if (!desdeHome || m_hayHome) {
            const QPointF inicio = desdeHome ? mundoAPantalla(latLonAPixelMundo(m_homeLat, m_homeLon))
                                             : ruta[m_tramoActivo - 1];
            p.setPen(QPen(QColor(255, 255, 255, 200), 7, Qt::SolidLine, Qt::RoundCap));   // halo para que se vea sobre satélite
            p.drawLine(inicio, ruta[m_tramoActivo]);
            p.setPen(QPen(QColor(255, 143, 0), 4, Qt::DashLine, Qt::RoundCap));
            p.drawLine(inicio, ruta[m_tramoActivo]);
        }
    }

    // c) Un círculo rojo numerado en cada punto
    for (int i = 0; i < ruta.size(); ++i) {
        p.setPen(QPen(Qt::white, 2));
        p.setBrush(QColor(220, 50, 50));
        p.drawEllipse(ruta[i], 10, 10);
        p.drawText(QRectF(ruta[i] - QPointF(10, 10), QSizeF(20, 20)), Qt::AlignCenter, QString::number(i + 1));
    }
    p.setBrush(Qt::NoBrush);   // dejar el pincel sin relleno para lo que viene después


    // 3) Cruz en el centro
    const QPointF c(width() / 2.0, height() / 2.0);
    p.setPen(QPen(Qt::red, 2));
    p.drawLine(c - QPointF(10, 0), c + QPointF(10, 0));
    p.drawLine(c - QPointF(0, 10), c + QPointF(0, 10));

    // 3a) Ubicación aproximada del PC: círculo de incertidumbre + cruz cian + etiqueta
    if (m_hayPc && (m_pcVerCruz || m_pcVerCirculo)) {
        const QPointF c = mundoAPantalla(latLonAPixelMundo(m_pcLat, m_pcLon));
        const double metrosPorPixel = 156543.03392 * std::cos(qDegreesToRadians(m_pcLat)) / std::pow(2.0, m_zoom);
        const double rIncert = m_pcPrecisionKm * 1000.0 / metrosPorPixel;
        p.setRenderHint(QPainter::Antialiasing);
        const QColor cian(54, 184, 196);
        if (m_pcVerCirculo && rIncert > 30 && rIncert < 4000) {
            p.setPen(QPen(QColor(54, 184, 196, 160), 1.5, Qt::DashLine));
            p.setBrush(QColor(54, 184, 196, 28));
            p.drawEllipse(c, rIncert, rIncert);
        }
        p.setBrush(Qt::NoBrush);
        if (m_pcVerCruz) {
        for (const auto &[ancho, color] : {std::pair{5.0, QColor(17, 24, 32, 200)}, std::pair{2.2, cian}}) {
            p.setPen(QPen(color, ancho, Qt::SolidLine, Qt::RoundCap));
            p.drawLine(c + QPointF(-16, 0), c + QPointF(-5, 0));
            p.drawLine(c + QPointF(5, 0), c + QPointF(16, 0));
            p.drawLine(c + QPointF(0, -16), c + QPointF(0, -5));
            p.drawLine(c + QPointF(0, 5), c + QPointF(0, 16));
            p.drawEllipse(c, 10, 10);
        }
        const QString texto = m_pcLugar.isEmpty() ? QString("Este PC") : "Este PC · " + m_pcLugar;
        QFont f = p.font();
        f.setBold(true);
        p.setFont(f);
        const QRectF caja = p.fontMetrics().boundingRect(texto).adjusted(-7, -4, 7, 4);
        const QRectF etiqueta = caja.translated(c + QPointF(20, -20) - caja.topLeft() - QPointF(0, caja.height() / 2));
        p.setPen(Qt::NoPen);
        p.setBrush(QColor(17, 24, 32, 215));
        p.drawRoundedRect(etiqueta, 5, 5);
        p.setPen(QColor(230, 237, 242));
        p.drawText(etiqueta, Qt::AlignCenter, texto);
        p.setBrush(Qt::NoBrush);
        }
    }

    // 3b) El vehículo, encima de todo (también de la cruz del centro)
    if (m_vehiculo.visible)
        dibujarVehiculo(p);

    // 4) Coordenadas del centro
    const QPointF geo = pixelMundoALatLon(m_centro);   // x = lon, y = lat
    const QString info = QString("Zoom: %1   Centro: %2, %3")
                             .arg(m_zoom > m_fuente.zoomMax ? QString("%1 (ampliado)").arg(m_zoom) : QString::number(m_zoom))
                             .arg(geo.y(), 0, 'f', 6)
                             .arg(geo.x(), 0, 'f', 6);
    p.fillRect(QRectF(5, 5, p.fontMetrics().horizontalAdvance(info) + 10, 22), QColor(255, 255, 255, 210));
    p.setPen(Qt::black);
    p.drawText(10, 21, info);

    // 5) Atribución (obligatoria): cada servidor tiene la suya
    const QString credito = m_fuente.credito;
    const int anchoCredito = p.fontMetrics().horizontalAdvance(credito) + 10;
    const QRectF cajaCredito(width() - anchoCredito, height() - 20, anchoCredito, 20);
    p.fillRect(cajaCredito, QColor(255, 255, 255, 210));
    p.drawText(cajaCredito, Qt::AlignCenter, credito);
}

// ---------- Mouse ----------

void MapWidget::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::RightButton)
        m_inicioClicDerecho = event->position().toPoint();
    if (event->button() == Qt::LeftButton) {
        m_arrastrando = true;
        m_ultimoMouse = event->position().toPoint();
        m_inicioClic = m_ultimoMouse;      // ⭐ NUEVO: recordar dónde empezó
        setCursor(Qt::ClosedHandCursor);   // manita cerrada: "te estoy agarrando"
    }
}

// ⭐ CAMBIADA: ahora hace dos trabajos
void MapWidget::mouseMoveEvent(QMouseEvent *event)
{
    const QPoint ahora = event->position().toPoint();

    // 1) Si se está arrastrando, mover el mapa
    if (m_arrastrando) {
        const QPoint delta = ahora - m_ultimoMouse;   // cuánto se movió desde la última vez
        mover(-delta.x(), -delta.y());                 // la cámara va al revés que la mano
        m_ultimoMouse = ahora;
    }

    // 2) Siempre: avisar de las coordenadas que hay bajo el cursor
    const QPointF geo = pixelMundoALatLon(pantallaAPixelMundo(ahora));   // x = lon, y = lat
    emit cursorMovido(geo.y(), geo.x());
}

// ⭐ CAMBIADA: ahora distingue clic de arrastre
void MapWidget::mouseReleaseEvent(QMouseEvent *event)
{
    // Clic derecho (sin arrastrar) = poner Home
    if (event->button() == Qt::RightButton
        && (event->position().toPoint() - m_inicioClicDerecho).manhattanLength() < 5) {
        const QPointF geo = pixelMundoALatLon(pantallaAPixelMundo(event->position()));
        emit homeSeleccionado(geo.y(), geo.x());
    }
    if (event->button() == Qt::LeftButton) {
        m_arrastrando = false;
        setCursor(Qt::OpenHandCursor);

        // ¿Fue un clic o un arrastre? Si el mouse casi no se movió, es un clic
        const QPoint suelta = event->position().toPoint();
        if ((suelta - m_inicioClic).manhattanLength() < 5) {
            const QPointF geo = pixelMundoALatLon(pantallaAPixelMundo(suelta));
            emit puntoSeleccionado(geo.y(), geo.x());
        }
    }
}

void MapWidget::wheelEvent(QWheelEvent *event)
{
    // Un "clic" de rueda de ratón vale 120. El trackpad del Mac envía muchos
    // valores pequeños, así que los acumulamos y cambiamos el zoom cada 120.
    m_acumuladoRueda += event->angleDelta().y();
    while (m_acumuladoRueda >= 120) {
        acercar();
        m_acumuladoRueda -= 120;
    }
    while (m_acumuladoRueda <= -120) {
        alejar();
        m_acumuladoRueda += 120;
    }
}