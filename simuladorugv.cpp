#include "simuladorugv.h"

#include "telemetriavehiculo.h"

#include <QtMath>
#include <algorithm>
#include <cmath>

namespace {
constexpr double kDt = 0.1;              // s: paso del simulador (10 Hz)
constexpr double kMetrosPorGrado = 111320.0;
constexpr double kAnticipacionMin = 0.5; // m: el pure pursuit nunca mira más cerca que esto

double normalizarAngulo(double a)        // a [-π, π]
{
    while (a > M_PI) a -= 2 * M_PI;
    while (a < -M_PI) a += 2 * M_PI;
    return a;
}
}

SimuladorUgv::SimuladorUgv(TelemetriaVehiculo *telemetria, QObject *parent)
    : QObject(parent), m_telemetria(telemetria)
{
    m_timer.setInterval(int(kDt * 1000));
    connect(&m_timer, &QTimer::timeout, this, &SimuladorUgv::paso);
}

void SimuladorUgv::aLocal(double lat, double lon, double &n, double &e) const
{
    n = (lat - m_lat0) * kMetrosPorGrado;
    e = (lon - m_lon0) * kMetrosPorGrado * std::cos(qDegreesToRadians(m_lat0));
}

void SimuladorUgv::aGeo(double n, double e, double &lat, double &lon) const
{
    lat = m_lat0 + n / kMetrosPorGrado;
    lon = m_lon0 + e / (kMetrosPorGrado * std::cos(qDegreesToRadians(m_lat0)));
}

void SimuladorUgv::setMision(bool hayHome, const PuntoMision &home, const QList<PuntoMision> &puntos)
{
    m_hayHome = hayHome;
    m_home = home;
    m_puntos = puntos;
    // Solo se coloca en Home si todavía no se ha movido. Si ya recorrió algo, se queda donde
    // está (si no, saltaría a Home cada vez que se recalcula la misión, p. ej. al llegar el DEM)
    if (!m_enMision && !m_seHaMovido)
        colocarAlInicio();
}

void SimuladorUgv::colocarAlInicio()
{
    // Referencia y posición inicial: Home; si no hay, el primer waypoint
    if (m_hayHome) {
        m_lat0 = m_home.lat;
        m_lon0 = m_home.lon;
    } else if (!m_puntos.isEmpty()) {
        m_lat0 = m_puntos.first().lat;
        m_lon0 = m_puntos.first().lon;
    }
    m_n = m_e = 0;
    m_v = m_delta = 0;
    m_psi = 0;
    // Mirando hacia el primer waypoint (si no está justo encima)
    if (!m_puntos.isEmpty()) {
        double n, e;
        aLocal(m_puntos.first().lat, m_puntos.first().lon, n, e);
        if (std::hypot(n, e) > 0.1)
            m_psi = std::atan2(e, n);
    }
    m_objetivo = -1;
    m_modo = "HOLD";
    if (activo())
        publicar();
}

void SimuladorUgv::setActivo(bool activo)
{
    if (activo == this->activo())
        return;
    if (activo) {
        m_seHaMovido = false;
        colocarAlInicio();
        m_timer.start();
        publicar();
    } else {
        m_timer.stop();     // la telemetría deja de llegar: en el mapa se verá "hace N s"
        m_enMision = false;
    }
}

void SimuladorUgv::iniciar(const ParametrosUgv &parametros)
{
    if (!activo() || m_puntos.isEmpty())
        return;
    m_p = parametros;
    m_enMision = true;
    m_seHaMovido = true;
    m_objetivo = 0;
    // El primer tramo empieza en Home (si hay) o donde esté el vehículo
    if (m_hayHome)
        aLocal(m_home.lat, m_home.lon, m_tramoN0, m_tramoE0);
    else {
        m_tramoN0 = m_n;
        m_tramoE0 = m_e;
    }
    m_modo = "AUTO";
}

void SimuladorUgv::setVelocidad(double metrosPorSegundo)
{
    m_p.velCrucero = std::clamp(metrosPorSegundo, 0.1, 20.0);   // acelera o frena con los límites de la plataforma
}

void SimuladorUgv::detener()
{
    m_enMision = false;
    m_modo = "HOLD";
}

