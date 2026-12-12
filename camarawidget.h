#ifndef CAMARAWIDGET_H
#define CAMARAWIDGET_H

#include <QElapsedTimer>
#include <QImage>
#include <QTimer>
#include <QWidget>

class QCheckBox;
class QLabel;
class QPushButton;
class VistaVideo;
class TelemetriaVehiculo;
#ifdef GRIFO_VIDEO
class QMediaPlayer;
class QVideoSink;
class QVideoFrame;
#endif

// Pestaña "Cámara": video de la RPi Camera por Wi-Fi (RTSP, HTTP/MJPEG...), con un HUD
// de la telemetría encima, capturas en PNG y pantalla completa.
// La URL se configura en Comunicaciones. Necesita el módulo Qt Multimedia (opcional al compilar).
class CamaraWidget : public QWidget
{
    Q_OBJECT

public:
    explicit CamaraWidget(QWidget *parent = nullptr);
    ~CamaraWidget() override;

    // Datos del HUD
    void mostrarVehiculo(const TelemetriaVehiculo &telemetria);

signals:
    void nuevoCuadro(const QImage &cuadro);   // para la miniatura de Operación
    void videoDetenido();

private:
    void conectar();
    void desconectar(const QString &aviso);
    void capturar();
    void alternarPantallaCompleta();
    void ponerEstado(const QString &texto, const QString &color);
    QString urlConfigurada() const;
#ifdef GRIFO_VIDEO
    void cuadroRecibido(const QVideoFrame &cuadro);
    QMediaPlayer *m_reproductor = nullptr;
    QVideoSink *m_sumidero = nullptr;
#endif

    VistaVideo *m_vista = nullptr;
    QLabel *m_lblUrl = nullptr;
    QLabel *m_lblEstado = nullptr;
    QPushButton *m_btnConectar = nullptr;
    QPushButton *m_btnCaptura = nullptr;
    QPushButton *m_btnCompleta = nullptr;
    QCheckBox *m_chkHud = nullptr;

    bool m_conectado = false;
    QTimer m_vigilancia;          // sin cuadros durante un rato = sin imagen
    QElapsedTimer m_ultimoCuadro;
    QElapsedTimer m_reloj;        // para los cuadros por segundo
    int m_cuadrosEnSegundo = 0;
    double m_fps = 0.0;
};

#endif // CAMARAWIDGET_H
