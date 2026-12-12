#include "simuladorsintonizacion.h"

#include <algorithm>
#include <cmath>

namespace {
constexpr double kPi = 3.14159265358979323846;
constexpr double kGrad = 3.14159265358979323846 / 180.0;
double signo(double x) { return x > 0 ? 1.0 : (x < 0 ? -1.0 : 0.0); }
}

// ------------------------------------------------------------------ Generador de la consigna

double GeneradorConsigna::valor(double t) const
{
    double r = offset;
    if (tipo == TipoSenal::Manual) {
        r = manual;
    } else if (t >= kRetardo) {
        const double tau = t - kRetardo;
        const double T = (std::max)(periodo, 0.01);
        switch (tipo) {
        case TipoSenal::Escalon:  r = offset + amplitud; break;
        case TipoSenal::Rampa:    r = offset + amplitud * (std::min)(1.0, tau / T); break;
        case TipoSenal::Seno:     r = offset + amplitud * std::sin(2.0 * kPi * tau / T); break;
        case TipoSenal::Cuadrada: r = offset + amplitud * (std::fmod(tau, T) < T / 2 ? 1.0 : -1.0); break;
        case TipoSenal::Manual:   break;
        }
    }
    const double lim = std::abs(limite);
    return std::clamp(r, -lim, lim);
}

// ------------------------------------------------------------------ PID discreto

double Pid::paso(double referencia, double medida, double dt)
{
    const double e = referencia - medida;
    m_integral = std::clamp(m_integral + m_g.ki * e * dt, -m_g.limiteI, m_g.limiteI);

    // Derivada de la medida con filtro de primer orden (N = 20 rad/s)
    double d = 0;
    if (!m_primero) {
        const double cruda = -(medida - m_yPrev) / dt;
        const double alfa = (20.0 * dt) / (1.0 + 20.0 * dt);
        m_dFilt += alfa * (cruda - m_dFilt);
        d = m_dFilt;
    }
    m_primero = false;
    m_yPrev = medida;

    const double u = m_g.kp * e + m_integral + m_g.kd * d;
    return std::clamp(u, -m_g.salidaMax, m_g.salidaMax);
}

// ------------------------------------------------------------------ Simulador

void SimuladorSintonizacion::iniciar(LazoSintonia lazo, const GananciasPid &gan, const GananciasPid &gan2,
                                     const ParametrosPlanta &p)
{
    m_lazo = lazo;
    m_p = p;
    m_g1 = gan;
    m_t = 0;
    m_x1 = m_x2 = m_x3 = m_x4 = m_x5 = 0;
    m_rng.seed(12345);   // misma prueba → mismo ruido: así dos pruebas se comparan bien
    for (Pid *pid : {&m_pid1, &m_pid2, &m_pidRate})
        pid->reiniciar();

    const bool anguloUav = lazo == LazoSintonia::UavAnguloRoll || lazo == LazoSintonia::UavAnguloPitch
                           || lazo == LazoSintonia::UavAnguloYaw;
    if (anguloUav) {
        // Lazo externo P (gan.kp) → consigna de rate (rad/s) → lazo interno de rate (gan2)
        GananciasPid ext = gan;
        ext.ki = ext.kd = 0;
        ext.limiteI = 0;
        ext.salidaMax = 200.0 * kGrad;   // rate máximo pedido por el lazo de ángulo
        m_pid1.setGanancias(ext);
        m_pidRate.setGanancias(gan2);
    } else {
        m_pid1.setGanancias(gan);
        m_pid2.setGanancias(gan2);
    }
}

// Motor de una rueda: zona muerta del 4 % (rozamiento), primer orden τ = 0.15 s.
// Con el 100 % la rueda llegaría a 1.25 × velocidad máxima.
double SimuladorSintonizacion::planta1(double u, double &v, double ganancia)
{
    const double zonaMuerta = 4.0;
    const double ueff = std::abs(u) <= zonaMuerta ? 0.0 : signo(u) * (std::abs(u) - zonaMuerta) * 100.0 / (100.0 - zonaMuerta);
    const double vss = ganancia * 1.25 * m_p.velMax / 100.0 * ueff;
    v += (vss - v) * kDt / 0.15;
    return v;
}

