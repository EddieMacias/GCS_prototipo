#ifndef OPERACIONWIDGET_H
#define OPERACIONWIDGET_H

#include <QImage>
#include <QWidget>

class MapWidget;
class QProgressBar;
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
    // Tarjetas del UGV (servo, ruedas) o del dron (roll / pitch)
    void setVehiculoAereo(bool aereo);
    // Miniatura del video de la cámara (imagen nula = "Sin video")
    void mostrarCuadro(const QImage &cuadro);
    // Para la pestaña «Cámara»: misma distribución, pero el video en el centro y el mapa pequeño
    // a la derecha (en lugar de la miniatura del video)
    void ponerVideoEnCentro(QWidget *video);

signals:
    void miniaturaPulsada();   // doble clic en la miniatura del video

protected:
    bool eventFilter(QObject *objeto, QEvent *evento) override;

private:
    void organizar();
    void pintarCuadro();

    Ui::OperacionWidget *ui;
    QProgressBar *m_progreso = nullptr;
    QImage m_ultimoCuadro;
    bool m_vistaCamara = false;
};

#endif // OPERACIONWIDGET_H
