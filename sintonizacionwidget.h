#ifndef SINTONIZACIONWIDGET_H
#define SINTONIZACIONWIDGET_H

#include "simuladorsintonizacion.h"

#include <QElapsedTimer>
#include <QGroupBox>
#include <QList>
#include <QPointer>
#include <QWidget>
#include <functional>

class GraficaRespuesta;
class QCheckBox;
class QComboBox;
class QDoubleSpinBox;
class QLabel;
class QPushButton;
class QSlider;
class QStackedWidget;
class QTimer;
class SemaforoWidget;

// Un lazo que se puede probar desde un bloque
struct LazoPrueba {
    QString nombre;
    LazoSintonia lazo;
};

// Lo que el bloque necesita saber del resto de la pestaña (lo da SintonizacionWidget)
struct ContextoPrueba {
    std::function<void(LazoSintonia, GananciasPid &, GananciasPid &)> ganancias;
    std::function<ParametrosPlanta()> planta;
    std::function<double(LazoSintonia)> limite;            // |consigna| máxima
    std::function<QString(LazoSintonia)> unidad;           // de la consigna y la medida
    std::function<QString(LazoSintonia)> titulo;           // de la gráfica (vacío = nombre del lazo)
    std::function<QString(LazoSintonia)> unidadSalida;     // de la salida del PID
    std::function<int()> modo;                             // SintonizacionWidget::Modo
    std::function<double()> periodoEnlace;                 // s entre consignas (0.2 = 5 Hz)
    std::function<bool()> simularEnlace;                   // consigna retenida a la tasa del enlace
    std::function<bool(QString *motivo)> puedeIniciarEnVehiculo;   // seguridad (modo Banco / HIL)
    std::function<int()> nuevoIdPrueba;
};

// ---------------------------------------------------------------------------------------------
// Un bloque de sintonización: las ganancias de un controlador + la consigna de prueba +
// las gráficas y las métricas de la respuesta.
// El UGV tiene dos: control propulsivo (PID de los motores) y control de dirección (steering).
// ---------------------------------------------------------------------------------------------
class BloquePrueba : public QGroupBox
{
    Q_OBJECT
public:
    BloquePrueba(const QString &titulo, QGroupBox *grupoGanancias, const QList<LazoPrueba> &lazos,
                 const ContextoPrueba &ctx, bool conVelocidadAvance, QWidget *parent = nullptr);

    bool enCurso() const;
    void detener(const QString &motivo);
    void setInicioPermitido(bool permitido);   // otro bloque está probando
    void actualizarUnidades();
    LazoSintonia lazoActual() const;
    const QVector<MuestraSintonia> &muestras() const { return m_muestras; }
    MetricasEscalon metricas() const { return m_metricas; }

    // Para las pruebas automáticas: completar la simulación sin esperar el tiempo real
    void ejecutarSimulacionCompleta();

signals:
    void pruebaIniciada();
    void pruebaTerminada();
    void enviarGananciasSolicitado();
    void evento(const QString &texto);

private:
    void iniciar();
    void avanzar();          // temporizador: simulación en tiempo real
    void pasoSimulacion();
    void terminar();
    void mostrarMetricas();
    void exportarCsv();
    GeneradorConsigna generador() const;
    void actualizarControles();

    QList<LazoPrueba> m_lazos;
    ContextoPrueba m_ctx;

    QComboBox *m_cmbLazo = nullptr;
    QComboBox *m_cmbSenal = nullptr;
    QDoubleSpinBox *m_spnOffset = nullptr, *m_spnAmplitud = nullptr, *m_spnPeriodo = nullptr, *m_spnDuracion = nullptr;
    QDoubleSpinBox *m_spnVelAvance = nullptr;
    QLabel *m_lblPeriodo = nullptr;
    QSlider *m_sldManual = nullptr;
    QLabel *m_lblManual = nullptr;
    QWidget *m_filaManual = nullptr;
    QPushButton *m_btnIniciar = nullptr, *m_btnDetener = nullptr, *m_btnEnviar = nullptr, *m_btnCsv = nullptr;
    QLabel *m_lblEstado = nullptr, *m_lblMetricas = nullptr;
    GraficaRespuesta *m_grafica = nullptr, *m_graficaSalida = nullptr;
    int m_sRef = -1, m_sMedida = -1, m_sMedida2 = -1, m_sAnterior = -1, m_sTelemetria = -1, m_sSalida = -1, m_sSalida2 = -1;

