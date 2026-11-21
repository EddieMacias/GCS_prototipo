#ifndef PLATAFORMAWIDGET_H
#define PLATAFORMAWIDGET_H

#include <QWidget>

namespace Ui {
class PlataformaWidget;
}

class PlataformaWidget : public QWidget
{
    Q_OBJECT

public:
    explicit PlataformaWidget(QWidget *parent = nullptr);
    ~PlataformaWidget();

private:
    Ui::PlataformaWidget *ui;
};

#endif // PLATAFORMAWIDGET_H
