#include "plataformawidget.h"
#include "ui_plataformawidget.h"

PlataformaWidget::PlataformaWidget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::PlataformaWidget)
{
    ui->setupUi(this);
}

PlataformaWidget::~PlataformaWidget()
{
    delete ui;
}
