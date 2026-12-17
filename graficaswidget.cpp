#include "graficaswidget.h"
#include "ui_graficaswidget.h"

#include <QLabel>
#include <QRandomGenerator>
#include <QtMath>
#include <algorithm>
#include <cmath>

namespace {
// Parámetros del UGV simulado (los mismos de la pestaña Plataforma UGV)
constexpr double kBatalla = 0.35;      // m
constexpr double kVia = 0.30;          // m
constexpr double kDeltaMax = 30.0;     // °
constexpr double kVelServo = 180.0;    // °/s
constexpr double kVCrucero = 1.5;      // m/s
constexpr double kTauMotor = 0.4;      // s, respuesta de la velocidad
constexpr double kRadioWp = 1.0;       // m
constexpr double kDt = 0.05;           // s (20 Hz)

double ruido(double amplitud)
{
    return (QRandomGenerator::global()->generateDouble() - 0.5) * 2.0 * amplitud;
}
double envolver180(double grados)   // llevar a (−180, 180]
{
    while (grados > 180.0) grados -= 360.0;
    while (grados <= -180.0) grados += 360.0;
    return grados;
}
}

GraficasWidget::GraficasWidget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::GraficasWidget)
{
    ui->setupUi(this);
    configurarScopes();

    const QList<ScopeWidget *> scopes = findChildren<ScopeWidget *>();

    // Rejilla más compacta: las gráficas casi pegadas
    ui->rejillaScopes->setSpacing(4);
    ui->layoutGraficas->setSpacing(4);

    // Doble clic sobre una gráfica: ocupa toda la pestaña; otro doble clic, vuelven todas
    for (ScopeWidget *s : scopes) {
        s->setToolTip("Doble clic para ampliar esta gráfica (y otra vez para ver todas)");
        connect(s, &ScopeWidget::dobleClic, this, [scopes, s] {
            const bool ampliar = std::any_of(scopes.begin(), scopes.end(),
                                             [](ScopeWidget *o) { return o->isVisible(); }) &&
                                 std::count_if(scopes.begin(), scopes.end(),
                                               [](ScopeWidget *o) { return o->isVisible(); }) > 1;
            for (ScopeWidget *o : scopes) {
                o->setVisible(!ampliar || o == s);
                o->setAmpliado(ampliar && o == s);
            }
        });
    }

    // Aviso de datos simulados (ámbar = precaución): que no se confundan con telemetría real
    m_lblDemo = new QLabel("● DATOS SIMULADOS", this);
    m_lblDemo->setStyleSheet("QLabel { color: #E9B44C; font-weight: bold; }");
    m_lblDemo->setToolTip("Las gráficas muestran el UGV simulado del modo demostración, no el vehículo");
    ui->barraGraficas->insertWidget(ui->barraGraficas->indexOf(ui->chkDemo), m_lblDemo);

    connect(ui->cmbVentana, &QComboBox::currentIndexChanged, this, [scopes](int i) {
        const double segundos[] = {10, 30, 60, 120};
        for (ScopeWidget *s : scopes)
            s->setVentana(segundos[i]);
    });
    connect(ui->btnPausar, &QPushButton::toggled, this, [this, scopes](bool pausado) {
        ui->btnPausar->setText(pausado ? "Continuar" : "Pausar");
        for (ScopeWidget *s : scopes)
            s->setPausado(pausado);
    });
    connect(ui->btnLimpiar, &QPushButton::clicked, this, [this, scopes] {
        for (ScopeWidget *s : scopes)
            s->limpiar();
        reiniciarDemostracion();
    });
    connect(ui->chkDemo, &QCheckBox::toggled, this, [this](bool activo) {
        if (activo) m_timerDemo.start();
        else m_timerDemo.stop();
        m_lblDemo->setVisible(activo);
    });

    connect(&m_timerDemo, &QTimer::timeout, this, &GraficasWidget::pasoDemostracion);
    m_timerDemo.setInterval(int(kDt * 1000));
    reiniciarDemostracion();
    m_timerDemo.start();
}

