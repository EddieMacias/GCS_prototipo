#ifndef OPERACIONWIDGET_H
#define OPERACIONWIDGET_H

#include <QWidget>

class MapWidget;
class TelemetriaVehiculo;
struct ParametrosUgv;

namespace Ui {
class OperacionWidget;
}

// Pestaña "Operación": mapa en vivo, instrumentos y control de la misión.
// Por ahora muestra el mapa con los waypoints; la telemetría llegará con el datalink.
class OperacionWidget : public QWidget
{
    Q_OBJECT

public:
    explicit OperacionWidget(QWidget *parent = nullptr);
    ~OperacionWidget() override;

    MapWidget *mapa() const;   // para que MainWindow le pase el centro y los waypoints
    // Coloca el mini System Health (columna derecha, arriba) y la franja de alarma (sobre el mapa)
    void ponerSalud(QWidget *miniPanel, QWidget *alarma);
    // Muestra el estado del vehículo: instrumentos, icono en el mapa y tramo activo.
    // El mapa NO sigue al vehículo (moverlo durante la operación molesta): lo mueve el operador.
    void mostrarVehiculo(const TelemetriaVehiculo &telemetria, const ParametrosUgv &plataforma);

private:
    Ui::OperacionWidget *ui;
};

#endif // OPERACIONWIDGET_H
