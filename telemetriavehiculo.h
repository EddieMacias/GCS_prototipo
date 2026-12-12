#ifndef TELEMETRIAVEHICULO_H
#define TELEMETRIAVEHICULO_H

#include <QElapsedTimer>
#include <QObject>
#include <QString>

// Estado del vehículo tal como lo ve GRIFO. Hoy lo llena el simulador; con MAVLink vendrá de:
//   lat, lon, rumbo   → GLOBAL_POSITION_INT (lat, lon, hdg)
//   velocidad         → VFR_HUD.groundspeed
//   direccion         → UGV_CONTROL_STATUS.delta_ref (ángulo del servo de dirección)
//   ruedaIzq/ruedaDer → UGV_CONTROL_STATUS.wl / wr (convertidas a m/s con el radio de rueda)
//   wpActual          → MISSION_CURRENT.seq
//   modo              → HEARTBEAT.custom_mode (GRIFO_MODE)
struct EstadoVehiculo {
    double lat = 0.0, lon = 0.0;
    double rumboDeg = 0.0;        // 0 = norte, sentido horario (igual que NED)
    double velocidad = 0.0;       // m/s
    double direccionDeg = 0.0;    // ángulo de las ruedas delanteras (+ = a la derecha)
    double ruedaIzq = 0.0, ruedaDer = 0.0;   // m/s
    int wpActual = -1;            // índice (desde 0) del waypoint al que va; -1 = ninguno
    int wpTotal = 0;
    QString modo = "—";           // MANUAL, HOLD, AUTO, RTL...
};

class TelemetriaVehiculo : public QObject
{
    Q_OBJECT

public:
    explicit TelemetriaVehiculo(QObject *parent = nullptr) : QObject(parent) {}

    bool hayDatos() const { return m_ultimo.isValid(); }
    const EstadoVehiculo &estado() const { return m_estado; }
    // Segundos desde el último dato (-1 = nunca llegó nada)
    double edadSegundos() const { return m_ultimo.isValid() ? m_ultimo.elapsed() / 1000.0 : -1.0; }
    // Más viejo que esto, la posición se muestra en gris ("última posición hace N s")
    static constexpr double kViejoSegundos = 2.0;
    bool viejo() const { return !hayDatos() || edadSegundos() > kViejoSegundos; }

public slots:
    void actualizar(const EstadoVehiculo &e)
    {
        m_estado = e;
        m_ultimo.start();
        emit actualizada();
    }

signals:
    void actualizada();

private:
    EstadoVehiculo m_estado;
    QElapsedTimer m_ultimo;
};

#endif // TELEMETRIAVEHICULO_H