GraficasWidget::~GraficasWidget()
{
    delete ui;
}

void GraficasWidget::configurarScopes()
{
    // Referencias en línea discontinua, valores reales en línea continua (como en Simulink)
    const QColor amarillo(255, 210, 0), cian(0, 200, 255), magenta(255, 90, 200), verde(80, 220, 120);

    // Alto mínimo de cada eje: con la señal estable, el ruido no parece una oscilación
    ui->scopeVelocidad->setSpanMinimo(0.5);
    ui->scopeRumbo->setSpanMinimo(10.0);
    ui->scopeRuedas->setSpanMinimo(0.5);
    ui->scopeXte->setSpanMinimo(1.0);
    ui->scopeDistancia->setSpanMinimo(2.0);

    ui->scopeVelocidad->setTitulo("Velocidad lineal", "m/s");
    m_sVRef = ui->scopeVelocidad->agregarSerie("Referencia", amarillo, true);
    m_sV = ui->scopeVelocidad->agregarSerie("Real", cian);

    ui->scopeRumbo->setTitulo("Rumbo", "°");
    m_sPsiRef = ui->scopeRumbo->agregarSerie("Referencia", amarillo, true);
    m_sPsi = ui->scopeRumbo->agregarSerie("Real", cian);

    ui->scopeDireccion->setTitulo("Ángulo de dirección", "°");
    m_sDeltaRef = ui->scopeDireccion->agregarSerie("Referencia", amarillo, true);
    m_sDelta = ui->scopeDireccion->agregarSerie("Servo", cian);
    ui->scopeDireccion->setRangoY(-35, 35);

    ui->scopeRuedas->setTitulo("Velocidad de las ruedas", "m/s");
    m_sVlRef = ui->scopeRuedas->agregarSerie("Izq ref", amarillo, true);
    m_sVl = ui->scopeRuedas->agregarSerie("Izq", cian);
    m_sVrRef = ui->scopeRuedas->agregarSerie("Der ref", magenta, true);
    m_sVr = ui->scopeRuedas->agregarSerie("Der", verde);

    ui->scopeXte->setTitulo("Error transversal a la ruta", "m");
    m_sXte = ui->scopeXte->agregarSerie("XTE", magenta);

    ui->scopeDistancia->setTitulo("Distancia al waypoint", "m");
    m_sDist = ui->scopeDistancia->agregarSerie("Distancia", verde);
}

void GraficasWidget::nuevaMuestra(const MuestraControl &m)
{
    ui->scopeVelocidad->agregarMuestra(m_sVRef, m.t, m.vRef);
    ui->scopeVelocidad->agregarMuestra(m_sV, m.t, m.v);
    ui->scopeRumbo->agregarMuestra(m_sPsiRef, m.t, m.psiRef);
    ui->scopeRumbo->agregarMuestra(m_sPsi, m.t, m.psi);
    ui->scopeDireccion->agregarMuestra(m_sDeltaRef, m.t, m.deltaRef);
    ui->scopeDireccion->agregarMuestra(m_sDelta, m.t, m.delta);
    ui->scopeRuedas->agregarMuestra(m_sVlRef, m.t, m.vlRef);
    ui->scopeRuedas->agregarMuestra(m_sVl, m.t, m.vl);
    ui->scopeRuedas->agregarMuestra(m_sVrRef, m.t, m.vrRef);
    ui->scopeRuedas->agregarMuestra(m_sVr, m.t, m.vr);
    ui->scopeXte->agregarMuestra(m_sXte, m.t, m.xte);
    ui->scopeDistancia->agregarMuestra(m_sDist, m.t, m.distanciaWp);

    ui->lblWaypointActual->setText(QString("<b>Waypoint:</b> %1 de %2").arg(m.waypoint).arg(m.totalWaypoints));
    ui->lblDistanciaWp->setText(QString("<b>Distancia al waypoint:</b> %1 m").arg(m.distanciaWp, 0, 'f', 1));
    ui->lblXte->setText(QString("<b>Error transversal:</b> %1 m").arg(m.xte, 0, 'f', 2));
}

