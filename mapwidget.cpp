#include "mapwidget.h"

#include <QMouseEvent>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QPainter>
#include <QWheelEvent>
#include <cmath>

MapWidget::MapWidget(QWidget *parent)
    : QWidget{parent}
{
    setCursor(Qt::OpenHandCursor);   // manita abierta: "puedes arrastrarme"
    setMouseTracking(true);          // ⭐ NUEVO: recibir mouseMoveEvent aunque no haya botón pulsado
    m_red = new QNetworkAccessManager(this);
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

// ---------- Navegación ----------

void MapWidget::centrarEn(double lat, double lon)
{
    m_centro = latLonAPixelMundo(lat, lon);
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
    if (nuevoZoom < 2 || nuevoZoom > m_fuente.zoomMax || nuevoZoom == m_zoom)
        return;   // fuera de límites o sin cambios: no hacer nada
    // Al subir un nivel de zoom el mundo mide el DOBLE: el centro también se duplica
    m_centro *= std::pow(2.0, nuevoZoom - m_zoom);
    m_zoom = nuevoZoom;
    update();
    emit zoomCambiado(m_zoom);   // avisar a quien esté escuchando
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
    if (m_zoom > m_fuente.zoomMax)
        cambiarZoom(m_fuente.zoomMax);   // ④ si estamos más cerca de lo que ofrece, retroceder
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
    QNetworkRequest peticion{QUrl(url)};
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
            m_teselas.insert(clave, imagen);
        else
            m_fallidas.insert(clave);
        respuesta->deleteLater();   // liberar la memoria de la respuesta
        update();                   // redibujar con la nueva imagen
    });
}

// ---------- Dibujo ----------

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
            const QString clave = QString("%1/%2/%3").arg(m_zoom).arg(tx).arg(ty);

            if (m_teselas.contains(clave)) {
                // Ya la tenemos: dibujar la imagen
                p.drawPixmap(posicion, m_teselas.value(clave));
            } else {
                // Aún no: dibujar el cuadro gris y pedirla a internet
                const QRectF r(posicion, QSizeF(kTesela, kTesela));
                p.setPen(QColor(185, 185, 180));
                p.drawRect(r);
                p.setPen(QColor(120, 120, 115));
                p.drawText(r, Qt::AlignCenter,
                           m_fallidas.contains(clave) ? clave + "\n(sin conexión)" : clave + "\ncargando…");
                pedirTesela(m_zoom, tx, ty);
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

    // 4) Coordenadas del centro
    const QPointF geo = pixelMundoALatLon(m_centro);   // x = lon, y = lat
    const QString info = QString("Zoom: %1   Centro: %2, %3")
                             .arg(m_zoom)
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