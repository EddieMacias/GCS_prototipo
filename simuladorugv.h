#ifndef SIMULADORUGV_H
#define SIMULADORUGV_H

#include "puntomision.h"

#include <QList>
#include <QObject>
#include <QTimer>

class TelemetriaVehiculo;

// Parámetros del UGV (salen de la pestaña Plataforma UGV)
struct ParametrosUgv {
    double largo = 0.450, ancho = 0.285; // m (para dibujarlo a escala)
    double batalla = 0.340, via = 0.233; // m
    double anguloMax = 30.0;             // ° de dirección
    double velServo = 180.0;             // °/s que gira el servo
    double acelMax = 1.0, frenadoMax = 2.0;   // m/s²
    double velCrucero = 1.0;             // m/s
    double radioWp = 2.0;                // m: llegada a un waypoint
    double lookahead = 2.0;              // m: distancia de anticipación del pure pursuit
};

// Simulador del UGV para probar GRIFO sin hardware: recorre la misión cargada.
//   · Modelo cinemático de bicicleta (Ackermann, tracción trasera): el punto de referencia
//     es el eje trasero; ψ' = v·tan(δ)/L.
//   · Guiado "pure pursuit": persigue un punto a 'lookahead' metros sobre el tramo activo.
//   · El servo gira a velocidad limitada y el vehículo acelera y frena con los límites dados.
// Publica su estado en TelemetriaVehiculo a 10 Hz, como lo haría la telemetría real.
class SimuladorUgv : public QObject
{
    Q_OBJECT

public:
    SimuladorUgv(TelemetriaVehiculo *telemetria, QObject *parent = nullptr);

    bool activo() const { return m_timer.isActive(); }
    bool enMision() const { return m_enMision; }
    void setMision(bool hayHome, const PuntoMision &home, const QList<PuntoMision> &puntos);

public slots:
    void setActivo(bool activo);
    void iniciar(const ParametrosUgv &parametros);   // modo AUTO desde donde esté
    void detener();                                   // modo HOLD
    void setVelocidad(double metrosPorSegundo);       // velocidad de crucero, también en marcha

private:
    void paso();
    void colocarAlInicio();
    void publicar();
    // Coordenadas locales NED (metros) respecto al punto de referencia
    void aLocal(double lat, double lon, double &n, double &e) const;
    void aGeo(double n, double e, double &lat, double &lon) const;

    TelemetriaVehiculo *m_telemetria;
    QTimer m_timer;
    ParametrosUgv m_p;
    bool m_hayHome = false;
    PuntoMision m_home;
    QList<PuntoMision> m_puntos;
    double m_lat0 = 4.7305556, m_lon0 = -74.2638889;   // referencia (Home o el primer punto)

    // Estado del vehículo simulado
    double m_n = 0, m_e = 0, m_psi = 0;   // posición del eje trasero (m) y rumbo (rad, desde el norte)
    double m_v = 0, m_delta = 0;          // velocidad (m/s) y dirección (rad)
    bool m_enMision = false;
    bool m_seHaMovido = false;            // ya recorrió algo: no volver a colocarlo en Home
    int m_objetivo = -1;                  // waypoint al que va (índice desde 0)
    double m_tramoN0 = 0, m_tramoE0 = 0;  // inicio del tramo activo
    QString m_modo = "HOLD";
};

#endif // SIMULADORUGV_H
