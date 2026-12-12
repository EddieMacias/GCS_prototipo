#include "pruebaxbee.h"

#include <QTimer>
#include <algorithm>

#ifdef GRIFO_SERIAL
#include <QSerialPort>
#endif

namespace {
constexpr int kEsperaFinMs = 3000;   // eco: sin datos nuevos durante 3 s → la prueba termina
}

QString PruebaXbee::Resultado::resumen() const
{
    if (!eco)
        return QString("Enviadas %1 líneas (%2 bytes) en %3 s. Revisa en el otro extremo que llegó hasta la línea %4.")
            .arg(enviadas).arg(bytesEnviados).arg(segundos, 0, 'f', 1).arg(enviadas, 6, 10, QChar('0'));
    return QString("Enviadas %1 · recibidas bien %2 · perdidas %3 (%4 %) · corruptas %5 · desordenadas %6 · "
                   "duplicadas %7\nCaudal ida y vuelta %8 B/s en %9 s")
        .arg(enviadas).arg(recibidas).arg(perdidas).arg(perdidaPct(), 0, 'f', 2).arg(corruptas)
        .arg(desordenadas).arg(duplicadas).arg(caudal(), 0, 'f', 0).arg(segundos, 0, 'f', 1);
}

PruebaXbee::PruebaXbee(QObject *parent)
    : QObject(parent)
{
    m_temporizador = new QTimer(this);
    m_temporizador->setInterval(10);
    connect(m_temporizador, &QTimer::timeout, this, &PruebaXbee::enviarTanda);
}

PruebaXbee::~PruebaXbee()
{
    detener();
}

bool PruebaXbee::disponible()
{
#ifdef GRIFO_SERIAL
    return true;
#else
    return false;
#endif
}

QByteArray PruebaXbee::linea(int n, int longitud)
{
    QByteArray l = QByteArray::number(n).rightJustified(6, '0');
    l += ' ';
    for (int i = 0; i < longitud; ++i)
        l += char('A' + (n + i) % 26);
    quint8 xorTotal = 0;
    for (char c : l)
        xorTotal ^= quint8(c);
    l += ' ';
    l += QByteArray::number(xorTotal, 16).toUpper().rightJustified(2, '0');
    return l;
}

int PruebaXbee::verificar(const QByteArray &recibida, int longitud)
{
    // Formato: 6 dígitos, espacio, 'longitud' letras, espacio, 2 hex
    if (recibida.size() != 6 + 1 + longitud + 1 + 2)
        return -1;
    bool ok = false;
    const int n = recibida.left(6).toInt(&ok);
    if (!ok || n < 0)
        return -1;
    return recibida == linea(n, longitud) ? n : -1;
}

bool PruebaXbee::iniciar(const QString &puerto, int baudios, int lineas, int longitud, bool eco)
{
    if (m_enCurso)
        return false;
    m_res = Resultado();
    m_res.eco = eco;
#ifdef GRIFO_SERIAL
    m_puerto = new QSerialPort(puerto, this);
    m_puerto->setBaudRate(baudios);
    m_puerto->setDataBits(QSerialPort::Data8);
    m_puerto->setParity(QSerialPort::NoParity);
    m_puerto->setStopBits(QSerialPort::OneStop);
    m_puerto->setFlowControl(QSerialPort::NoFlowControl);
    if (!m_puerto->open(QIODevice::ReadWrite)) {
        const QString error = "No se pudo abrir " + puerto + ": " + m_puerto->errorString();
        delete m_puerto;
        m_puerto = nullptr;
        emit terminada(m_res, error);
        return false;
    }
    m_puerto->clear();   // descartar lo que hubiera en los buffers
    connect(m_puerto, &QSerialPort::readyRead, this, &PruebaXbee::leer);
    connect(m_puerto, &QSerialPort::errorOccurred, this, [this](QSerialPort::SerialPortError e) {
        if (e != QSerialPort::NoError && e != QSerialPort::TimeoutError && m_enCurso)
            terminar("Error del puerto: " + m_puerto->errorString());
    });
#else
    Q_UNUSED(puerto);
    emit terminada(m_res, "GRIFO se compiló sin Qt Serial Port: instala el módulo para usar la prueba.");
    return false;
#endif
    m_total = (std::max)(1, lineas);
    m_longitud = (std::max)(1, longitud);
    m_baudios = (std::max)(1200, baudios);
    m_llegada = QVector<bool>(m_total, false);
    m_buffer.clear();
    m_siguiente = 0;
    m_ultimoNumero = -1;
    m_credito = 0;
    m_tUltimo = 0;
    m_enCurso = true;
    m_reloj.start();
    m_ultimaRecepcion.start();
    m_temporizador->start();
    return true;
}

