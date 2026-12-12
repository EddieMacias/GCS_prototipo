#include "camarawidget.h"
#include "telemetriavehiculo.h"
#include "tema.h"
#include "vistavideo.h"

#include <QCheckBox>
#include <QDateTime>
#include <QDir>
#include <QHBoxLayout>
#include <QKeySequence>
#include <QLabel>
#include <QPushButton>
#include <QSettings>
#include <QShortcut>
#include <QStandardPaths>
#include <QUrl>
#include <QVBoxLayout>

#ifdef GRIFO_VIDEO
#include <QMediaPlayer>
#include <QVideoFrame>
#include <QVideoSink>
#endif

namespace {
// Colores de estado de la paleta acordada (solo para estados)
QString kGris() { return Tema::hex(Tema::TextoSec); }
QString kVerde() { return Tema::hex(Tema::Ok); }
QString kAmbar() { return Tema::hex(Tema::Precaucion); }
QString kRojo() { return Tema::hex(Tema::Error); }
constexpr int kSinImagenMs = 8000;   // sin cuadros durante esto → "sin imagen"
}

CamaraWidget::CamaraWidget(QWidget *parent)
    : QWidget(parent)
{
    auto *raiz = new QVBoxLayout(this);
    raiz->setSpacing(4);

    m_vista = new VistaVideo(this);
    m_vista->setToolTip("Doble clic: pantalla completa (Esc para salir)");
    raiz->addWidget(m_vista, 1);

    // Barra inferior: origen | mandos | estado
    auto *barra = new QHBoxLayout;
    m_lblUrl = new QLabel(this);
    m_lblUrl->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Preferred);
    m_lblUrl->setToolTip("La URL de la cámara se cambia en la pestaña Comunicaciones");
    m_btnConectar = new QPushButton("▶ Conectar", this);
    m_btnConectar->setMinimumWidth(110);
    m_btnCaptura = new QPushButton("Capturar imagen", this);
    m_btnCaptura->setToolTip("Guarda el cuadro actual en PNG (con el HUD si está visible)");
    m_btnCaptura->setEnabled(false);
    m_btnCompleta = new QPushButton("Pantalla completa", this);
    m_btnCompleta->setToolTip("También con doble clic sobre el video. Esc para salir");
    m_chkHud = new QCheckBox("Datos sobre el video", this);
    m_chkHud->setToolTip("Modo, rumbo, velocidad y waypoint encima de la imagen");
    m_chkHud->setChecked(QSettings().value("camara/hud", true).toBool());
    m_vista->setHudVisible(m_chkHud->isChecked());
    m_lblEstado = new QLabel(this);

    barra->addWidget(m_btnConectar);
    barra->addWidget(m_btnCaptura);
    barra->addWidget(m_btnCompleta);
    barra->addSpacing(8);
    barra->addWidget(m_chkHud);
    barra->addSpacing(12);
    barra->addWidget(m_lblUrl, 1);
    barra->addWidget(m_lblEstado);
    raiz->addLayout(barra);

    connect(m_btnConectar, &QPushButton::clicked, this, [this] {
        if (m_conectado) desconectar("Video detenido");
        else conectar();
    });
    connect(m_btnCaptura, &QPushButton::clicked, this, &CamaraWidget::capturar);
    connect(m_btnCompleta, &QPushButton::clicked, this, &CamaraWidget::alternarPantallaCompleta);
    connect(m_vista, &VistaVideo::dobleClic, this, &CamaraWidget::alternarPantallaCompleta);
    connect(m_chkHud, &QCheckBox::toggled, this, [this](bool v) {
        m_vista->setHudVisible(v);
        QSettings().setValue("camara/hud", v);
    });
    auto *esc = new QShortcut(QKeySequence(Qt::Key_Escape), m_vista);
    esc->setContext(Qt::WidgetWithChildrenShortcut);
    m_vista->setFocusPolicy(Qt::StrongFocus);
    connect(esc, &QShortcut::activated, this, [this] {
        if (m_vista->isWindow()) alternarPantallaCompleta();
    });

    // Vigilancia: si dejan de llegar cuadros, avisar (el enlace Wi-Fi se pudo caer)
    m_vigilancia.setInterval(1000);
    connect(&m_vigilancia, &QTimer::timeout, this, [this] {
        if (!m_conectado)
            return;
        if (m_reloj.isValid() && m_reloj.elapsed() >= 1000) {
            m_fps = m_cuadrosEnSegundo * 1000.0 / m_reloj.elapsed();
            m_cuadrosEnSegundo = 0;
            m_reloj.restart();
        }
        if (!m_ultimoCuadro.isValid()) {
            ponerEstado("● Conectando…", kAmbar());
        } else if (m_ultimoCuadro.elapsed() > kSinImagenMs) {
            ponerEstado(QString("● Sin imagen hace %1 s").arg(m_ultimoCuadro.elapsed() / 1000), kRojo());
        } else {
            const QSize t = m_vista->cuadro().size();
            ponerEstado(QString("● En vivo · %1×%2 · %3 fps").arg(t.width()).arg(t.height()).arg(m_fps, 0, 'f', 0),
                        kVerde());
        }
    });

