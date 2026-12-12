#include "camarawidget.h"
#include "ui_camarawidget.h"

CamaraWidget::CamaraWidget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::CamaraWidget)
{
    ui->setupUi(this);
}

CamaraWidget::~CamaraWidget()
{
    delete ui;
}
