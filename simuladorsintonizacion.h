#ifndef SIMULADORSINTONIZACION_H
#define SIMULADORSINTONIZACION_H

#include <QVector>
#include <random>

// ---------------------------------------------------------------------------------------------
// Núcleo de la pestaña Sintonización (sin interfaz: se puede probar solo).
//
//   · GeneradorConsigna : la señal de prueba r(t) (escalón, rampa, seno, cuadrada, manual).
//                         La calcula GRIFO; a la Zynq solo le llega el valor en GRIFO_TUNING_SETPOINT,
//                         a la tasa de la telemetría (5 Hz o 1 Hz), y lo retiene hasta el siguiente.
//   · Pid               : PID discreto paralelo, como el que corre en la Zynq a 100 Hz.
//   · SimuladorSintonizacion : PID + modelo simple de la planta, para ensayar ganancias en GRIFO
//                         antes de tocar el vehículo (modo "Simulación").
//   · MetricasEscalon   : sobrepaso, tiempo de subida, establecimiento y error permanente.
// ---------------------------------------------------------------------------------------------

// Lazos que se pueden probar. Los valores coinciden con GRIFO_TUNING_LOOP del ICD.
enum class LazoSintonia {
    UgvRuedaIzq = 0,      // velocidad de la rueda izquierda (m/s)       → PID motor izquierdo
    UgvRuedaDer = 1,      // velocidad de la rueda derecha (m/s)         → PID motor derecho
    UgvVelocidad = 2,     // las dos ruedas con la misma consigna (m/s)  → los dos PID de motor
    UgvDireccion = 3,     // control de dirección (steering): la variable la elige DIRVARIABLE
    UavRateRoll = 10, UavRatePitch = 11, UavRateYaw = 12,       // °/s
    UavAnguloRoll = 13, UavAnguloPitch = 14, UavAnguloYaw = 15, // °
};

// Variable que controla el lazo de dirección del UGV (casilla cmbDirVariable → DIRVARIABLE)
enum class VariableDireccion { Rumbo = 0, VelGuinada = 1, AnguloRuedas = 2 };

// Señales de prueba (las genera GRIFO)
enum class TipoSenal { Escalon = 0, Rampa = 1, Seno = 2, Cuadrada = 3, Manual = 4 };

struct GeneradorConsigna
{
    static constexpr double kRetardo = 0.5;   // s: la consigna sale de "offset" a los 0.5 s

    TipoSenal tipo = TipoSenal::Escalon;
    double offset = 0.0;      // valor inicial (y centro del seno / cuadrada)
    double amplitud = 1.0;    // tamaño del escalón / amplitud
    double periodo = 2.0;     // s: periodo del seno y la cuadrada; duración de la subida en la rampa
    double duracion = 5.0;    // s: duración total de la prueba
    double limite = 1e9;      // |r| nunca supera este valor (límites de la pestaña Plataforma)
    double manual = 0.0;      // valor del deslizador en modo manual

    double valor(double t) const;
};

struct GananciasPid
{
    double kp = 0, ki = 0, kd = 0;
    double limiteI = 1;       // |término integral| ≤ limiteI   (anti-windup), en unidades de la salida
    double salidaMax = 1;     // |u| ≤ salidaMax
};

// PID paralelo:  u = Kp·e + Ki·∫e dt + Kd·d(−y)/dt
// La derivada va sobre la MEDIDA (no sobre el error) para que un escalón de consigna no dé un
// golpe en la salida, y con un filtro de primer orden (N = 20 rad/s).
class Pid
{
public:
    void setGanancias(const GananciasPid &g) { m_g = g; }
    void reiniciar() { m_integral = 0; m_yPrev = 0; m_dFilt = 0; m_primero = true; }
    double paso(double referencia, double medida, double dt);
    double integral() const { return m_integral; }

private:
    GananciasPid m_g;
    double m_integral = 0, m_yPrev = 0, m_dFilt = 0;
    bool m_primero = true;
};

struct ParametrosPlanta
{
    // UGV
    double velMax = 2.0;          // m/s (Plataforma → Velocidad máxima)
    double batalla = 0.34;        // m
    double anguloMax = 30.0;      // ° de las ruedas
    double velServo = 180.0;      // °/s
    double velAvance = 1.0;       // m/s: avance constante durante las pruebas de rumbo / guiñada
    VariableDireccion variableDir = VariableDireccion::Rumbo;
    bool ruido = true;            // ruido de medida (encoder, IMU)
};

struct MuestraSintonia
{
    double t = 0;          // s desde el inicio de la prueba
    double referencia = 0;
    double medida = 0;     // variable controlada (en "Ambas ruedas": la rueda izquierda)
    double medida2 = 0;    // rueda derecha (solo en "Ambas ruedas"); si no, igual que medida
    double salida = 0;     // salida del PID (si hay dos, la del izquierdo)
};

class SimuladorSintonizacion
{
public:
    static constexpr double kDt = 0.01;   // 100 Hz, como el tick de la PL

    // gan2: ganancias del segundo PID (motor derecho) en los lazos de rueda
    void iniciar(LazoSintonia lazo, const GananciasPid &gan, const GananciasPid &gan2, const ParametrosPlanta &p);
    MuestraSintonia paso(double referencia);   // avanza kDt
    double tiempo() const { return m_t; }

private:
    double planta1(double u, double &v, double ganancia);   // motor de una rueda

    LazoSintonia m_lazo = LazoSintonia::UgvRuedaIzq;
    ParametrosPlanta m_p;
    Pid m_pid1, m_pid2, m_pidRate;   // m_pidRate: lazo interno de rate en las pruebas de ángulo del UAV
    GananciasPid m_g1;
    double m_t = 0;
    double m_x1 = 0, m_x2 = 0, m_x3 = 0, m_x4 = 0, m_x5 = 0;   // estados de la planta
    std::mt19937 m_rng{12345};
    std::normal_distribution<double> m_ruido{0.0, 1.0};
};

struct MetricasEscalon
{
    bool validas = false;
    double sobrepasoPct = 0;      // (pico − final) / escalón · 100
    double tSubida = -1;          // s, del 10 % al 90 % (−1 = no llegó)
    double tEstablecimiento = -1; // s, desde el escalón hasta quedar dentro de ±2 % (−1 = no se estableció)
    double errorPermanente = 0;   // consigna − media del último 10 % de la prueba (unidades de la variable)
    double salidaPico = 0;        // |u| máxima (¿satura?)

    // muestras de una prueba de escalón (consigna de r0 a r1 en t0)
    static MetricasEscalon calcular(const QVector<MuestraSintonia> &m, double t0, double r0, double r1);
};

#endif // SIMULADORSINTONIZACION_H
