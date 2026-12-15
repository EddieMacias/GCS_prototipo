#include "plataformauavwidget.h"
#include "tema.h"
#include "figuraquadwidget.h"
#include "formulariojson.h"
#include "ui_plataformauavwidget.h"

#include <QFormLayout>
#include <QGroupBox>
#include <QLabel>
#include <QPushButton>
#include <QScrollArea>
#include <QtMath>

PlataformaUavWidget::PlataformaUavWidget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::PlataformaUavWidget)
{
    ui->setupUi(this);
    organizarEnColumnas();

    // "Pitch igual a Roll": en un quad simétrico los dos ejes suelen usar los mismos valores
    for (QDoubleSpinBox *casilla : {ui->spnRateRollKp, ui->spnRateRollKi, ui->spnRateRollKd, ui->spnAnguloRollKp})
        connect(casilla, &QDoubleSpinBox::valueChanged, this, &PlataformaUavWidget::copiarRollAPitch);
    connect(ui->chkPitchIgualRoll, &QCheckBox::toggled, this, &PlataformaUavWidget::copiarRollAPitch);

    // La figura y los valores calculados siguen al formulario
    for (QDoubleSpinBox *casilla : {ui->spnMasaUav, ui->spnDistMotores, ui->spnHelice, ui->spnEmpujeMax}) {
        connect(casilla, &QDoubleSpinBox::valueChanged, this, &PlataformaUavWidget::actualizarFigura);
        connect(casilla, &QDoubleSpinBox::valueChanged, this, &PlataformaUavWidget::actualizarCalculados);
    }
    connect(ui->cmbConfigUav, &QComboBox::currentIndexChanged, this, &PlataformaUavWidget::actualizarFigura);

    copiarRollAPitch();
    actualizarFigura();
    actualizarCalculados();
}

PlataformaUavWidget::~PlataformaUavWidget()
{
    delete ui;
}

// Tres columnas, sin desplazamiento (igual que Plataforma UGV):
//   figura a escala | geometría, motores y límites de vuelo | seguridad y valores calculados
void PlataformaUavWidget::organizarEnColumnas()
{
    // Columna izquierda: la figura dibujada ocupa el sitio del texto "Figura del quadcopter (pendiente)"
    m_figura = new FiguraQuadWidget(this);
    ui->colFiguraUav->replaceWidget(ui->lblFiguraUav, m_figura);
    delete ui->lblFiguraUav;
    ui->lblFiguraUav = nullptr;

    auto *colMedio = new QVBoxLayout;
    m_colDerecha = new QVBoxLayout;
    for (QGroupBox *g : {ui->grpGeometriaUav, ui->grpMotoresUav, ui->grpLimitesUav})
        colMedio->addWidget(g);

    // Valores calculados (nuevo)
    auto *grpCalculados = new QGroupBox("Valores calculados", this);
    grpCalculados->setObjectName("grpCalculadosUav");
    auto *capaCalc = new QVBoxLayout(grpCalculados);
    m_lblEmpujePeso = new QLabel(grpCalculados);
    m_lblGasHover = new QLabel(grpCalculados);
    m_lblSeparacion = new QLabel(grpCalculados);
    for (QLabel *l : {m_lblEmpujePeso, m_lblGasHover, m_lblSeparacion})
        capaCalc->addWidget(l);

    for (QGroupBox *g : {ui->grpSeguridadUav, grpCalculados})
        m_colDerecha->addWidget(g);
    // La nota "valores de ejemplo" pasa de la barra inferior a la columna derecha
    ui->barraUav->removeWidget(ui->lblNotaUav);
    ui->lblNotaUav->setWordWrap(true);
    m_colDerecha->addWidget(ui->lblNotaUav);
    colMedio->addStretch();
    m_colDerecha->addStretch();

    // Primero se colocan las columnas (los grupos cambian de padre) y luego se borra el área vacía
    ui->filaUav->removeWidget(ui->scrollParametrosUav);
    ui->filaUav->addLayout(colMedio, 3);
    ui->filaUav->addLayout(m_colDerecha, 3);
    ui->filaUav->setStretch(0, 5);   // la figura
    delete ui->scrollParametrosUav;
    ui->scrollParametrosUav = nullptr;

    // Casillas de ancho fijo y etiquetas alineadas
    for (QGroupBox *g : {ui->grpGeometriaUav, ui->grpMotoresUav, ui->grpLimitesUav, ui->grpSeguridadUav}) {
        if (auto *form = qobject_cast<QFormLayout *>(g->layout())) {
            form->setFieldGrowthPolicy(QFormLayout::FieldsStayAtSizeHint);
            form->setLabelAlignment(Qt::AlignRight | Qt::AlignVCenter);
        }
        for (QAbstractSpinBox *c : g->findChildren<QAbstractSpinBox *>())
            c->setFixedWidth((std::max)(120, c->sizeHint().width()));
        for (QComboBox *c : g->findChildren<QComboBox *>())
            c->setFixedWidth((std::max)(120, c->sizeHint().width()));
    }

    // Barra inferior: Cargar… y Guardar… (antes no hacían nada) y Valores por defecto
    auto *btnDefecto = new QPushButton("Valores por defecto", this);
    ui->barraUav->insertWidget(ui->barraUav->indexOf(ui->btnGuardarUav) + 1, btnDefecto);
    connect(ui->btnGuardarUav, &QPushButton::clicked, this, [this] {
        FormularioJson::guardarConDialogo(this, "Guardar configuración del cuadricóptero", "plataforma_quad.json",
                                          leerFormulario());
    });
    connect(ui->btnCargarUav, &QPushButton::clicked, this, [this] {
        QJsonObject datos;
        if (FormularioJson::cargarConDialogo(this, "Cargar configuración del cuadricóptero", datos))
            aplicarFormulario(datos);
    });
    connect(btnDefecto, &QPushButton::clicked, this, [this] { aplicarFormulario(m_porDefecto); });
    m_porDefecto = FormularioJson::leer({this});   // valores iniciales (los PID aún están en esta pestaña)
}

