#include "plataformawidget.h"
#include "simuladorugv.h"
#include "ui_plataformawidget.h"

#include <QBoxLayout>
#include <QFormLayout>
#include <QScrollArea>
#include <QCheckBox>
#include <QComboBox>
#include <QGroupBox>
#include <QLabel>
#include <QDoubleSpinBox>
#include <QFile>
#include <QSaveFile>
#include <QFileDialog>
#include <QJsonDocument>
#include <QMessageBox>
#include <QSpinBox>
#include <QtMath>
#include <algorithm>

PlataformaWidget::PlataformaWidget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::PlataformaWidget)
{
    ui->setupUi(this);
    organizarEnColumnas();

    // 1) Las tres medidas exteriores → cotas de la figura
    for (QDoubleSpinBox *casilla : {ui->spnLargo, ui->spnAncho, ui->spnAlto})
        connect(casilla, &QDoubleSpinBox::valueChanged, this, &PlataformaWidget::actualizarFigura);

    // 2) Parámetros de los que dependen los valores calculados
    for (QDoubleSpinBox *casilla : {ui->spnBatalla, ui->spnAnguloMax, ui->spnRadioRueda, ui->spnReduccion, ui->spnVelMax})
        connect(casilla, &QDoubleSpinBox::valueChanged, this, &PlataformaWidget::actualizarCalculados);
    connect(ui->spnEncoderCpr, &QSpinBox::valueChanged, this, &PlataformaWidget::actualizarCalculados);

    // 3) "Usar los mismos valores en ambos motores": el PID derecho copia al izquierdo
    for (QDoubleSpinBox *casilla : {ui->spnPidLKp, ui->spnPidLKi, ui->spnPidLKd, ui->spnPidLImax, ui->spnPidLOmax})
        connect(casilla, &QDoubleSpinBox::valueChanged, this, &PlataformaWidget::copiarPidIzquierdoADerecho);
    connect(ui->chkPidIguales, &QCheckBox::toggled, this, &PlataformaWidget::copiarPidIzquierdoADerecho);

    // 4) Botones de la barra inferior
    connect(ui->btnGuardar, &QPushButton::clicked, this, &PlataformaWidget::guardarArchivo);
    connect(ui->btnCargar, &QPushButton::clicked, this, &PlataformaWidget::cargarArchivo);
    connect(ui->btnDefecto, &QPushButton::clicked, this, [this] { aplicarFormulario(m_porDefecto); });

    m_porDefecto = leerFormulario();   // recordar los valores iniciales
    actualizarFigura();
    actualizarCalculados();
    copiarPidIzquierdoADerecho();
}

PlataformaWidget::~PlataformaWidget()
{
    delete ui;
}

// Distribución en tres columnas, sin desplazamiento:
//   figura + valores calculados | dimensiones, geometría, servo | tracción, navegación, seguridad
// Los grupos se crean en el diseñador (.ui); aquí solo se colocan.
void PlataformaWidget::organizarEnColumnas()
{
    auto *colMedio = new QVBoxLayout;
    m_colDerecha = new QVBoxLayout;
    for (QGroupBox *g : {ui->grpDimensiones, ui->grpGeometria, ui->grpServo})
        colMedio->addWidget(g);
    for (QGroupBox *g : {ui->grpTraccion, ui->grpNavegacion, ui->grpSeguridad, ui->grpCalculados})
        m_colDerecha->addWidget(g);
    colMedio->addStretch();
    m_colDerecha->addStretch();

    // Primero se colocan las columnas (los grupos cambian de padre) y luego se borra
    // el área con desplazamiento que los contenía, que ya está vacía.
    ui->filaPrincipal->removeWidget(ui->scrollParametros);
    ui->filaPrincipal->addLayout(colMedio, 3);
    ui->filaPrincipal->addLayout(m_colDerecha, 3);
    ui->filaPrincipal->setStretch(0, 5);   // la figura
    delete ui->scrollParametros;
    ui->scrollParametros = nullptr;

    // Casillas de ancho fijo y etiquetas alineadas: los números no se estiran por toda la columna
    for (QGroupBox *g : {ui->grpDimensiones, ui->grpGeometria, ui->grpServo,
                         ui->grpTraccion, ui->grpNavegacion, ui->grpSeguridad}) {
        if (auto *form = qobject_cast<QFormLayout *>(g->layout())) {
            form->setFieldGrowthPolicy(QFormLayout::FieldsStayAtSizeHint);
            form->setLabelAlignment(Qt::AlignRight | Qt::AlignVCenter);
        }
        for (QAbstractSpinBox *c : g->findChildren<QAbstractSpinBox *>())
            c->setFixedWidth((std::max)(120, c->sizeHint().width()));
    }

    // Valores calculados: uno debajo de otro, en la columna derecha
    ui->filaCalculados->setDirection(QBoxLayout::TopToBottom);
}

