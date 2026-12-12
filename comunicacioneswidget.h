#ifndef COMUNICACIONESWIDGET_H
#define COMUNICACIONESWIDGET_H

#include "pruebaxbee.h"

#include <QWidget>

class QCheckBox;
class QComboBox;
class QDoubleSpinBox;
class QGroupBox;
class QLabel;
class QLineEdit;
class QProgressBar;
class QPushButton;
class QSpinBox;
class SemaforoWidget;

// ---------------------------------------------------------------------------------------------
// Pestaña "Comunicaciones" (lo primero en campo: conectar y comprobar el enlace).
//
//   Columna izquierda                     Columna derecha
//   ┌ Datalink (XBee · MAVLink 2) ┐       ┌ Cámara (RPi, Wi-Fi) ┐
//   └ Base RTK (plegable, futuro) ┘       ├ Calidad del enlace  ┤
//                                         └ Prueba del XBee (líneas numeradas) ┘
//
// La conexión MAVLink real todavía no está: los indicadores de calidad muestran "—" y quedan
// preparados para GRIFO_LINK_STATS, RADIO_STATUS y el conteo de paquetes de la bajada.
// ---------------------------------------------------------------------------------------------
class ComunicacionesWidget : public QWidget
{
    Q_OBJECT

public:
    explicit ComunicacionesWidget(QWidget *parent = nullptr);
    bool baseRtkHabilitada() const;
    int perfilTelemetria() const;   // GRIFO_TELEMETRY_PROFILE: 0 MÍNIMO, 1 NORMAL, 2 AJUSTE EN MESA

    // Presupuesto de la bajada (B/s) de cada perfil según el ICD, sección 6
    static int bytesPorSegundo(bool quad, int perfil);

signals:
    void baseRtkCambiada(bool habilitada);   // se marcó o desmarcó "Base RTK"
    void perfilCambiado(int perfil);

private:
    QGroupBox *crearDatalink();
    QGroupBox *crearRtk();
    QGroupBox *crearCamara();
    QGroupBox *crearCalidad();
    QGroupBox *crearPruebaXbee();
    void refrescarPuertos();
    void actualizarPresupuesto();
    void aplicarRtk();
    void guardar() const;

    // Datalink
    QComboBox *m_cmbPuerto = nullptr, *m_cmbBaudios = nullptr, *m_cmbPerfil = nullptr;
    QSpinBox *m_spnSysGcs = nullptr, *m_spnSysVehiculo = nullptr;
    QLabel *m_lblPresupuesto = nullptr, *m_lblEstado = nullptr;
    QPushButton *m_btnConectar = nullptr;
    // Base RTK
    QGroupBox *m_grpRtk = nullptr;
    QWidget *m_contenidoRtk = nullptr;
    QComboBox *m_cmbPuertoRtk = nullptr, *m_cmbBaudiosRtk = nullptr, *m_cmbModoRtk = nullptr;
    QSpinBox *m_spnSurveyTiempo = nullptr;
    QDoubleSpinBox *m_spnSurveyPrecision = nullptr;
    QLabel *m_lblEstadoRtk = nullptr;
    // Cámara
    QLineEdit *m_ledUrlCamara = nullptr;
    QLabel *m_lblEstadoCamara = nullptr;
    // Prueba del XBee
    PruebaXbee *m_prueba = nullptr;
    QSpinBox *m_spnLineas = nullptr, *m_spnLongitud = nullptr;
    QComboBox *m_cmbModoPrueba = nullptr;
    QPushButton *m_btnPrueba = nullptr;
    QProgressBar *m_barra = nullptr;
    QLabel *m_lblResultado = nullptr;
    bool m_cargando = true;   // no guardar ajustes mientras se restauran
};

#endif // COMUNICACIONESWIDGET_H
