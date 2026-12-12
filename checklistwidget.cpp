#include "checklistwidget.h"

#include "checklistmision.h"
#include "saludsistema.h"
#include "semaforowidget.h"

#include <QCheckBox>
#include <QDateTime>
#include <QDoubleSpinBox>
#include <QEvent>
#include <QGridLayout>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QLabel>
#include <QMessageBox>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QSpinBox>
#include <QVBoxLayout>
#include <functional>
#include <utility>

namespace {
// Verificaciones que solo puede hacer una persona. Cámbialas a tu procedimiento.
QStringList verificacionesOperador(int vehiculo)
{
    if (vehiculo == SaludSistema::Quadcopter)
        return {"Zona despejada y espacio aéreo autorizado",
                "Hélices sin daños, apretadas y en el motor correcto",
                "Batería cargada, asegurada y con conector firme",
                "Brújula calibrada en este sitio",
                "Failsafe de pérdida de enlace y de radio configurado",
                "Piloto de seguridad con la radio, listo para tomar el control"};
    return {"Zona de operación despejada de personas",
            "Ruedas, dirección y fijaciones revisadas",
            "Batería cargada, asegurada y con conector firme",
            "Parada de emergencia probada",
            "Piloto de seguridad con la radio Futaba, listo para tomar el control"};
}

// Hace que un clic en un QLabel ejecute una acción (para que el texto de una casilla
// que ocupa varias líneas también marque la casilla al pulsarlo).
// No necesita Q_OBJECT: eventFilter es una función virtual normal.
class FiltroClic : public QObject
{
public:
    FiltroClic(QObject *padre, std::function<void()> accion) : QObject(padre), m_accion(std::move(accion)) {}

protected:
    bool eventFilter(QObject *, QEvent *e) override
    {
        if (e->type() == QEvent::MouseButtonRelease) {
            m_accion();
            return true;
        }
        return false;
    }

private:
    std::function<void()> m_accion;
};
}