MuestraSintonia SimuladorSintonizacion::paso(double referencia)
{
    MuestraSintonia m;
    m.t = m_t;
    m.referencia = referencia;
    auto ruido = [this](double sigma) { return m_p.ruido ? sigma * m_ruido(m_rng) : 0.0; };

    switch (m_lazo) {
    case LazoSintonia::UgvRuedaIzq:
    case LazoSintonia::UgvRuedaDer:
    case LazoSintonia::UgvVelocidad: {
        // x1 = rueda izquierda, x2 = rueda derecha (el motor derecho rinde un 5 % menos)
        const double medIzq = m_x1 + ruido(0.01);
        const double medDer = m_x2 + ruido(0.01);
        double uIzq = 0, uDer = 0;
        if (m_lazo != LazoSintonia::UgvRuedaDer) uIzq = m_pid1.paso(referencia, medIzq, kDt);
        if (m_lazo != LazoSintonia::UgvRuedaIzq) uDer = m_pid2.paso(referencia, medDer, kDt);
        planta1(uIzq, m_x1, 1.0);
        planta1(uDer, m_x2, 0.95);
        if (m_lazo == LazoSintonia::UgvRuedaDer) {
            m.medida = m.medida2 = medDer;
            m.salida = uDer;
        } else {
            m.medida = medIzq;
            m.medida2 = m_lazo == LazoSintonia::UgvVelocidad ? medDer : medIzq;
            m.salida = uIzq;
        }
        break;
    }
    case LazoSintonia::UgvDireccion: {
        // x3 = ángulo real de las ruedas (°), x4 = rumbo (°) o velocidad de guiñada (°/s)
        double medida = 0;
        switch (m_p.variableDir) {
        case VariableDireccion::AnguloRuedas: medida = m_x3 + ruido(0.2); break;
        case VariableDireccion::Rumbo:        medida = m_x4 + ruido(0.1); break;
        case VariableDireccion::VelGuinada:   medida = m_x4 + ruido(0.5); break;
        }
        GananciasPid g = m_g1;
        g.salidaMax = (std::min)(g.salidaMax, m_p.anguloMax);   // nunca más que el tope mecánico
        m_pid1.setGanancias(g);
        const double delta = m_pid1.paso(referencia, medida, kDt);   // consigna al servo (°)
        // Servo: primer orden de 40 ms limitado por su velocidad de giro
        const double velocidad = std::clamp((delta - m_x3) / 0.04, -m_p.velServo, m_p.velServo);
        m_x3 = std::clamp(m_x3 + velocidad * kDt, -m_p.anguloMax, m_p.anguloMax);
        // Bicicleta: r = v / L · tan(δ)
        const double r = m_p.velAvance / (std::max)(m_p.batalla, 0.01) * std::tan(m_x3 * kGrad) / kGrad;   // °/s
        if (m_p.variableDir == VariableDireccion::VelGuinada)
            m_x4 += (r - m_x4) * kDt / 0.08;   // los neumáticos tardan un poco
        else
            m_x4 += r * kDt;
        m.medida = m.medida2 = medida;
        m.salida = delta;
        break;
    }
    case LazoSintonia::UavRateRoll:
    case LazoSintonia::UavRatePitch:
    case LazoSintonia::UavRateYaw:
    case LazoSintonia::UavAnguloRoll:
    case LazoSintonia::UavAnguloPitch:
    case LazoSintonia::UavAnguloYaw: {
        // Unidades de las ganancias como en ArduPilot: error en rad/s (rate) o rad (ángulo),
        // salida del lazo de rate normalizada (−1..1). En pantalla se muestran grados.
        const bool yaw = m_lazo == LazoSintonia::UavRateYaw || m_lazo == LazoSintonia::UavAnguloYaw;
        const bool angulo = m_lazo == LazoSintonia::UavAnguloRoll || m_lazo == LazoSintonia::UavAnguloPitch
                            || m_lazo == LazoSintonia::UavAnguloYaw;
        const double kOmega = yaw ? 15.0 : 40.0;   // rad/s en régimen con u = 1
        const double tau = yaw ? 0.40 : 0.25;
        // x1 = ω (rad/s), x2 = ángulo (rad), x3 = empuje diferencial de los motores (lag 30 ms)
        const double w = m_x1 + ruido(0.3 * kGrad);
        const double ang = m_x2 + ruido(0.05 * kGrad);
        double u = 0;
        if (angulo) {
            const double rateSp = m_pid1.paso(referencia * kGrad, ang, kDt);
            u = m_pidRate.paso(rateSp, w, kDt);
            m.medida = m.medida2 = ang / kGrad;
        } else {
            u = m_pid1.paso(referencia * kGrad, w, kDt);
            m.medida = m.medida2 = w / kGrad;
        }
        m_x3 += (u - m_x3) * kDt / 0.03;
        m_x1 += (kOmega * m_x3 - m_x1) * kDt / tau;
        m_x2 += m_x1 * kDt;
        m.salida = u;
        break;
    }
    }
    m_t += kDt;
    return m;
}

