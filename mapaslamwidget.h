#ifndef MAPASLAMWIDGET_H
#define MAPASLAMWIDGET_H

#include <QImage>
#include <QPointF>
#include <QVector>
#include <QWidget>

// Mapa de ocupación (occupancy grid) del SLAM.
// Cada celda guarda su "log-odds": < 0 = libre, > 0 = ocupada, 0 = sin explorar.
// Coordenadas en metros (x = Este, y = Norte), con el origen en el centro de la cuadrícula.
class MapaSlamWidget : public QWidget
{
    Q_OBJECT
public:
    explicit MapaSlamWidget(QWidget *parent = nullptr);

    void reiniciar(int celdasAncho, int celdasAlto, double resolucion);   // resolución en m/celda
    void marcarRayo(QPointF desde, QPointF hasta, bool impacto);          // un rayo del lidar
    void setPose(QPointF posicion, double rumboGrados, double direccionGrados = 0.0);
    void setSeguirRobot(bool seguir);

    double resolucion() const { return m_resolucion; }
    double fraccionExplorada() const;
    QImage imagen() const { return m_imagen; }

signals:
    void seguimientoDesactivado();   // el usuario arrastró el mapa
    void seguimientoActivado();      // pulsó el botón "centrar en el UGV"

protected:
    void paintEvent(QPaintEvent *event) override;
    void wheelEvent(QWheelEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;

private:
    QPoint aCelda(QPointF metros) const;
    double escala() const;              // píxeles de pantalla por celda
    QPointF centroSeguimiento() const;  // desplazamiento que deja al UGV en el centro
    void zoom(double factor);
    void actualizarCelda(int cx, int cy, float incremento);

    int m_ancho = 0, m_alto = 0;
    double m_resolucion = 0.05;
    QVector<float> m_logOdds;
    QImage m_imagen;              // una imagen en grises que se va pintando celda a celda
    QPointF m_pose;
    double m_rumbo = 0.0;
    double m_direccion = 0.0;   // ángulo de las ruedas delanteras (°)
    QVector<QPointF> m_trayectoria;

    double m_zoom = 1.0;          // multiplicador sobre "que quepa entero"
    QPointF m_desplazamiento;     // píxeles de pantalla
    QPoint m_ultimoMouse;
    bool m_seguir = true;
    class QToolButton *m_btnAcercar = nullptr, *m_btnAlejar = nullptr, *m_btnCentrar = nullptr;
};

#endif // MAPASLAMWIDGET_H