void PruebaXbee::enviarTanda()
{
#ifdef GRIFO_SERIAL
    if (!m_enCurso || !m_puerto)
        return;
    // Crédito de bytes según el tiempo: 90 % de la UART (8N1 = 10 bits por byte)
    const qint64 ahora = m_reloj.elapsed();
    m_credito += (ahora - m_tUltimo) / 1000.0 * m_baudios / 10.0 * 0.9;
    m_tUltimo = ahora;
    const int tamLinea = 6 + 1 + m_longitud + 1 + 2 + 2;
    m_credito = (std::min)(m_credito, 4.0 * tamLinea + 256);   // sin ráfagas grandes tras una pausa
    while (m_siguiente < m_total && m_credito >= tamLinea) {
        const QByteArray l = linea(m_siguiente + 1, m_longitud) + "\r\n";
        m_puerto->write(l);
        m_res.bytesEnviados += l.size();
        m_credito -= l.size();
        ++m_siguiente;
        m_res.enviadas = m_siguiente;
    }
    emit progreso(m_res.enviadas, m_res.recibidas, m_total);
    revisarFin();
#endif
}

void PruebaXbee::leer()
{
#ifdef GRIFO_SERIAL
    if (!m_puerto)
        return;
    m_buffer += m_puerto->readAll();
    m_ultimaRecepcion.start();
    int fin;
    while ((fin = m_buffer.indexOf('\n')) >= 0) {
        QByteArray l = m_buffer.left(fin);
        m_buffer.remove(0, fin + 1);
        if (l.endsWith('\r'))
            l.chop(1);
        if (l.isEmpty())
            continue;
        const int n = verificar(l, m_longitud);
        if (n < 1 || n > m_total) {
            ++m_res.corruptas;
            continue;
        }
        if (m_llegada[n - 1]) {
            ++m_res.duplicadas;
            continue;
        }
        m_llegada[n - 1] = true;
        ++m_res.recibidas;
        m_res.bytesRecibidos += l.size() + 2;
        if (n < m_ultimoNumero)
            ++m_res.desordenadas;
        m_ultimoNumero = (std::max)(m_ultimoNumero, n);
        m_res.segundos = m_reloj.elapsed() / 1000.0;
    }
    // Una "línea" enorme sin fin de línea es basura: no dejar crecer el buffer
    if (m_buffer.size() > 4096) {
        ++m_res.corruptas;
        m_buffer.clear();
    }
    revisarFin();
#endif
}

void PruebaXbee::revisarFin()
{
#ifdef GRIFO_SERIAL
    if (!m_enCurso || m_siguiente < m_total)
        return;
    if (!m_res.eco) {
        if (m_puerto->bytesToWrite() == 0) {
            m_res.segundos = m_reloj.elapsed() / 1000.0;
            terminar();
        }
        return;
    }
    if (m_res.recibidas >= m_total || m_ultimaRecepcion.elapsed() > kEsperaFinMs)
        terminar();
#endif
}

void PruebaXbee::detener()
{
    if (m_enCurso)
        terminar("Prueba detenida por el operador");
}

void PruebaXbee::terminar(const QString &error)
{
    m_temporizador->stop();
    m_enCurso = false;
    m_res.perdidas = m_res.eco ? m_res.enviadas - m_res.recibidas : 0;
#ifdef GRIFO_SERIAL
    if (m_puerto) {
        m_puerto->close();
        m_puerto->deleteLater();
        m_puerto = nullptr;
    }
#endif
    emit terminada(m_res, error);
}
