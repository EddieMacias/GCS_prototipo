#ifndef SALUDSISTEMAWIDGET_H
#define SALUDSISTEMAWIDGET_H

#include <QVector>
#include <QWidget>

class ChecklistMision;
class QCheckBox;
class QComboBox;
class QDoubleSpinBox;
class QGroupBox;
class QLabel;
class QPlainTextEdit;
class QTimer;
class SaludSistema;
class SemaforoWidget;
class TelemetriaVehiculo;

// Pestaña "System Health": un semáforo por sensor del vehículo elegido, semáforo general,
// la variable systemHealth, timeouts editables, eventos de los sensores y el simulador
// (que hace de vehículo para esta pestaña y para la del Checklist).
class SaludSistemaWidget : public QWidget
{
    Q_OBJECT

public:
    SaludSistemaWidget(SaludSistema *salud, ChecklistMision *checklist, QWidget *parent = nullptr);
    QComboBox *selectorVehiculo() const { return m_cmbVehiculo; }
    void setBaseRtkHabilitada(bool habilitada);   // lo dice la pestaña Comunicaciones
    // Posición del vehículo (simulado): los GNSS simulados dan posiciones alrededor de ella
    void setTelemetria(const TelemetriaVehiculo *telemetria) { m_telemetria = telemetria; }
    // UGV simulado: velocidad y si recorre la misión en cuanto se activa la simulación
    double velocidadSimulada() const;
    bool arranqueAutomatico() const;

signals:
    void simulacionCambiada(bool activa);   // se marcó o desmarcó "Simular el vehículo"
    void velocidadSimuladaCambiada(double metrosPorSegundo);

private:
    void construirSensores();     // filas de la tabla según el vehículo
    void refrescar();
    void registrar(const QString &texto);
    void pasoSimulador();

    struct Fila {
        SemaforoWidget *led;
        QLabel *ultimo, *frecuencia, *estado;
    };

    SaludSistema *m_salud;
    ChecklistMision *m_checklist;

    QComboBox *m_cmbVehiculo;
    SemaforoWidget *m_ledGeneral;
    QLabel *m_lblGeneral, *m_lblVariable;
    QLabel *m_lblModoGnss, *m_lblBaseRtk;   // recuadro "Posicionamiento GNSS"
    QGroupBox *m_grupoSensores;
    QWidget *m_tablaSensores = nullptr;   // se rehace al cambiar de vehículo
    QVector<Fila> m_filas;
    QPlainTextEdit *m_registro;

    // Simulador
    QCheckBox *m_chkSimular, *m_chkCortarEnlace, *m_chkBateriaBaja, *m_chkEcoCorrupto, *m_chkPerderEco;
    QComboBox *m_cmbFixSim;            // modo simulado del M9N (GPS1)
    QComboBox *m_cmbFix2Sim;
    QDoubleSpinBox *m_spnVelSim;       // velocidad del UGV simulado (m/s)
    QCheckBox *m_chkArranqueSim;       // recorrer la misión al activar la simulación (sin checklist)           // modo simulado del ZED-F9P (GPS2), o "No instalado"
    QWidget *m_cajaFallas = nullptr;
    QVector<QCheckBox *> m_chkFalla;   // uno por sensor (el 0, enlace, queda vacío)
    QVector<double> m_simContador;
    struct SimOrigen {                 // el vehículo simulado fija WP0 como la Zynq (ICD 4.2b)
        int n = 0;
        double sumaLat = 0, sumaLon = 0, lat = 0, lon = 0;
        bool fijado = false;
        int ticksDesdeEnvio = 0;
    } m_simOrigen;
    QTimer *m_simReloj;
    const TelemetriaVehiculo *m_telemetria = nullptr;
};

// Tira compacta para la barra de estado: se ve desde todas las pestañas.
// Al hacer clic emite 'pulsada' (MainWindow la usa para ir a la pestaña).
class BarraSaludWidget : public QWidget
{
    Q_OBJECT

public:
    explicit BarraSaludWidget(SaludSistema *salud, QWidget *parent = nullptr);

signals:
    void pulsada();

protected:
    void mousePressEvent(QMouseEvent *) override;

private:
    void construir();

    SaludSistema *m_salud;
    QWidget *m_contenido = nullptr;
    SemaforoWidget *m_ledGeneral = nullptr;
    QVector<SemaforoWidget *> m_leds;
};

// Mini System Health para la pestaña Operación: solo MIRA, no configura nada.
// Semáforo general, un semáforo por sensor, GPS, batería y edad del enlace.
// Clic → MainWindow abre la pestaña completa.
class MiniSaludWidget : public QWidget
{
    Q_OBJECT

public:
    MiniSaludWidget(SaludSistema *salud, ChecklistMision *checklist, QWidget *parent = nullptr);

signals:
    void pulsada();

protected:
    void mousePressEvent(QMouseEvent *) override;

private:
    void construir();     // semáforos según el vehículo
    void refrescar();

    SaludSistema *m_salud;
    ChecklistMision *m_checklist;
    SemaforoWidget *m_ledGeneral;
    QLabel *m_lblGeneral, *m_lblGps, *m_lblBateria, *m_lblEnlace;
    QWidget *m_cajaSensores = nullptr;
    QVector<SemaforoWidget *> m_leds;
};

// Franja roja de alarma: aparece cuando un sensor que estaba en verde pasa a rojo
// (no al arrancar, cuando todavía no ha llegado nada). Se oculta sola cuando todo
// vuelve a verde, o con "Entendido" hasta la próxima falla.
class AlarmaSaludWidget : public QWidget
{
    Q_OBJECT

public:
    explicit AlarmaSaludWidget(SaludSistema *salud, QWidget *parent = nullptr);

private:
    void mostrar();

    SaludSistema *m_salud;
    QLabel *m_texto;
};

#endif // SALUDSISTEMAWIDGET_H