void SimuladorUgv::paso()
{
    const double L = std::max(m_p.batalla, 0.05);
    const double deltaMax = qDegreesToRadians(m_p.anguloMax);
    double vObjetivo = 0.0, deltaCmd = 0.0;

    if (m_enMision && m_objetivo >= 0 && m_objetivo < m_puntos.size()) {
        double bn, be;
        aLocal(m_puntos[m_objetivo].lat, m_puntos[m_objetivo].lon, bn, be);

        // ¿Llegó al waypoint? → pasar al siguiente tramo
        if (std::hypot(bn - m_n, be - m_e) < m_p.radioWp) {
            m_tramoN0 = bn;
            m_tramoE0 = be;
            ++m_objetivo;
            if (m_objetivo >= m_puntos.size()) {
                m_enMision = false;
                m_modo = "HOLD · misión completada";
            } else {
                aLocal(m_puntos[m_objetivo].lat, m_puntos[m_objetivo].lon, bn, be);
            }
        }

        if (m_enMision) {
            // Pure pursuit: proyectar el vehículo sobre el tramo A→B y avanzar 'lookahead' metros
            const double an = m_tramoN0, ae = m_tramoE0;
            const double dn = bn - an, de = be - ae;
            const double largoTramo = std::hypot(dn, de);
            double tn = bn, te = be;   // punto objetivo
            if (largoTramo > 1e-3) {
                const double t = std::clamp(((m_n - an) * dn + (m_e - ae) * de) / (largoTramo * largoTramo), 0.0, 1.0);
                const double s = t * largoTramo + m_p.lookahead;
                if (s < largoTramo) {
                    tn = an + dn * s / largoTramo;
                    te = ae + de * s / largoTramo;
                }
            }
            const double distancia = std::max(std::hypot(tn - m_n, te - m_e), kAnticipacionMin);
            const double alfa = normalizarAngulo(std::atan2(te - m_e, tn - m_n) - m_psi);
            deltaCmd = std::atan(2.0 * L * std::sin(alfa) / distancia);

            // Velocidad: crucero, frenando a tiempo antes del ÚLTIMO waypoint
            vObjetivo = m_p.velCrucero;
            if (m_objetivo == m_puntos.size() - 1) {
                const double hastaFin = std::max(std::hypot(bn - m_n, be - m_e) - m_p.radioWp * 0.5, 0.0);
                vObjetivo = std::min(vObjetivo, std::sqrt(2.0 * m_p.frenadoMax * hastaFin));
            }
            // En curvas cerradas (girando mucho hacia atrás) ir más despacio
            if (std::abs(alfa) > M_PI / 2)
                vObjetivo = std::min(vObjetivo, 0.3 * m_p.velCrucero);
        }
    }

    // Servo con velocidad limitada y tope mecánico
    deltaCmd = std::clamp(deltaCmd, -deltaMax, deltaMax);
    const double pasoServo = qDegreesToRadians(m_p.velServo) * kDt;
    m_delta += std::clamp(deltaCmd - m_delta, -pasoServo, pasoServo);

    // Aceleración y frenado limitados
    const double dv = vObjetivo - m_v;
    m_v += dv > 0 ? std::min(dv, m_p.acelMax * kDt) : std::max(dv, -m_p.frenadoMax * kDt);

    // Cinemática de bicicleta (NED: n al norte, e al este, ψ desde el norte en sentido horario)
    m_n += m_v * std::cos(m_psi) * kDt;
    m_e += m_v * std::sin(m_psi) * kDt;
    m_psi = normalizarAngulo(m_psi + m_v / L * std::tan(m_delta) * kDt);

    publicar();
}

void SimuladorUgv::publicar()
{
    if (!m_telemetria)
        return;
    EstadoVehiculo e;
    aGeo(m_n, m_e, e.lat, e.lon);
    e.rumboDeg = std::fmod(qRadiansToDegrees(m_psi) + 360.0, 360.0);
    e.velocidad = m_v;
    e.direccionDeg = qRadiansToDegrees(m_delta);
    // Ruedas traseras (diferencial): la exterior a la curva va más rápido
    const double curvatura = std::tan(m_delta) / std::max(m_p.batalla, 0.05);
    e.ruedaIzq = m_v * (1.0 + m_p.via * curvatura / 2.0);
    e.ruedaDer = m_v * (1.0 - m_p.via * curvatura / 2.0);
    e.wpActual = m_enMision ? m_objetivo : -1;
    e.wpTotal = int(m_puntos.size());
    e.modo = m_modo;
    m_telemetria->actualizar(e);
}
