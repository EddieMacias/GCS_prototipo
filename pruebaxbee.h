#ifndef PRUEBAXBEE_H
#define PRUEBAXBEE_H

#include <QByteArray>
#include <QElapsedTimer>
#include <QObject>
#include <QString>
#include <QVector>

class QSerialPort;
class QTimer;

// ---------------------------------------------------------------------------------------------
// Prueba del enlace XBee con LÍNEAS NUMERADAS (lo mismo que se hace a mano con RealTerm).
//
// GRIFO envía N líneas como esta (XBee en modo transparente):
//     000123 DEFGHIJKLMNOPQRS… 5A\r\n
//     └ número └ texto que depende del número  └ checksum XOR (hex)
//
// Dos modos:
//   · Eco: el otro extremo devuelve todo lo que recibe (XBee remoto con DIN unido a DOUT, o la
//     Zynq reenviando). GRIFO comprueba cada línea que vuelve: perdidas, corruptas, desordenadas,
//     duplicadas y el caudal real ida y vuelta.
//   · Solo envío: GRIFO envía y el otro lado se revisa a mano (RealTerm, log de la Zynq).
//
// El envío se reparte en el tiempo para no pasar del 90 % de la velocidad de la UART.
// ---------------------------------------------------------------------------------------------
class PruebaXbee : public QObject
{
    Q_OBJECT
public:
    struct Resultado {
        int enviadas = 0;
        int recibidas = 0;       // líneas correctas distintas
        int perdidas = 0;        // enviadas que no volvieron
        int corruptas = 0;       // llegaron con el texto o el checksum mal
        int desordenadas = 0;    // llegaron después de una de número mayor
        int duplicadas = 0;
        qint64 bytesEnviados = 0;
        qint64 bytesRecibidos = 0;
        double segundos = 0;     // desde la primera línea enviada hasta la última recibida
        bool eco = true;
        double perdidaPct() const { return enviadas ? 100.0 * perdidas / enviadas : 0.0; }
        double caudal() const { return segundos > 0 ? bytesRecibidos / segundos : 0.0; }   // B/s útiles
        QString resumen() const;
    };

    explicit PruebaXbee(QObject *parent = nullptr);
    ~PruebaXbee() override;

    static bool disponible();   // ¿GRIFO se compiló con Qt Serial Port?
    bool enCurso() const { return m_enCurso; }

    // Línea número n con un texto de 'longitud' letras (sin \r\n). Pública para las pruebas.
    static QByteArray linea(int n, int longitud);
    // Devuelve el número de la línea si es correcta, o −1 si está corrupta
    static int verificar(const QByteArray &linea, int longitud);

public slots:
    bool iniciar(const QString &puerto, int baudios, int lineas, int longitud, bool eco);
    void detener();

signals:
    void progreso(int enviadas, int recibidas, int total);
    void terminada(const PruebaXbee::Resultado &resultado, const QString &error);

private:
    void enviarTanda();
    void leer();
    void revisarFin();
    void terminar(const QString &error = QString());

    QSerialPort *m_puerto = nullptr;
    QTimer *m_temporizador = nullptr;
    QElapsedTimer m_reloj, m_ultimaRecepcion;
    QByteArray m_buffer;
    QVector<bool> m_llegada;
    Resultado m_res;
    int m_total = 0, m_longitud = 0, m_siguiente = 0, m_ultimoNumero = -1;
    int m_baudios = 115200;
    double m_credito = 0;     // bytes que se pueden enviar ya
    qint64 m_tUltimo = 0;     // ms de la última tanda
    bool m_enCurso = false;
};

#endif // PRUEBAXBEE_H