ChecklistWidget::ChecklistWidget(SaludSistema *salud, ChecklistMision *checklist, QWidget *parent)
    : QWidget(parent), m_salud(salud), m_checklist(checklist)
{
    auto *raiz = new QVBoxLayout(this);

    // --- 1) Lo verifica el sistema: una fila por punto (semáforo · título · detalle) ---------
    auto *grupoAuto = new QGroupBox("Lo verifica el sistema", this);
    auto *capaAuto = new QVBoxLayout(grupoAuto);
    auto *rejilla = new QGridLayout;
    rejilla->setVerticalSpacing(4);
    for (int p = 0; p < ChecklistMision::NumPuntos; ++p) {
        auto *led = new SemaforoWidget(18, grupoAuto);
        auto *titulo = new QLabel("<b>" + checklist->estado(p).titulo + "</b>", grupoAuto);
        auto *detalle = new QLabel(grupoAuto);
        detalle->setStyleSheet("color: gray");
        detalle->setWordWrap(true);
        rejilla->addWidget(led, p, 0, Qt::AlignTop);
        rejilla->addWidget(titulo, p, 1, Qt::AlignTop);
        rejilla->addWidget(detalle, p, 2, Qt::AlignTop);
        m_leds.append(led);
        m_detalles.append(detalle);
    }
    rejilla->setColumnStretch(2, 1);
    capaAuto->addLayout(rejilla);

    // Botones de envío: cada bloque solo cuenta cuando el vehículo devuelve el ECO
    auto *filaEnvio = new QHBoxLayout;
    filaEnvio->addWidget(new QLabel("<b>Enviar al vehículo:</b>", grupoAuto));
    for (int e = 0; e < ChecklistMision::NumEnvios; ++e) {
        auto *b = new QPushButton(ChecklistMision::nombreEnvio(e), grupoAuto);
        connect(b, &QPushButton::clicked, checklist, [checklist, e] { checklist->solicitarEnvio(e); });
        filaEnvio->addWidget(b);
        m_btnEnvio.append(b);
    }
    auto *btnTodo = new QPushButton("Enviar todo", grupoAuto);
    btnTodo->setStyleSheet("font-weight:bold");
    connect(btnTodo, &QPushButton::clicked, checklist, [checklist] {
        for (int e = 0; e < ChecklistMision::NumEnvios; ++e)
            checklist->solicitarEnvio(e);
    });
    filaEnvio->addWidget(btnTodo);
    filaEnvio->addStretch();
    capaAuto->addLayout(filaEnvio);

    // Umbrales de GPS y batería
    auto *filaUmbral = new QHBoxLayout;
    auto *spnSat = new QSpinBox(grupoAuto);
    spnSat->setRange(4, 30);
    spnSat->setValue(checklist->minSatelites());
    auto *spnVolt = new QDoubleSpinBox(grupoAuto);
    spnVolt->setRange(3.0, 60.0);
    spnVolt->setDecimals(1);
    spnVolt->setSingleStep(0.1);
    spnVolt->setSuffix(" V");
    spnVolt->setValue(checklist->minVoltaje());
    filaUmbral->addWidget(new QLabel("Mín. satélites:", grupoAuto));
    filaUmbral->addWidget(spnSat);
    filaUmbral->addSpacing(12);
    filaUmbral->addWidget(new QLabel("Batería mínima:", grupoAuto));
    filaUmbral->addWidget(spnVolt);
    filaUmbral->addSpacing(12);
    auto *chkRtk = new QCheckBox("Exigir RTK fixed (cuando haya base RTK)", grupoAuto);
    chkRtk->setChecked(checklist->exigirRtkFixed());
    chkRtk->setToolTip("Reservado: con la base ZED-F9P y un receptor RTK en el vehículo, "
                       "exige precisión centimétrica (RTK fixed) para iniciar la misión");
    filaUmbral->addWidget(chkRtk);
    filaUmbral->addStretch();
    capaAuto->addLayout(filaUmbral);
    raiz->addWidget(grupoAuto);

    // --- 2) Lo verifica el operador + botón de inicio -------------------------------------
    auto *filaMedio = new QHBoxLayout;
    m_grupoManual = new QGroupBox("Lo verifica el operador", this);
    new QVBoxLayout(m_grupoManual);
    filaMedio->addWidget(m_grupoManual, 3);

    auto *colInicio = new QVBoxLayout;
    m_btnIniciar = new QPushButton("▶  Iniciar misión automática", this);
    m_btnIniciar->setMinimumHeight(48);
    m_btnIniciar->setStyleSheet("QPushButton { font-size:15px; font-weight:bold; }"
                                "QPushButton:enabled { background:#1a8f3a; color:white; }");
    m_lblFaltan = new QLabel(this);
    m_lblFaltan->setWordWrap(true);
    colInicio->addWidget(m_btnIniciar);
    colInicio->addWidget(m_lblFaltan);
    colInicio->addStretch();
    filaMedio->addLayout(colInicio, 2);
    raiz->addLayout(filaMedio);

    // --- 3) Eventos del checklist ----------------------------------------------------------
    auto *grupoReg = new QGroupBox("Eventos del checklist (envíos, ecos, ganancias)", this);
    auto *capaReg = new QVBoxLayout(grupoReg);
    m_registro = new QPlainTextEdit(grupoReg);
    m_registro->setReadOnly(true);
    m_registro->setMaximumBlockCount(500);
    m_registro->setMinimumHeight(60);
    m_registro->setMaximumHeight(120);   // ~6 líneas: que toda la pestaña quepa en la ventana
    capaReg->addWidget(m_registro);
    raiz->addWidget(grupoReg);
    raiz->addStretch(1);

    // --- Conexiones ------------------------------------------------------------------------
    connect(spnSat, &QSpinBox::valueChanged, checklist, &ChecklistMision::setMinSatelites);
    connect(spnVolt, &QDoubleSpinBox::valueChanged, checklist, &ChecklistMision::setMinVoltaje);
    connect(chkRtk, &QCheckBox::toggled, checklist, &ChecklistMision::setExigirRtkFixed);
    connect(m_btnIniciar, &QPushButton::clicked, this, &ChecklistWidget::iniciarMision);
    connect(checklist, &ChecklistMision::evento, this, &ChecklistWidget::registrar);
    connect(checklist, &ChecklistMision::cambiado, this, &ChecklistWidget::refrescar);
    // Otro vehículo: otras verificaciones del operador
    connect(salud, &SaludSistema::sensoresCambiados, this, &ChecklistWidget::construirManuales);

    construirManuales();
    refrescar();
}

