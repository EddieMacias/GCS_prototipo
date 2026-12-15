#include "saludsistema.h"

#include <QSettings>
#include <QTimer>
#include <algorithm>

namespace {
// Rango válido de un timeout (el mismo que la casilla de la tabla de sensores). Un ajuste
// corrupto no puede dejar un sensor "OK" 10 minutos después de morir, ni en rojo para siempre.
constexpr int kTimeoutMinMs = 500, kTimeoutMaxMs = 30000;
}

QVector<SaludSistema::InfoSensor> SaludSistema::perfilSensores(Vehiculo v)
{
    // La Zynq envía GRIFO_SENSOR_HEALTH a 5 Hz (1 Hz en el perfil MÍNIMO). Un timeout debe
    // ser como mínimo 2 periodos (0,4 s a 5 Hz; 2 s a 1 Hz) para que el semáforo no parpadee.
    // Radio Futaba: SIN S.BUS. La PL mide el ancho de pulso de cada canal; una "trama" válida
    // = un periodo de 20 ms en el que todos los canales tienen un pulso dentro de 900–2100 µs.
    //
    // El orden ES la palabra SENSOR STATUS (16 bits) del vehículo (bit n = sensor n) y el índice de los
    // contadores de GRIFO_SENSOR_HEALTH (ICD 4.5): no cambiarlo sin cambiar grifo.xml.
    if (v == Quadcopter)
        return {
            {"enlace", "Enlace XBee (MAVLink)", "XBee-PRO 900HP · 115200", 3000, 2},
            {"gps",    "GPS1 u-blox M9N",       "UART Zynq · NMEA",         1500, 10},
            {"imu",    "IMU Yahboom CMP10A",    "UART Zynq · 115200",       1000, 100},
            {"rc",     "Radio Futaba",          "PWM por canal · PL",       1000, 50},
            {"gps2",   "DGPS u-blox ZED-F9P (RTK)", "UART Zynq · NMEA",     1500, 10, true},
            {"baro",   "Barómetro",             "I²C Zynq",                 1000, 50},
            {"bat",    "Batería (voltaje y corriente)", "Medida de batería",    1000, 10},
        };
    return {
        {"enlace", "Enlace XBee (MAVLink)", "XBee-PRO 900HP · 115200", 3000, 2},       // bit 0
        {"gps",    "GPS1 u-blox M9N",       "UART Zynq · NMEA",         1500, 10},       // bit 1
        {"imu",    "IMU Yahboom CMP10A",    "UART Zynq · 115200",       1000, 100},      // bit 2
        {"rc",     "Radio Futaba",          "PWM por canal · PL",       1000, 50},       // bit 3
        {"gps2",   "DGPS u-blox ZED-F9P (RTK)", "UART Zynq · NMEA",     1500, 10, true}, // bit 4
        {"rpi",    "Raspberry Pi 4",        "UART Zynq ↔ RPi4",         2000, 1},        // bit 5
        {"encr",   "Encoder rueda R",       "Cuadratura · PL",          500, 100},       // bit 6
        {"encl",   "Encoder rueda L",       "Cuadratura · PL",          500, 100},       // bit 7
        {"bat",    "Batería · Pico + INA226", "UART Zynq · $BAT 10 Hz",   1000, 10},       // bit 8
    };
}

SaludSistema::SaludSistema(QObject *parent)
    : QObject(parent)
{
    m_ventana.start();
    setVehiculo(Ugv);

    auto *reloj = new QTimer(this);
    connect(reloj, &QTimer::timeout, this, &SaludSistema::evaluar);
    reloj->start(200);
}

QString SaludSistema::claveAjuste(int sensor) const
{
    return QString("salud/%1/timeout_%2").arg(nombreVehiculo(m_vehiculo), m_info[sensor].clave);
}

void SaludSistema::setVehiculo(int v)
{
    const Vehiculo nuevo = v == Quadcopter ? Quadcopter : Ugv;
    if (nuevo == m_vehiculo && !m_info.isEmpty())
        return;
    m_vehiculo = nuevo;
    m_info = perfilSensores(nuevo);

    // Los timeouts que el usuario haya cambiado se recuerdan (por vehículo)
    QSettings ajustes;
    for (int s = 0; s < m_info.size(); ++s)
    {
        bool ok = false;
        const int ms = ajustes.value(claveAjuste(s), m_info[s].timeoutMs).toInt(&ok);
        if (ok)
            m_info[s].timeoutMs = std::clamp(ms, kTimeoutMinMs, kTimeoutMaxMs);
    }

    // Lista nueva: todo vuelve a rojo hasta que lleguen datos. Los opcionales empiezan
    // como "no instalados" hasta que el vehículo diga que los tiene.
    m_estado = QVector<Estado>(m_info.size());
    for (int s = 0; s < m_info.size(); ++s)
        m_estado[s].presente = !m_info[s].opcional;
    m_sistemaSano = false;
    emit sensoresCambiados();
    emit sistemaCambiado(false);
}

