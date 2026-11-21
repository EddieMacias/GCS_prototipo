#ifndef MAPWIDGET_H
#define MAPWIDGET_H

#include <QHash>
#include <QPixmap>
#include <QPoint>
#include <QPointF>
#include <QSet>
#include <QWidget>

#include "fuentesmapa.h"
#include "puntomision.h"

class QNetworkAccessManager;

class MapWidget : public QWidget
{
    Q_OBJECT
public:
    explicit MapWidget(QWidget *parent = nullptr);

    void setFuente(const FuenteMapa &fuente);

    void centrarEn(double lat, double lon);
    void mover(double dx, double dy);
    void acercar();
    void alejar();
    int zoom() const { return m_zoom; }
    void setPuntos(const QList<PuntoMision> &puntos);   // puntos de la misión a dibujar

signals:
    void zoomCambiado(int zoom);
    void cursorMovido(double lat, double lon);        //  el mouse pasa por encima del mapa
    void puntoSeleccionado(double lat, double lon);   //  clic (sin arrastrar) en el mapa

protected:
    void paintEvent(QPaintEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
    void wheelEvent(QWheelEvent *event) override;

private:
    void cambiarZoom(int nuevoZoom);

    // Conversiones de coordenadas
    QPointF latLonAPixelMundo(double lat, double lon) const;
    QPointF pixelMundoALatLon(QPointF pixel) const;   // devuelve x = lon, y = lat
    QPointF mundoAPantalla(QPointF pixel) const;
    QPointF pantallaAPixelMundo(QPointF pantalla) const;   // ⭐ NUEVO: la inversa

    static constexpr int kTesela = 256;   // tamaño de cada tesela en píxeles

    // Descarga de teselas
    void pedirTesela(int z, int x, int y);
    QNetworkAccessManager *m_red;
    QHash<QString, QPixmap> m_teselas;   // ya descargadas: "z/x/y" → imagen
    QSet<QString> m_pendientes;          // pedidas, esperando respuesta
    QSet<QString> m_fallidas;            // no se pudieron descargar
    FuenteMapa m_fuente = catalogoMapas().first();   // ficha actual: empieza con la 1ª (OpenStreetMap)

    QPointF m_centro;            // centro de la pantalla, en píxeles del MUNDO
    int m_zoom = 15;
    bool m_arrastrando = false;  // ¿está el botón del mouse pulsado?
    QPoint m_ultimoMouse;        // dónde estaba el mouse en el evento anterior
    QPoint m_inicioClic;         // ⭐ NUEVO: dónde se pulsó (para distinguir clic de arrastre)
    int m_acumuladoRueda = 0;    // para el trackpad del Mac (ver wheelEvent)
    QList<PuntoMision> m_puntos; // copia de los puntos, solo para dibujarlos
};

#endif // MAPWIDGET_H