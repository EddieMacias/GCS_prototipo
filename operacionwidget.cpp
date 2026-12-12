#include "operacionwidget.h"
#include "simuladorugv.h"
#include "telemetriavehiculo.h"
#include "ui_operacionwidget.h"

#include "fuentesmapa.h"

OperacionWidget::OperacionWidget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::OperacionWidget)
{
    ui->setupUi(this);

    // Zoom con botones + / − sobre el mapa (y con la rueda del ratón). El mapa no sigue al vehículo.
    ui->mapaOperacion->mostrarBotonesZoom();

    // En operación se ve mejor el terreno real: empezar en satélite (ficha "esri-sat")
    for (const FuenteMapa &fuente : catalogoMapas()) {
        if (fuente.id == "esri-sat")
            ui->mapaOperacion->setFuente(fuente);
    }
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
    const QString edad = viejo ? QString(" <span style='color:#c62828'>(hace %1 s)</span>")
                                     .arg(telemetria.edadSegundos(), 0, 'f', 0)
                               : QString();

    ui->lblModo->setText("<b>MODO:</b> " + e.modo.toHtmlEscaped() + edad);
    ui->lblRumbo->setText(QString("Rumbo: %1°").arg(e.rumboDeg, 3, 'f', 0, QChar('0')) + edad);
    ui->lblVelocidad->setText(QString("Velocidad: %1 m/s").arg(e.velocidad, 0, 'f', 2) + edad);
    ui->lblServo->setText(QString("Servo: %1%2°").arg(e.direccionDeg >= 0 ? "+" : "").arg(e.direccionDeg, 0, 'f', 1));
    ui->lblRuedas->setText(QString("Ruedas izq / der: %1 / %2 m/s").arg(e.ruedaIzq, 0, 'f', 2).arg(e.ruedaDer, 0, 'f', 2));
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
