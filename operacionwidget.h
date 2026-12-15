#ifndef OPERACIONWIDGET_H
#define OPERACIONWIDGET_H

#include <QImage>
#include <QWidget>

class MapWidget;
class QProgressBar;
class QPushButton;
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
    // Video de la cámara (imagen nula = "Sin video"): en la miniatura o en grande
    void mostrarCuadro(const QImage &cuadro);
    // true = video grande en el centro y mapa pequeño a la derecha (se recuerda entre sesiones)
    void setVideoGrande(bool grande);
    bool videoGrande() const { return m_videoGrande; }

protected:
    bool eventFilter(QObject *objeto, QEvent *evento) override;

private:
    void organizar();
    void pintarCuadro();

    Ui::OperacionWidget *ui;
    QProgressBar *m_progreso = nullptr;
    QPushButton *m_btnIntercambiar = nullptr;
    QImage m_ultimoCuadro;
    bool m_videoGrande = false;
};

#endif // OPERACIONWIDGET_H