quint32 SaludSistema::variable() const
{
    quint32 v = 0;
    for (int s = 0; s < m_estado.size(); ++s)
        if (m_estado[s].sano)
            v |= (1u << s);
    return v;
}

QStringList SaludSistema::sensoresEnFalla() const
{
    QStringList lista;
    for (int s = 0; s < m_estado.size(); ++s)
        if (m_estado[s].presente && !m_estado[s].sano)
            lista << m_info[s].clave.toUpper();
    return lista;
}

double SaludSistema::edadSegundos(int sensor) const
{
    const QElapsedTimer &t = m_estado[sensor].ultimo;
    return t.isValid() ? t.elapsed() / 1000.0 : -1.0;
}

QString SaludSistema::textoEstado(int sensor) const
{
    if (!m_estado[sensor].presente)
        return "No instalado";
    if (m_estado[sensor].sano)
        return "OK";
    if (sensor != Enlace && !m_estado[Enlace].sano)
        return "Sin enlace";              // no sabemos nada del sensor porque no llega nada
    if (!m_estado[sensor].ultimo.isValid())
        return "Sin datos";
    return "Timeout";
}

void SaludSistema::setTimeoutMs(int sensor, int ms)
{
    if (sensor < 0 || sensor >= m_info.size())
        return;
    ms = std::clamp(ms, kTimeoutMinMs, kTimeoutMaxMs);
    m_info[sensor].timeoutMs = ms;
    QSettings().setValue(claveAjuste(sensor), ms);
    evaluar();
}

void SaludSistema::enlaceRecibido()
{
    datoRecibido(Enlace);
}

void SaludSistema::datoRecibido(int sensor, int cuantos)
{
    if (sensor < 0 || sensor >= m_estado.size() || cuantos <= 0)
        return;
    Estado &e = m_estado[sensor];
    e.ultimo.start();          // "ahora" = último dato
    e.datosVentana += cuantos;
}

void SaludSistema::contadoresRecibidos(const QVector<quint16> &contadores, int presentes)
{
    enlaceRecibido();          // si llegó el mensaje, el enlace funciona

    // Índice = bit del byte SENSOR STATUS. El 0 (XBee) lo evalúa GRIFO por su cuenta: cualquier
    // mensaje del vehículo demuestra que la bajada funciona (su contador cuenta la subida).
    if (presentes >= 0)        // el vehículo dice qué sensores tiene instalados
        for (int s = 1; s < m_estado.size(); ++s)
            m_estado[s].presente = (presentes >> s) & 1;

    for (int i = 1; i < contadores.size() && i < m_estado.size(); ++i) {
        Estado &e = m_estado[i];
        if (e.tieneContador) {
            // Resta en 16 bits: funciona aunque el contador dé la vuelta (65535 → 0)
            const quint16 nuevos = quint16(contadores[i] - e.contador);
            datoRecibido(i, nuevos);
        }
        // El primer mensaje solo sirve de referencia: un contador quieto no es un dato nuevo
        e.tieneContador = true;
        e.contador = contadores[i];
    }
}

void SaludSistema::evaluar()
{
    // 1) ¿Cada sensor dio datos dentro de su timeout?
    for (int s = 0; s < m_estado.size(); ++s) {
        Estado &e = m_estado[s];
        const bool ahora = e.presente && e.ultimo.isValid() && e.ultimo.elapsed() <= m_info[s].timeoutMs;
        if (!e.presente) {         // no instalado: queda en gris, sin avisos ni alarmas
            e.sano = false;
            continue;
        }
        if (ahora != e.sano) {
            e.sano = ahora;
            // Si se pierde el enlace, la Zynq pudo reiniciarse: el próximo mensaje vuelve a
            // ser solo referencia (así un contador reiniciado a 0 no parece un dato nuevo)
            if (s == Enlace && !ahora)
                for (Estado &otro : m_estado)
                    otro.tieneContador = false;
            emit estadoCambiado(s, ahora);
        }
    }

    // 2) Semáforo general = todos en verde
    bool todos = !m_estado.isEmpty();
    for (const Estado &e : m_estado)
        todos = todos && (e.sano || !e.presente);   // los no instalados no cuentan
    if (todos != m_sistemaSano) {
        m_sistemaSano = todos;
        emit sistemaCambiado(todos);
    }

    // 3) Frecuencia de datos (Hz) medida en ventanas de 2 s
    if (m_ventana.elapsed() >= 2000) {
        const double seg = m_ventana.restart() / 1000.0;
        for (Estado &e : m_estado) {
            e.hz = e.datosVentana / seg;
            e.datosVentana = 0;
        }
    }

    emit actualizado();
}
