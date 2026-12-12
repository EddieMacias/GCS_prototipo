#ifndef SLAMWIDGET_H
#define SLAMWIDGET_H

#include <QLineF>
#include <QPointF>
#include <QTimer>
#include <QVector>
#include <QWidget>

namespace Ui {
class SlamWidget;
}

// Pestaña "SLAM": mapa de ocupación que se va construyendo mientras el UGV explora.
// Hoy lo genera una demostración con un lidar virtual; mañana llegará desde la Raspberry Pi.
class SlamWidget : public QWidget
{
    Q_OBJECT

public:
    explicit SlamWidget(QWidget *parent = nullptr);
    ~SlamWidget() override;

private:
    void pasoDemostracion();
    void reiniciarDemostracion();
    void actualizarEtiquetas();

    Ui::SlamWidget *ui;
    QTimer m_timerDemo;

    // Demostración: un recinto con paredes y obstáculos, y un UGV que lo recorre
    QVector<QLineF> m_paredes;       // en metros (x = Este, y = Norte)
    QVector<QPointF> m_ruta;
    int m_objetivo = 1;
    QPointF m_pos;
    double m_rumbo = 0.0;            // grados, 0 = Norte
};

#endif // SLAMWIDGET_H
