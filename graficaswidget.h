#ifndef GRAFICASWIDGET_H
#define GRAFICASWIDGET_H

#include <QPointF>
#include <QTimer>
#include <QVector>
#include <QWidget>

#include "muestracontrol.h"

namespace Ui {
class GraficasWidget;
}

// Pestaña "Gráficas": control y guiado en tiempo real, al estilo de los Scopes de Simulink
class GraficasWidget : public QWidget
{
    Q_OBJECT

public:
    explicit GraficasWidget(QWidget *parent = nullptr);
    ~GraficasWidget() override;

public slots:
    // Punto de entrada de los datos: hoy lo llama la demostración; mañana, el datalink
    void nuevaMuestra(const MuestraControl &m);

private:
    void configurarScopes();
    void pasoDemostracion();   // un paso del UGV simulado
    void reiniciarDemostracion();

    Ui::GraficasWidget *ui;
    QTimer m_timerDemo;
    class QLabel *m_lblDemo = nullptr;

    // Índices de las series de cada scope
    int m_sVRef, m_sV, m_sPsiRef, m_sPsi, m_sDeltaRef, m_sDelta;
    int m_sVlRef, m_sVl, m_sVrRef, m_sVr, m_sXte, m_sDist;

    // Estado del UGV simulado (ejes NED en metros)
    struct Demo
    {
        double t = 0, n = 0, e = 0, psi = 0, v = 0, delta = 0;
        int objetivo = 1;
        QVector<QPointF> ruta;   // x = Norte, y = Este
    } m_demo;
};

#endif // GRAFICASWIDGET_H