// ------------------------------------------------------------------ Métricas

MetricasEscalon MetricasEscalon::calcular(const QVector<MuestraSintonia> &m, double t0, double r0, double r1)
{
    MetricasEscalon res;
    const double escalon = r1 - r0;
    if (std::abs(escalon) < 1e-9 || m.size() < 20)
        return res;

    // Valor final: media del último 10 % de la prueba
    const int nFinal = (std::max)(1, int(m.size() / 10));
    double suma = 0;
    for (int i = int(m.size()) - nFinal; i < m.size(); ++i)
        suma += m[i].medida;
    const double yFinal = suma / nFinal;
    const double zFinal = (yFinal - r0) / escalon;   // 1 = llegó justo a la consigna

    // Las métricas se calculan sobre la medida suavizada (media móvil de 9 muestras = 90 ms):
    // si no, el ruido del encoder o de la IMU nunca dejaría "establecerse" la respuesta.
    const int n = int(m.size());
    QVector<double> suave(n);
    for (int i = 0; i < n; ++i) {
        double s = 0;
        int k = 0;
        for (int j = (std::max)(0, i - 4); j <= (std::min)(n - 1, i + 4); ++j, ++k)
            s += m[j].medida;
        suave[i] = s / k;
    }

    double zMax = -1e300;
    double t10 = -1, t90 = -1, tFuera = t0;
    for (int i = 0; i < n; ++i) {
        const MuestraSintonia &s = m[i];
        res.salidaPico = (std::max)(res.salidaPico, std::abs(s.salida));
        if (s.t < t0)
            continue;
        const double z = (suave[i] - r0) / escalon;
        zMax = (std::max)(zMax, z);
        if (t10 < 0 && z >= 0.1) t10 = s.t;
        if (t90 < 0 && z >= 0.9) t90 = s.t;
        if (std::abs(z - zFinal) > 0.02)
            tFuera = s.t;
    }
    res.validas = true;
    res.sobrepasoPct = (std::max)(0.0, (zMax - zFinal) * 100.0);
    res.tSubida = (t10 >= 0 && t90 >= 0) ? t90 - t10 : -1;
    // Si estuvo fuera de la banda hasta el último 10 %, no se considera establecido
    // Si no llega a la consigna (error permanente > 5 % del escalón) tampoco se considera establecido
    const bool llega = std::abs(1.0 - zFinal) <= 0.05;
    res.tEstablecimiento = (!llega || tFuera >= m[n - nFinal].t) ? -1 : tFuera - t0;
    res.errorPermanente = r1 - yFinal;
    return res;
}