void ChecklistWidget::construirManuales()
{
    delete m_cajaManuales;
    m_manuales.clear();
    m_cajaManuales = new QWidget(m_grupoManual);
    m_grupoManual->layout()->addWidget(m_cajaManuales);
    auto *capa = new QVBoxLayout(m_cajaManuales);
    capa->setContentsMargins(0, 0, 0, 0);
    for (const QString &texto : verificacionesOperador(m_salud->vehiculo())) {
        // Casilla + texto aparte, para que un texto largo pueda ocupar dos líneas
        auto *fila = new QHBoxLayout;
        auto *chk = new QCheckBox(m_cajaManuales);
        auto *etiqueta = new QLabel(texto, m_cajaManuales);
        etiqueta->setWordWrap(true);
        etiqueta->setCursor(Qt::PointingHandCursor);
        etiqueta->installEventFilter(new FiltroClic(etiqueta, [chk] { chk->toggle(); }));
        fila->addWidget(chk, 0, Qt::AlignTop);
        fila->addWidget(etiqueta, 1);
        capa->addLayout(fila);
        connect(chk, &QCheckBox::toggled, this, &ChecklistWidget::refrescar);
        m_manuales.append(chk);
    }
    refrescar();
}

void ChecklistWidget::refrescar()
{
    QStringList faltan;
    for (int p = 0; p < ChecklistMision::NumPuntos; ++p) {
        const auto &e = m_checklist->estado(p);
        m_leds[p]->setVerde(e.ok);
        m_detalles[p]->setText(e.detalle);
        if (!e.ok)
            faltan << e.titulo;
    }
    int manualesPendientes = 0;
    for (const QCheckBox *c : m_manuales)
        manualesPendientes += c->isChecked() ? 0 : 1;
    if (manualesPendientes > 0)
        faltan << QString("%1 verificación(es) del operador").arg(manualesPendientes);

    for (int e = 0; e < m_btnEnvio.size(); ++e)
        m_btnEnvio[e]->setEnabled(!m_checklist->enviando(e));
    m_btnIniciar->setEnabled(faltan.isEmpty());
    m_lblFaltan->setText(faltan.isEmpty() ? "<span style='color:#1a8f3a'><b>Todo verificado. Listo para iniciar.</b></span>"
                                          : "<span style='color:#c62828'><b>Falta:</b> " + faltan.join(" · ") + "</span>");
}

void ChecklistWidget::iniciarMision()
{
    if (!m_btnIniciar->isEnabled())
        return;
    const auto r = QMessageBox::question(this, "Iniciar misión automática",
                                         "El checklist está completo.\n\n¿Iniciar la misión en modo AUTOMÁTICO?\n"
                                         "El piloto de seguridad debe estar listo para tomar el control.");
    if (r != QMessageBox::Yes)
        return;
    registrar("▶ Orden enviada: iniciar misión automática");
    emit iniciarMisionSolicitada();
    // Para la próxima misión, el operador vuelve a verificar todo
    for (QCheckBox *c : m_manuales)
        c->setChecked(false);
}

void ChecklistWidget::registrar(const QString &texto)
{
    m_registro->appendPlainText(QDateTime::currentDateTime().toString("HH:mm:ss  ") + texto);
}