#ifdef GRIFO_VIDEO
    m_reproductor = new QMediaPlayer(this);
    m_sumidero = new QVideoSink(this);
    m_reproductor->setVideoOutput(m_sumidero);
    connect(m_sumidero, &QVideoSink::videoFrameChanged, this, &CamaraWidget::cuadroRecibido);
    connect(m_reproductor, &QMediaPlayer::errorOccurred, this, [this](QMediaPlayer::Error, const QString &texto) {
        if (!m_conectado)
            return;
        desconectar("No se pudo abrir el video");
        ponerEstado("● Error: " + (texto.isEmpty() ? QString("sin respuesta") : texto), kRojo());
    });
    connect(m_reproductor, &QMediaPlayer::mediaStatusChanged, this, [this](QMediaPlayer::MediaStatus s) {
        if (m_conectado && s == QMediaPlayer::EndOfMedia) {   // un archivo de prueba se repite
            m_reproductor->setPosition(0);
            m_reproductor->play();
        }
    });
    desconectar("Sin video · pulsa ▶ Conectar");
#else
    m_btnConectar->setEnabled(false);
    m_btnConectar->setToolTip("Esta compilación no tiene Qt Multimedia: instálalo con el Qt Maintenance Tool "
                              "(Additional Libraries → Qt Multimedia) y vuelve a compilar");
    desconectar("Video no disponible: falta el módulo Qt Multimedia");
    ponerEstado("● Sin Qt Multimedia", kAmbar());
#endif
}

CamaraWidget::~CamaraWidget()
{
#ifdef GRIFO_VIDEO
    // Que el reproductor no avise de nada a un objeto que ya se está destruyendo
    m_reproductor->disconnect(this);
    m_sumidero->disconnect(this);
    m_reproductor->stop();
#endif
    if (m_vista->isWindow())
        delete m_vista;   // en pantalla completa no tiene padre
}

QString CamaraWidget::urlConfigurada() const
{
    return QSettings().value("camara/url", "rtsp://192.168.1.50:8554/camara").toString().trimmed();
}

void CamaraWidget::ponerEstado(const QString &texto, const QString &color)
{
    m_lblEstado->setText(QString("<span style='color:%1'>%2</span>").arg(color, texto.toHtmlEscaped()));
}

void CamaraWidget::conectar()
{
#ifdef GRIFO_VIDEO
    const QString url = urlConfigurada();
    if (url.isEmpty()) {
        ponerEstado("● Falta la URL (pestaña Comunicaciones)", kAmbar());
        return;
    }
    m_lblUrl->setText("<span style='color:" + Tema::hex(Tema::TextoSec) + "'>" + url.toHtmlEscaped() + "</span>");
    m_conectado = true;
    m_ultimoCuadro.invalidate();
    m_reloj.start();
    m_cuadrosEnSegundo = 0;
    m_fps = 0;
    m_btnConectar->setText("■ Detener");
    m_vista->limpiar("Conectando con " + url + " …");
    ponerEstado("● Conectando…", kAmbar());
    m_reproductor->setSource(QUrl::fromUserInput(url));
    m_reproductor->play();
    m_vigilancia.start();
#endif
}