// ---------- Modo demostración: un UGV Ackermann simulado recorre una ruta ----------

void GraficasWidget::reiniciarDemostracion()
{
    m_demo = Demo();
    m_demo.ruta = {{0, 0}, {20, 0}, {20, 15}, {5, 25}, {-5, 10}, {0, 0}};   // waypoints en NED (m)
    m_demo.objetivo = 1;
}

void GraficasWidget::pasoDemostracion()
{
    Demo &d = m_demo;
    const QPointF anterior = d.ruta[d.objetivo - 1];
    const QPointF objetivo = d.ruta[d.objetivo];

    // 1) Guiado: rumbo hacia el waypoint y distancia
    const double dN = objetivo.x() - d.n, dE = objetivo.y() - d.e;
    const double distancia = std::hypot(dN, dE);
    if (distancia < kRadioWp) {                          // waypoint alcanzado → el siguiente
        d.objetivo = d.objetivo + 1 < d.ruta.size() ? d.objetivo + 1 : 1;
        return;
    }
    const double rumboWp = qRadiansToDegrees(std::atan2(dE, dN));
    const double psiRef = d.psi + envolver180(rumboWp - d.psi);   // sin saltos de 360°
    const double vRef = (std::min)(kVCrucero, 0.4 * distancia + 0.3); // frena al acercarse

    // Error transversal: distancia con signo a la recta anterior → objetivo
    const double sN = objetivo.x() - anterior.x(), sE = objetivo.y() - anterior.y();
    const double largo = (std::max)(std::hypot(sN, sE), 1e-6);
    const double xte = ((d.n - anterior.x()) * sE - (d.e - anterior.y()) * sN) / largo;

    // 2) Control: dirección proporcional al error de rumbo, limitada por el servo
    const double deltaRef = std::clamp(1.2 * (psiRef - d.psi), -kDeltaMax, kDeltaMax);
    const double paso = kVelServo * kDt;
    d.delta += std::clamp(deltaRef - d.delta, -paso, paso);      // el servo tarda en girar
    d.v += (vRef - d.v) * kDt / kTauMotor;                        // los motores tardan en acelerar

    // 3) Modelo Ackermann (bicicleta)
    const double psiRad = qDegreesToRadians(d.psi);
    d.n += d.v * std::cos(psiRad) * kDt;
    d.e += d.v * std::sin(psiRad) * kDt;
    const double tanDelta = std::tan(qDegreesToRadians(d.delta));
    d.psi += qRadiansToDegrees(d.v / kBatalla * tanDelta) * kDt;
    d.t += kDt;

    // 4) Diferencial electrónico: cada rueda trasera según la curvatura
    const double k = kVia * tanDelta / (2.0 * kBatalla);
    const double kRef = kVia * std::tan(qDegreesToRadians(deltaRef)) / (2.0 * kBatalla);

    MuestraControl m;
    m.t = d.t;
    m.vRef = vRef;
    m.v = d.v + ruido(0.03);
    m.psiRef = psiRef;
    m.psi = d.psi + ruido(0.5);
    m.deltaRef = deltaRef;
    m.delta = d.delta + ruido(0.3);
    m.vlRef = vRef * (1.0 - kRef);
    m.vl = d.v * (1.0 - k) + ruido(0.04);
    m.vrRef = vRef * (1.0 + kRef);
    m.vr = d.v * (1.0 + k) + ruido(0.04);
    m.xte = xte;
    m.distanciaWp = distancia;
    m.waypoint = d.objetivo;
    m.totalWaypoints = int(d.ruta.size()) - 1;
    nuevaMuestra(m);
}
