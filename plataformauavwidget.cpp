#include "plataformauavwidget.h"
#include "ui_plataformauavwidget.h"

PlataformaUavWidget::PlataformaUavWidget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::PlataformaUavWidget)
{
    ui->setupUi(this);

    // "Pitch igual a Roll": en un quad simétrico los dos ejes suelen usar los mismos valores
    for (QDoubleSpinBox *casilla : {ui->spnRateRollKp, ui->spnRateRollKi, ui->spnRateRollKd, ui->spnAnguloRollKp})
        connect(casilla, &QDoubleSpinBox::valueChanged, this, &PlataformaUavWidget::copiarRollAPitch);
    connect(ui->chkPitchIgualRoll, &QCheckBox::toggled, this, &PlataformaUavWidget::copiarRollAPitch);
    copiarRollAPitch();
}

PlataformaUavWidget::~PlataformaUavWidget()
{
    delete ui;
}

void PlataformaUavWidget::copiarRollAPitch()
{
    const bool iguales = ui->chkPitchIgualRoll->isChecked();
    const QList<QPair<QDoubleSpinBox *, QDoubleSpinBox *>> pares = {
        {ui->spnRateRollKp, ui->spnRatePitchKp}, {ui->spnRateRollKi, ui->spnRatePitchKi},
        {ui->spnRateRollKd, ui->spnRatePitchKd}, {ui->spnAnguloRollKp, ui->spnAnguloPitchKp}};
    for (const auto &par : pares) {
        if (iguales)
            par.second->setValue(par.first->value());
        par.second->setEnabled(!iguales);   // si son iguales, pitch no se edita
    }
}