void PlataformaWidget::actualizarFigura()
{
    ui->figuraUgv->setDimensiones(ui->spnLargo->value(), ui->spnAncho->value(), ui->spnAlto->value());
}

void PlataformaWidget::actualizarCalculados()
{
    const double batalla = ui->spnBatalla->value();                         // L (m)
    const double anguloMax = qDegreesToRadians(ui->spnAnguloMax->value());   // δmax (rad)
    const double radio = ui->spnRadioRueda->value();                         // r (m)
    const double pulsosPorVuelta = ui->spnEncoderCpr->value() * ui->spnReduccion->value();
    const double circunferencia = 2.0 * M_PI * radio;                        // m por vuelta de rueda

    const double radioGiro = batalla / std::tan(anguloMax);                  // R = L / tan(δmax)
    const double avanceMm = circunferencia / pulsosPorVuelta * 1000.0;       // mm por pulso
    const double rpmMax = ui->spnVelMax->value() / circunferencia * 60.0;    // rpm de la rueda

    ui->lblRadioGiro->setText(QString("Radio de giro mínimo: <b>%1 m</b>").arg(radioGiro, 0, 'f', 2));
    ui->lblAvancePulso->setText(QString("Avance por pulso: <b>%1 mm</b>").arg(avanceMm, 0, 'f', 4));
    ui->lblVelRueda->setText(QString("Vel. máx de rueda: <b>%1 rpm</b>").arg(rpmMax, 0, 'f', 0));
}

void PlataformaWidget::copiarPidIzquierdoADerecho()
{
    const bool iguales = ui->chkPidIguales->isChecked();
    const QList<QPair<QDoubleSpinBox *, QDoubleSpinBox *>> pares = {
        {ui->spnPidLKp, ui->spnPidRKp}, {ui->spnPidLKi, ui->spnPidRKi}, {ui->spnPidLKd, ui->spnPidRKd},
        {ui->spnPidLImax, ui->spnPidRImax}, {ui->spnPidLOmax, ui->spnPidROmax}};
    for (const auto &par : pares) {
        if (iguales)
            par.second->setValue(par.first->value());
        par.second->setEnabled(!iguales);   // si son iguales, el derecho no se edita
    }
}

// ---------- Guardar / cargar ----------

QList<QWidget *> PlataformaWidget::raices() const
{
    QList<QWidget *> r{const_cast<PlataformaWidget *>(this)};
    for (const QPointer<QGroupBox> &g : m_externos)
        if (g)
            r.append(g.data());
    return r;
}

QGroupBox *PlataformaWidget::sacarGrupo(const QString &nombre)
{
    QGroupBox *g = findChild<QGroupBox *>(nombre);
    if (!g)
        return nullptr;
    for (QBoxLayout *capa : findChildren<QBoxLayout *>()) {
        if (capa->indexOf(g) < 0)
            continue;
        capa->removeWidget(g);
        if (m_externos.isEmpty()) {   // una sola nota para todos los grupos que se van
            auto *nota = new QLabel("Los PID de propulsión y dirección se ajustan en la pestaña "
                                    "<b>Sintonización</b> y se guardan con esta configuración.", this);
            nota->setWordWrap(true);
            nota->setStyleSheet("color: gray");
            // La nota va al final de la columna derecha, antes del espacio libre
            m_colDerecha->insertWidget(m_colDerecha->count() - 1, nota);
        }
        break;
    }
    g->setParent(nullptr);   // quien lo recibe le pondrá su nuevo padre
    m_externos.append(g);
    return g;
}

