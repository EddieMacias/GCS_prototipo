#include "operacionwidget.h"
#include "tema.h"
#include "simuladorugv.h"
#include "telemetriavehiculo.h"
#include "ui_operacionwidget.h"

#include "fuentesmapa.h"

#include <QGridLayout>
#include <QGroupBox>
#include <QLabel>
#include <QPixmap>
#include <QEvent>
#include <QProgressBar>
#include <QPushButton>
#include <QSettings>

namespace {
// Tarjeta de telemetría: título pequeño en gris y valor grande (como un instrumento)
QString tarjeta(const QString &titulo, const QString &valor, const QString &extra = QString())
{
    return QString("<span style='color:" + Tema::hex(Tema::TextoSec) + "; font-size:10px'>%1</span><br>"
                   "<span style='font-size:20px; font-weight:bold'>%2</span>%3")
        .arg(titulo, valor, extra.isEmpty() ? QString() : "<br><span style='font-size:11px'>" + extra + "</span>");
}
const char *kEstiloTarjeta = "QLabel { border: 1px solid palette(mid); border-radius: 6px; padding: 6px 8px; }";
} // namespace

OperacionWidget::OperacionWidget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::OperacionWidget)
{
    ui->setupUi(this);

    // Zoom con botones + / − sobre el mapa (y con la rueda del ratón). El mapa no sigue al vehículo.
    ui->mapaOperacion->mostrarBotonesZoom();

    organizar();

    // En operación se ve mejor el terreno real: empezar en satélite (ficha "esri-sat")
    for (const FuenteMapa &fuente : catalogoMapas()) {
        if (fuente.id == "esri-sat")
            ui->mapaOperacion->setFuente(fuente);
    }
}

// Distribución: mapa grande | columna derecha (salud, telemetría en tarjetas, cámara);
// abajo, los mandos de la misión y el progreso por waypoints
void OperacionWidget::organizar()
{
    // 1) Fuera la columna izquierda "Instrumentos": sus datos pasan a tarjetas en la columna derecha.
    //    (El modo GNSS ya lo muestra el mini System Health: lblGps queda oculta.)
    ui->cuerpoOperacion->removeWidget(ui->grpInstrumentos);
    ui->grpInstrumentos->hide();
    ui->lblGps->setParent(this);
    ui->lblGps->hide();

    // 2) Telemetría: tarjetas en dos columnas
    auto *grpTelemetria = new QGroupBox("Telemetría", this);
    auto *rejilla = new QGridLayout(grpTelemetria);
    rejilla->setSpacing(6);
    for (QLabel *l : {ui->lblRumbo, ui->lblVelocidad, ui->lblServo, ui->lblRuedas, ui->lblRollPitch}) {
        l->setParent(grpTelemetria);
        l->setTextFormat(Qt::RichText);
        l->setStyleSheet(kEstiloTarjeta);
        l->setMinimumWidth(140);
    }
    ui->lblRumbo->setText(tarjeta("RUMBO", "— °"));
    ui->lblVelocidad->setText(tarjeta("VELOCIDAD", "— m/s"));
    ui->lblServo->setText(tarjeta("DIRECCIÓN (SERVO)", "— °"));
    ui->lblRuedas->setText(tarjeta("RUEDAS IZQ / DER (m/s)", "— / —"));
    ui->lblRollPitch->setText(tarjeta("ROLL / PITCH", "— / — °"));
    rejilla->addWidget(ui->lblRumbo, 0, 0);
    rejilla->addWidget(ui->lblVelocidad, 0, 1);
    rejilla->addWidget(ui->lblServo, 1, 0);
    rejilla->addWidget(ui->lblRuedas, 1, 1);
    rejilla->addWidget(ui->lblRollPitch, 1, 0, 1, 2);   // solo con el dron (en el sitio de las del UGV)
    ui->colDerechaOp->removeWidget(ui->grpEstadoUgv);
    ui->grpEstadoUgv->hide();

    // 3) Columna derecha: [mini System Health] · Telemetría · Cámara. Ancho fijo: el mapa se lleva el resto
    ui->colDerechaOp->removeWidget(ui->grpCamaraOp);
    ui->colDerechaOp->addWidget(grpTelemetria);
    ui->colDerechaOp->addWidget(ui->grpCamaraOp);
    ui->colDerechaOp->addStretch(1);
    // Miniatura 16:9: su tamaño no depende de la imagen (si no, cada cuadro la agrandaría)
    for (QWidget *w : {static_cast<QWidget *>(grpTelemetria), static_cast<QWidget *>(ui->grpCamaraOp)})
        w->setFixedWidth(340);
    // Botón para intercambiar mapa y video (también con doble clic en la miniatura)
    m_btnIntercambiar = new QPushButton(ui->grpCamaraOp);
    m_btnIntercambiar->setCursor(Qt::PointingHandCursor);
    ui->colVideoOp->addWidget(m_btnIntercambiar);
    connect(m_btnIntercambiar, &QPushButton::clicked, this, [this] { setVideoGrande(!m_videoGrande); });
    ui->lblVideoOp->installEventFilter(this);
    ui->cuerpoOperacion->setStretch(0, 1);   // mapa
    ui->cuerpoOperacion->setStretch(1, 0);   // columna derecha

    // 4) Barra inferior: progreso de la misión con barra (como en la pantalla de referencia)
    m_progreso = new QProgressBar(this);
    m_progreso->setTextVisible(false);
    m_progreso->setFixedWidth(220);
    m_progreso->setMaximumHeight(10);
    m_progreso->setRange(0, 1);
    m_progreso->setValue(0);
    const int i = ui->barraMision->indexOf(ui->lblProgreso);
    ui->barraMision->insertWidget(i, new QLabel("<b>Progreso</b>", this));
    ui->barraMision->insertWidget(i + 1, m_progreso);
    for (QPushButton *b : {ui->btnManual, ui->btnAuto, ui->btnIniciar, ui->btnPausar, ui->btnDetener})
        b->setMinimumHeight(30);

    setVehiculoAereo(false);
    m_videoGrande = true;   // fuerza a aplicar la distribución guardada
    setVideoGrande(QSettings().value("operacion/videoGrande", false).toBool());
}

