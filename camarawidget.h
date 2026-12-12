#ifndef CAMARAWIDGET_H
#define CAMARAWIDGET_H

#include <QWidget>

namespace Ui {
class CamaraWidget;
}

// Pestaña "Cámara": video de la RPi Camera (por Wi-Fi). Por ahora solo la interfaz.
class CamaraWidget : public QWidget
{
    Q_OBJECT

public:
    explicit CamaraWidget(QWidget *parent = nullptr);
    ~CamaraWidget() override;

private:
    Ui::CamaraWidget *ui;
};

#endif // CAMARAWIDGET_H