QJsonObject PlataformaWidget::leerFormulario() const
{
    // Recorre TODAS las casillas de la pestaña (y de los grupos que se muestran en otra pestaña)
    // y guarda su valor con su objectName como clave.
    // Así, una casilla nueva en el diseñador se guarda sola, sin tocar este código.
    QJsonObject datos;
    for (const QWidget *raiz : raices()) {
        for (const QDoubleSpinBox *c : raiz->findChildren<QDoubleSpinBox *>())
            datos[c->objectName()] = c->value();
        for (const QSpinBox *c : raiz->findChildren<QSpinBox *>())
            datos[c->objectName()] = c->value();
        for (const QCheckBox *c : raiz->findChildren<QCheckBox *>())
            datos[c->objectName()] = c->isChecked();
        for (const QComboBox *c : raiz->findChildren<QComboBox *>())
            datos[c->objectName()] = c->currentIndex();
    }
    return datos;
}

void PlataformaWidget::aplicarFormulario(const QJsonObject &datos)
{
    for (QWidget *raiz : raices()) {
        for (QDoubleSpinBox *c : raiz->findChildren<QDoubleSpinBox *>())
            if (datos.contains(c->objectName()))
                c->setValue(datos[c->objectName()].toDouble());
        for (QSpinBox *c : raiz->findChildren<QSpinBox *>())
            if (datos.contains(c->objectName()))
                c->setValue(datos[c->objectName()].toInt());
        for (QCheckBox *c : raiz->findChildren<QCheckBox *>())
            if (datos.contains(c->objectName()))
                c->setChecked(datos[c->objectName()].toBool());
        for (QComboBox *c : raiz->findChildren<QComboBox *>())
            if (datos.contains(c->objectName()))
                c->setCurrentIndex(std::clamp(datos[c->objectName()].toInt(), 0, c->count() - 1));
    }
}

void PlataformaWidget::guardarArchivo()
{
    const QString ruta = QFileDialog::getSaveFileName(this, "Guardar configuración del UGV",
                                                      "plataforma_ugv.json", "Configuración (*.json)");
    if (ruta.isEmpty())
        return;
    // QSaveFile: o se guarda entero, o el archivo anterior queda intacto (disco lleno, pendrive...)
    QSaveFile archivo(ruta);
    const QByteArray datos = QJsonDocument(leerFormulario()).toJson(QJsonDocument::Indented);
    if (!archivo.open(QIODevice::WriteOnly) || archivo.write(datos) != datos.size() || !archivo.commit()) {
        QMessageBox::warning(this, "Error", "No se pudo guardar el archivo:\n" + archivo.errorString());
        return;
    }
}

void PlataformaWidget::cargarArchivo()
{
    const QString ruta = QFileDialog::getOpenFileName(this, "Cargar configuración del UGV",
                                                      QString(), "Configuración (*.json)");
    if (ruta.isEmpty())
        return;
    QFile archivo(ruta);
    if (!archivo.open(QIODevice::ReadOnly)) {
        QMessageBox::warning(this, "Error", "No se pudo abrir el archivo:\n" + archivo.errorString());
        return;
    }
    const QJsonDocument doc = QJsonDocument::fromJson(archivo.readAll());
    if (!doc.isObject()) {
        QMessageBox::warning(this, "Error", "El archivo no es una configuración válida de GRIFO.");
        return;
    }
    aplicarFormulario(doc.object());
}

ParametrosUgv PlataformaWidget::parametrosUgv() const
{
    // Se leen de los widgets del formulario (ui->), no buscándolos por nombre
    ParametrosUgv p;
    p.largo = ui->spnLargo->value() / 1000.0;   // mm → m
    p.ancho = ui->spnAncho->value() / 1000.0;
    p.batalla = ui->spnBatalla->value();
    p.via = ui->spnVia->value();
    p.anguloMax = ui->spnAnguloMax->value();
    p.velServo = ui->spnVelServo->value();
    p.acelMax = ui->spnAcelMax->value();
    p.frenadoMax = ui->spnFrenadoMax->value();
    p.velCrucero = ui->spnVelCrucero->value();
    p.radioWp = ui->spnRadioWp->value();
    p.lookahead = ui->spnLookahead->value();
    return p;
}

double PlataformaWidget::velocidadMaxima() const
{
    return ui->spnVelMax->value();
}
