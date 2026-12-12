#ifndef PLATAFORMAUAVWIDGET_H
#define PLATAFORMAUAVWIDGET_H

#include <QWidget>

namespace Ui {
class PlataformaUavWidget;
}

// Pestaña "Plataforma Quadcopter": parámetros del dron (misma distribución que la del UGV)
class PlataformaUavWidget : public QWidget
{
    Q_OBJECT

public:
    explicit PlataformaUavWidget(QWidget *parent = nullptr);
    ~PlataformaUavWidget() override;

private:
    void copiarRollAPitch();

    Ui::PlataformaUavWidget *ui;
};

#endif // PLATAFORMAUAVWIDGET_H
