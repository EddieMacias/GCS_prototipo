#ifndef PLATAFORMAWIDGET_H
#define PLATAFORMAWIDGET_H

#include <QJsonObject>
#include <QList>
#include <QPointer>
#include <QWidget>

class QGroupBox;
class QVBoxLayout;

struct ParametrosUgv;

namespace Ui {
class PlataformaWidget;
}

// Pestaña "Plataforma UGV": parámetros del vehículo, PID, valores calculados y figura con cotas
class PlataformaWidget : public QWidget
{
    Q_OBJECT

public:
    explicit PlataformaWidget(QWidget *parent = nullptr);
    ~PlataformaWidget() override;
    // Parámetros del UGV para el simulador y para dibujarlo a escala en el mapa
    ParametrosUgv parametrosUgv() const;
    double velocidadMaxima() const;   // m/s (Tracción y límites)

    // Saca un grupo de la pestaña para mostrarlo en otra (p. ej. los PID → pestaña Sintonización).
    // El grupo sigue siendo parte de la configuración del UGV: se guarda, se carga y vuelve a
    // "Valores por defecto" con el resto del formulario.
    QGroupBox *sacarGrupo(const QString &nombre);

private:
    void organizarEnColumnas();
    void actualizarFigura();
    void actualizarCalculados();
    void copiarPidIzquierdoADerecho();

    // Guardar / cargar: todas las casillas, por su objectName
    QJsonObject leerFormulario() const;
    void aplicarFormulario(const QJsonObject &datos);
    void guardarArchivo();
    void cargarArchivo();

    Ui::PlataformaWidget *ui;
    QList<QWidget *> raices() const;   // esta pestaña + los grupos que se mostraron en otra

    QJsonObject m_porDefecto;   // valores del formulario al arrancar
    QList<QPointer<QGroupBox>> m_externos;
    QVBoxLayout *m_colDerecha = nullptr;
};

#endif // PLATAFORMAWIDGET_H