void OperacionWidget::setVideoGrande(bool grande)
{
    if (grande == m_videoGrande)
        return;
    m_videoGrande = grande;
    QSettings().setValue("operacion/videoGrande", grande);
    QWidget *mapa = ui->mapaOperacion, *video = ui->lblVideoOp;
    ui->cuerpoOperacion->removeWidget(grande ? mapa : video);
    ui->colVideoOp->removeWidget(grande ? video : mapa);
    QWidget *centro = grande ? video : mapa, *mini = grande ? mapa : video;
    // Centro: ocupa todo el espacio libre. Miniatura: 16:9 en la columna derecha (340 px)
    centro->setMinimumSize(400, 300);
    centro->setMaximumSize(QWIDGETSIZE_MAX, QWIDGETSIZE_MAX);
    centro->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    mini->setMinimumSize(213, 120);
    mini->setMaximumSize(QWIDGETSIZE_MAX, 185);
    mini->setSizePolicy(QSizePolicy::Ignored, grande ? QSizePolicy::Fixed : QSizePolicy::Ignored);
    if (grande)
        mini->setFixedHeight(185);   // el mapa necesita altura fija para no aplastarse
    video->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Ignored);   // su tamaño no depende de la imagen
    ui->cuerpoOperacion->insertWidget(0, centro, 1);
    ui->colVideoOp->insertWidget(0, mini);
    ui->grpCamaraOp->setTitle(grande ? "Mapa" : "Cámara");
    m_btnIntercambiar->setText(grande ? "⇄  Mapa grande" : "⇄  Video grande");
    m_btnIntercambiar->setToolTip(grande ? "Volver a poner el mapa en el centro y el video a la derecha"
                                         : "Ver el video en el centro y el mapa pequeño a la derecha "
                                           "(también con doble clic en la miniatura)");
    video->setToolTip(grande ? QString() : "Doble clic: ver el video en grande");
    pintarCuadro();
}

bool OperacionWidget::eventFilter(QObject *objeto, QEvent *evento)
{
    if (objeto == ui->lblVideoOp) {
        if (evento->type() == QEvent::Resize)
            pintarCuadro();   // reescalar el último cuadro al nuevo tamaño
        else if (evento->type() == QEvent::MouseButtonDblClick)
            setVideoGrande(!m_videoGrande);
    }
    return QWidget::eventFilter(objeto, evento);
}