    QTimer *m_temporizador = nullptr;
    QElapsedTimer m_reloj;
    SimuladorSintonizacion m_sim;
    GeneradorConsigna m_gen;
    QVector<MuestraSintonia> m_muestras;
    QVector<QPointF> m_anterior;
    MetricasEscalon m_metricas;
    LazoSintonia m_lazoEnCurso = LazoSintonia::UgvRuedaIzq;
    double m_refAplicada = 0;      // consigna que "tiene" la Zynq (retenida hasta la siguiente)
    double m_proximoEnvio = 0;     // s: próxima consigna que sale de GRIFO
    double m_proximaTelemetria = 0;
    int m_idPrueba = 0;
    bool m_inicioPermitido = true;
};

// ---------------------------------------------------------------------------------------------
// Pestaña "Sintonización": prueba de los controladores con un BYPASS del guiado.
// GRIFO envía la consigna (velocidad o ángulo) directamente a los controladores de la Zynq,
// a la misma tasa que la telemetría (5 Hz o 1 Hz); la Zynq la retiene hasta la siguiente.
// La respuesta llega por telemetría a esa misma tasa (métricas aproximadas) y queda completa,
// a 100 Hz, en el log de la SD para el ajuste fino después.
// ---------------------------------------------------------------------------------------------
class SintonizacionWidget : public QWidget
{
    Q_OBJECT
public:
    enum Modo { Simulacion = 0, Banco = 1, Hil = 2 };

    explicit SintonizacionWidget(QWidget *parent = nullptr);

    // UGV: grupo del PID de los motores, grupo del PID de dirección y panel de bloqueo de ganancias
    void setUgv(QGroupBox *pidMotores, QGroupBox *pidDireccion, QWidget *panelBloqueo,
                std::function<ParametrosPlanta()> parametros, std::function<bool()> desbloqueadas);
    void setUav(QGroupBox *pidUav, QWidget *panelBloqueo, std::function<bool()> desbloqueadas);
    void setVehiculoAereo(bool aereo);
    void setEstadoGanancias(bool confirmadas, const QString &detalle);   // eco del envío de ganancias
    void setEnlaceDisponible(bool disponible) { m_enlace = disponible; }

    QList<BloquePrueba *> bloques() const { return m_bloques; }
    int modo() const;

public slots:
    void parada();   // botón PARADA: detiene todas las pruebas

signals:
    void enviarGananciasSolicitado();
    void evento(const QString &texto);

private:
    QWidget *crearBarraSuperior();
    void conectarBloque(BloquePrueba *b);
    void actualizarSeguridad();
    bool puedeIniciarEnVehiculo(QString *motivo) const;
    ContextoPrueba contexto();
    double limite(LazoSintonia lazo) const;
    QString unidad(LazoSintonia lazo) const;

    QStackedWidget *m_paginas = nullptr;
    QWidget *m_paginaUgv = nullptr, *m_paginaUav = nullptr;
    QComboBox *m_cmbVehiculo = nullptr, *m_cmbModo = nullptr, *m_cmbTasa = nullptr;
    QCheckBox *m_chkSimularEnlace = nullptr;
    QWidget *m_filaSeguridad = nullptr;
    QList<QCheckBox *> m_chkSeguridad;
    QLabel *m_lblAvisoModo = nullptr;
    SemaforoWidget *m_ledGanancias = nullptr;
    QLabel *m_lblGanancias = nullptr;
    QPushButton *m_btnParada = nullptr;
    QList<BloquePrueba *> m_bloques;

    QPointer<QGroupBox> m_pidMotores, m_pidDireccion, m_pidUav;
    std::function<ParametrosPlanta()> m_parametrosUgv;
    std::function<bool()> m_desbloqueadasUgv, m_desbloqueadasUav;
    bool m_enlace = false;
};

#endif // SINTONIZACIONWIDGET_H
