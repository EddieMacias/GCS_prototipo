#ifndef SALUDSISTEMA_H
#define SALUDSISTEMA_H

#include <QElapsedTimer>
#include <QObject>
#include <QString>
#include <QVector>

// "System Health": decide si cada sensor que la Zynq lee por su bus está vivo.
//
// Regla única: si un sensor da datos nuevos dentro de su timeout → VERDE; si no → ROJO.
// (Al arrancar, como aún no ha llegado nada, todo está en rojo.)
//
// Cómo llegan los datos: la Zynq lleva un contador por bus que sube cada vez que recibe
// una trama válida de ese sensor (checksum OK). Envía esos contadores a la GCS en el
// mensaje MAVLink GRIFO_SENSOR_HEALTH. Si un contador cambia, ese sensor está vivo.
//
// Cada vehículo (UGV / Quadcopter) tiene su propia lista de sensores: ver perfilSensores().
class SaludSistema : public QObject
{
    Q_OBJECT

public:
    enum Vehiculo { Ugv = 0, Quadcopter = 1 };   // mismo orden que el selector de la pestaña Misión
    enum { Enlace = 0 };                         // el sensor 0 siempre es el enlace (cualquier MAVLink)

    struct InfoSensor {
        QString clave;       // nombre corto: barra de estado y QSettings
        QString nombre;      // nombre que se ve en pantalla
        QString bus;         // de dónde lo lee la Zynq
        int timeoutMs;       // sin datos durante este tiempo → rojo
        double hzEsperados;  // frecuencia típica del sensor (la usa el simulador)
        bool opcional = false;   // puede no estar instalado (p. ej. el ZED-F9P): no pone el sistema en rojo
    };

    // La lista de sensores de cada vehículo. Para añadir uno, se añade aquí una línea.
    // El orden es el bit en systemHealth (byte SENSOR STATUS) y el índice del contador en el mensaje.
    static QVector<InfoSensor> perfilSensores(Vehiculo v);

    explicit SaludSistema(QObject *parent = nullptr);

    Vehiculo vehiculo() const { return m_vehiculo; }
    void setVehiculo(int v);
    static QString nombreVehiculo(int v) { return v == Quadcopter ? "Quadcopter" : "UGV"; }

    int numSensores() const { return m_info.size(); }
    const InfoSensor &info(int sensor) const { return m_info[sensor]; }
    bool sano(int sensor) const { return m_estado[sensor].sano; }
    // ¿Está instalado? Lo dice el vehículo en GRIFO_SENSOR_HEALTH.present. Los sensores que no
    // están se ven en gris ("No instalado") y no cuentan para el semáforo general.
    bool presente(int sensor) const { return m_estado[sensor].presente; }
    bool sistemaSano() const { return m_sistemaSano; }   // verde solo si TODOS están en verde
    quint32 variable() const;                            // bit n = 1 si el sensor n está sano
    QStringList sensoresEnFalla() const;
    double edadSegundos(int sensor) const;               // tiempo desde el último dato (-1 = nunca)
    double frecuenciaHz(int sensor) const { return m_estado[sensor].hz; }
    QString textoEstado(int sensor) const;
    void setTimeoutMs(int sensor, int ms);

public slots:
    // Cualquier mensaje MAVLink válido que llegue del vehículo demuestra que el enlace vive
    void enlaceRecibido();
    // Llegaron 'cuantos' datos nuevos de un sensor
    void datoRecibido(int sensor, int cuantos = 1);
    // Contenido de GRIFO_SENSOR_HEALTH: contadores[n] y bit n de presentes = sensor n (0 = XBee)
    void contadoresRecibidos(const QVector<quint16> &contadores, int presentes = -1);

signals:
    void sensoresCambiados();                     // cambió el vehículo → otra lista de sensores
    void estadoCambiado(int sensor, bool sano);   // un semáforo cambió de color
    void sistemaCambiado(bool sano);              // cambió el semáforo general
    void actualizado();                           // tras cada revisión (para refrescar la pantalla)

private slots:
    void evaluar();   // revisa los timeouts (5 veces por segundo)

private:
    struct Estado {
        QElapsedTimer ultimo;        // cuándo llegó el último dato (inválido = nunca)
        bool sano = false;
        bool presente = true;
        int datosVentana = 0;        // datos contados para calcular la frecuencia
        double hz = 0.0;
        bool tieneContador = false;  // ya recibimos un primer contador (referencia)
        quint16 contador = 0;
    };
    QString claveAjuste(int sensor) const;

    Vehiculo m_vehiculo = Ugv;
    QVector<InfoSensor> m_info;
    QVector<Estado> m_estado;
    QElapsedTimer m_ventana;         // ventana de 2 s para medir la frecuencia
    bool m_sistemaSano = false;
};

#endif // SALUDSISTEMA_H