void OperacionWidget::mostrarCuadro(const QImage &cuadro)
{
    m_ultimoCuadro = cuadro;
    pintarCuadro();
}

void OperacionWidget::pintarCuadro()
{
    if (m_ultimoCuadro.isNull()) {
        ui->lblVideoOp->setPixmap(QPixmap());
        ui->lblVideoOp->setText("Sin video");
        return;
    }
    // Escalada al tamaño del recuadro, con su proporción (sin estirar)
    ui->lblVideoOp->setPixmap(QPixmap::fromImage(m_ultimoCuadro.scaled(
        ui->lblVideoOp->size() - QSize(2, 2), Qt::KeepAspectRatio, Qt::SmoothTransformation)));
}

void OperacionWidget::setVehiculoAereo(bool aereo)
{
    ui->lblServo->setVisible(!aereo);
    ui->lblRuedas->setVisible(!aereo);
    ui->lblRollPitch->setVisible(aereo);
}

OperacionWidget::~OperacionWidget()
{
    delete ui;
}

MapWidget *OperacionWidget::mapa() const
{
    return ui->mapaOperacion;
}

void OperacionWidget::ponerSalud(QWidget *miniPanel, QWidget *alarma)
{
    ui->colDerechaOp->insertWidget(0, miniPanel);
    ui->layoutOperacion->insertWidget(1, alarma);   // entre la barra de estado y el mapa
}

void OperacionWidget::mostrarVehiculo(const TelemetriaVehiculo &telemetria, const ParametrosUgv &plataforma)
{
    if (!telemetria.hayDatos()) {
        ui->mapaOperacion->setVehiculo(MapWidget::Vehiculo());   // invisible
        ui->mapaOperacion->setTramoActivo(-1);
        return;
    }
    const EstadoVehiculo &e = telemetria.estado();
    const bool viejo = telemetria.viejo();
    const QString edad = viejo ? QString(" <span style='color:" + Tema::hex(Tema::Error) + "'>(hace %1 s)</span>")
                                     .arg(telemetria.edadSegundos(), 0, 'f', 0)
                               : QString();

    ui->lblModo->setText("<b>MODO:</b> " + e.modo.toHtmlEscaped() + edad);
    ui->lblRumbo->setText(tarjeta("RUMBO", QString("%1°").arg(e.rumboDeg, 3, 'f', 0, QChar('0')), edad));
    ui->lblVelocidad->setText(tarjeta("VELOCIDAD", QString("%1 m/s").arg(e.velocidad, 0, 'f', 2), edad));
    ui->lblServo->setText(tarjeta("DIRECCIÓN (SERVO)",
                                  QString("%1%2°").arg(e.direccionDeg >= 0 ? "+" : "").arg(e.direccionDeg, 0, 'f', 1)));
    ui->lblRuedas->setText(tarjeta("RUEDAS IZQ / DER (m/s)",
                                   QString("%1 / %2").arg(e.ruedaIzq, 0, 'f', 2).arg(e.ruedaDer, 0, 'f', 2)));
    m_progreso->setRange(0, (std::max)(e.wpTotal, 1));
    m_progreso->setValue(e.wpActual >= 0 ? e.wpActual : 0);
    if (e.wpActual >= 0)
        ui->lblProgreso->setText(QString("Waypoint %1 de %2").arg(e.wpActual + 1).arg(e.wpTotal));
    else
        ui->lblProgreso->setText(e.wpTotal > 0 ? QString("Sin misión en curso (%1 waypoints cargados)").arg(e.wpTotal)
                                               : QString("Waypoint — de —"));

    MapWidget::Vehiculo v;
    v.visible = true;
    v.lat = e.lat;
    v.lon = e.lon;
    v.rumboDeg = e.rumboDeg;
    v.direccionDeg = e.direccionDeg;
    v.largoM = plataforma.largo;
    v.anchoM = plataforma.ancho;
    v.viejo = viejo;
    v.edadS = telemetria.edadSegundos();
    ui->mapaOperacion->setVehiculo(v);
    ui->mapaOperacion->setTramoActivo(viejo ? -1 : e.wpActual);
}