void CamaraWidget::desconectar(const QString &aviso)
{
    m_conectado = false;
    m_vigilancia.stop();
#ifdef GRIFO_VIDEO
    if (m_reproductor) {
        m_reproductor->stop();
        m_reproductor->setSource(QUrl());
    }
#endif
    m_btnConectar->setText("▶ Conectar");
    m_btnCaptura->setEnabled(false);
    m_vista->limpiar(aviso);
    m_lblUrl->setText("<span style='color:" + Tema::hex(Tema::TextoSec) + "'>" + urlConfigurada().toHtmlEscaped() + "</span>");
    ponerEstado("● Desconectada", kGris());
    emit videoDetenido();
}

#ifdef GRIFO_VIDEO
void CamaraWidget::cuadroRecibido(const QVideoFrame &cuadro)
{
    if (!m_conectado || !cuadro.isValid())
        return;
    const QImage imagen = cuadro.toImage();
    if (imagen.isNull())
        return;
    const bool primero = !m_ultimoCuadro.isValid();
    m_ultimoCuadro.start();
    ++m_cuadrosEnSegundo;
    m_vista->setCuadro(imagen);
    m_btnCaptura->setEnabled(true);
    if (primero) {
        ponerEstado(QString("● En vivo · %1×%2").arg(imagen.width()).arg(imagen.height()), kVerde());
    }
    emit nuevoCuadro(imagen);
}
#endif

void CamaraWidget::capturar()
{
    const QImage imagen = m_chkHud->isChecked() ? m_vista->imagenConHud() : m_vista->cuadro();
    if (imagen.isNull())
        return;
    const QString carpeta = QStandardPaths::writableLocation(QStandardPaths::PicturesLocation) + "/GRIFO";
    QDir().mkpath(carpeta);
    const QString archivo = carpeta + "/camara_" + QDateTime::currentDateTime().toString("yyyyMMdd_HHmmss") + ".png";
    if (imagen.save(archivo))
        ponerEstado("● Captura guardada: " + QDir::toNativeSeparators(archivo), kVerde());
    else
        ponerEstado("● No se pudo guardar la captura en " + carpeta, kRojo());
}

void CamaraWidget::alternarPantallaCompleta()
{
    if (!m_vista->isWindow()) {
        m_vista->setParent(nullptr);
        m_vista->setWindowTitle("GRIFO · Cámara");
        m_vista->showFullScreen();
        m_vista->activateWindow();
        m_vista->setFocus();
    } else {
        m_vista->showNormal();
        static_cast<QVBoxLayout *>(layout())->insertWidget(0, m_vista, 1);
        m_vista->show();
    }
}

void CamaraWidget::mostrarVehiculo(const TelemetriaVehiculo &telemetria)
{
    if (!telemetria.hayDatos()) {
        m_vista->setHud(QString(), {"Sin telemetría del vehículo"}, true);
        return;
    }
    const EstadoVehiculo &e = telemetria.estado();
    QStringList abajo;
    abajo << QString("Rumbo %1°").arg(e.rumboDeg, 3, 'f', 0, QChar('0'))
          << QString("Velocidad %1 m/s").arg(e.velocidad, 0, 'f', 1);
    if (e.wpActual >= 0)
        abajo << QString("WP %1/%2").arg(e.wpActual + 1).arg(e.wpTotal);
    if (telemetria.viejo())
        abajo << QString("(hace %1 s)").arg(telemetria.edadSegundos(), 0, 'f', 0);
    m_vista->setHud(e.modo, abajo, telemetria.viejo());
}
