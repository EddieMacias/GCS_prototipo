#ifndef PLATAFORMAUAVWIDGET_H
#define PLATAFORMAUAVWIDGET_H

#include <QJsonObject>
#include <QList>
#include <QPointer>
#include <QWidget>

class FiguraQuadWidget;
class QGroupBox;
class QLabel;
class QVBoxLayout;

namespace Ui {
class PlataformaUavWidget;
}

// Pestaña "Plataforma Quadcopter": parámetros del dron (misma distribución que la del UGV):
// figura a escala | geometría, motores y límites de vuelo | seguridad y valores calculados
class PlataformaUavWidget : public QWidget
{
    Q_OBJECT

public:
    explicit PlataformaUavWidget(QWidget *parent = nullptr);
    ~PlataformaUavWidget() override;

    // Saca un grupo para mostrarlo en otra pestaña (los PID → Sintonización).
    // Sigue siendo parte de la configuración: se guarda, se carga y vuelve a los valores por defecto.
    QGroupBox *sacarGrupo(const QString &nombre);

private:
    void organizarEnColumnas();
    void copiarRollAPitch();
    void actualizarFigura();
    void actualizarCalculados();

    QList<QWidget *> raices() const;   // esta pestaña + los grupos que se muestran en otra
    QJsonObject leerFormulario() const;
    void aplicarFormulario(const QJsonObject &datos);

    Ui::PlataformaUavWidget *ui;
    FiguraQuadWidget *m_figura = nullptr;
    QVBoxLayout *m_colDerecha = nullptr;
    QLabel *m_lblEmpujePeso = nullptr;
    QLabel *m_lblGasHover = nullptr;
    QLabel *m_lblSeparacion = nullptr;
    QJsonObject m_porDefecto;
    QList<QPointer<QGroupBox>> m_externos;
};

#endif // PLATAFORMAUAVWIDGET_H
