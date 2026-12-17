#ifndef MAPWIDGET_H
#define MAPWIDGET_H

#include <QCache>
#include <QHash>
#include <QPixmap>
#include <QPoint>
#include <QPointF>
#include <QSet>
#include <QToolButton>
#include <QWidget>

#include "fuentesmapa.h"
#include "puntomision.h"

class QNetworkAccessManager;
class QPainter;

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
    QRectF limitesGeo() const;   // zona visible: x = longitud, y = latitud (izquierda/arriba = oeste/norte)
    void setPuntos(const QList<PuntoMision> &puntos);   // puntos de la misión a dibujar
    void setHome(bool activo, double lat = 0.0, double lon = 0.0);   // punto de despegue y regreso
    void setOrigen(bool activo, double lat = 0.0, double lon = 0.0); // WP0 que fijó el vehículo (cruz)

    // Vehículo sobre el mapa (solo en Operación). El mapa NO lo sigue: el operador mueve el mapa.
    //   edadS: segundos desde el último dato; si es viejo se dibuja en gris con "hace N s"
    struct Vehiculo {
        bool visible = false;
        double lat = 0, lon = 0, rumboDeg = 0, direccionDeg = 0;
        double largoM = 0.450, anchoM = 0.285; // tamaño real, para dibujarlo a escala
        bool viejo = false;
        double edadS = 0;
    };
    void setVehiculo(const Vehiculo &v);
    // Tramo de la misión que está recorriendo: el que llega al waypoint 'objetivo' (desde 0).
    // -1 = ninguno. Se resalta con una línea punteada naranja sobre la ruta.
    void setTramoActivo(int objetivo);
    // Botones + / − dibujados encima del mapa (esquina superior derecha), para pestañas sin barra de zoom
    void mostrarBotonesZoom();
    // Centrar en un punto con un zoom dado (por ejemplo, al localizar el PC)
    void irA(double lat, double lon, int zoom);
    // Ubicación aproximada del PC (por su IP): una cruz cian con su círculo de incertidumbre
    void setUbicacionPc(bool visible, double lat = 0.0, double lon = 0.0,
                        const QString &lugar = QString(), double precisionKm = 0.0);
    // Qué partes se dibujan: la cruz con su etiqueta y el círculo de incertidumbre
    void setPartesUbicacionPc(bool cruz, bool circulo);

signals:
    void zoomCambiado(int zoom);
    void cursorMovido(double lat, double lon);        //  el mouse pasa por encima del mapa
    void puntoSeleccionado(double lat, double lon);   //  clic (sin arrastrar) en el mapa
    void homeSeleccionado(double lat, double lon);    // clic DERECHO en el mapa

protected:
    void paintEvent(QPaintEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
    void wheelEvent(QWheelEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;

private:
    void cambiarZoom(int nuevoZoom);
    static void dibujarCasita(QPainter &p, QPointF centro);
    void dibujarVehiculo(QPainter &p);

    // Conversiones de coordenadas
    QPointF latLonAPixelMundo(double lat, double lon) const;
    QPointF pixelMundoALatLon(QPointF pixel) const;   // devuelve x = lon, y = lat
    QPointF mundoAPantalla(QPointF pixel) const;
    QPointF pantallaAPixelMundo(QPointF pantalla) const;   // ⭐ NUEVO: la inversa

    static constexpr int kTesela = 256;   // tamaño de cada tesela en píxeles

    // Descarga de teselas
    void pedirTesela(int z, int x, int y);
    QNetworkAccessManager *m_red;
    QCache<QString, QPixmap> m_teselas;  // ya descargadas: "z/x/y" → imagen (con límite de memoria)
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
    bool m_hayHome = false;
    double m_homeLat = 0.0, m_homeLon = 0.0;
    bool m_hayOrigen = false;
    double m_origenLat = 0.0, m_origenLon = 0.0;
    QPoint m_inicioClicDerecho;  // dónde se pulsó el botón derecho
    Vehiculo m_vehiculo;
    QToolButton *m_btnAcercar = nullptr, *m_btnAlejar = nullptr;
    int m_tramoActivo = -1;
    bool m_hayPc = false;
    double m_pcLat = 0.0, m_pcLon = 0.0, m_pcPrecisionKm = 0.0;
    QString m_pcLugar;
    bool m_pcVerCruz = true, m_pcVerCirculo = true;
};

#endif // MAPWIDGET_H