QGroupBox *PlataformaUavWidget::sacarGrupo(const QString &nombre)
{
    QGroupBox *g = findChild<QGroupBox *>(nombre);
    if (!g)
        return nullptr;
    for (QBoxLayout *capa : findChildren<QBoxLayout *>())
        if (capa->indexOf(g) >= 0) {
            capa->removeWidget(g);
            break;
        }
    if (m_externos.isEmpty()) {
        auto *nota = new QLabel("Los PID de actitud se ajustan en la pestaña <b>Sintonización</b> "
                                "y se guardan con esta configuración.", this);
        nota->setWordWrap(true);
        nota->setStyleSheet("color: " + Tema::hex(Tema::TextoSec));
        m_colDerecha->insertWidget(m_colDerecha->count() - 1, nota);
    }
    g->setParent(nullptr);   // quien lo recibe le pondrá su nuevo padre
    m_externos.append(g);
    return g;
}

QList<QWidget *> PlataformaUavWidget::raices() const
{
    QList<QWidget *> r{const_cast<PlataformaUavWidget *>(this)};
    for (const QPointer<QGroupBox> &g : m_externos)
        if (g)
            r.append(g.data());
    return r;
}

QJsonObject PlataformaUavWidget::leerFormulario() const
{
    return FormularioJson::leer(raices());
}

void PlataformaUavWidget::aplicarFormulario(const QJsonObject &datos)
{
    FormularioJson::aplicar(raices(), datos);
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

void PlataformaUavWidget::actualizarFigura()
{
    m_figura->setGeometria(ui->spnDistMotores->value(), ui->spnHelice->value(),
                           ui->cmbConfigUav->currentIndex() == 0, ui->spnMasaUav->value());
}

void PlataformaUavWidget::actualizarCalculados()
{
    const double masaG = ui->spnMasaUav->value() * 1000.0;
    const double empujeTotal = 4.0 * ui->spnEmpujeMax->value();   // g
    const double relacion = empujeTotal / masaG;
    // Gas para mantenerse en el aire: aproximación lineal empuje ∝ gas
    const double gasHover = 100.0 * masaG / empujeTotal;
    // Distancia entre puntas de hélices vecinas (motores a 90°): R·√2 − diámetro
    const double separacion = ui->spnDistMotores->value() / 2.0 * M_SQRT2 - ui->spnHelice->value() * 25.4;

    // Colores de estado: verde normal, ámbar precaución, rojo crítico
    auto color = [](int nivel) { return QString(nivel == 0 ? Tema::hex(Tema::Ok) : nivel == 1 ? Tema::hex(Tema::Precaucion) : Tema::hex(Tema::Error)); };
    const int nRel = relacion >= 2.0 ? 0 : relacion >= 1.5 ? 1 : 2;
    const int nSep = separacion >= 10.0 ? 0 : separacion >= 0.0 ? 1 : 2;
    m_lblEmpujePeso->setText(QString("Relación empuje/peso: <b style='color:%1'>%2 : 1</b> (recomendado ≥ 2)")
                                 .arg(color(nRel)).arg(relacion, 0, 'f', 1));
    m_lblGasHover->setText(QString("Gas en vuelo estacionario: <b>≈ %1 %</b>").arg(gasHover, 0, 'f', 0));
    m_lblSeparacion->setText(QString("Separación entre hélices: <b style='color:%1'>%2 mm</b>")
                                 .arg(color(nSep)).arg(separacion, 0, 'f', 0));
}
