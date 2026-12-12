#include "slamwidget.h"
#include "ui_slamwidget.h"

#include <QFileDialog>
#include <QLabel>
#include <QMessageBox>
#include <QtMath>
#include <cmath>
#include <algorithm>   // std::clamp

namespace {
constexpr double kAlcanceLidar = 8.0;   // m (el RPLIDAR C1 llega a ≈ 12 m)
constexpr int kRayos = 180;             // rayos por vuelta en la demostración
constexpr double kVelocidad = 0.8;      // m/s
constexpr double kDt = 0.1;             // s (10 Hz)
}

SlamWidget::SlamWidget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::SlamWidget)
{
    ui->setupUi(this);

    // La leyenda y la ayuda ahora están sobre el mapa (paneles flotantes y tooltip)
    ui->lblNotaSlam->hide();
    // Aviso de datos simulados (ámbar = precaución), como en Gráficas
    auto *lblDemo = new QLabel("● DATOS SIMULADOS", this);
    lblDemo->setStyleSheet("QLabel { color: #E9B44C; font-weight: bold; }");
    lblDemo->setToolTip("El mapa lo genera un lidar virtual; el real llegará por Wi-Fi desde la Raspberry Pi");
    ui->barraSlam->insertWidget(ui->barraSlam->indexOf(ui->chkDemoSlam), lblDemo);
    ui->layoutSlam->setSpacing(4);
    connect(ui->chkDemoSlam, &QCheckBox::toggled, lblDemo, &QLabel::setVisible);
    connect(ui->mapaSlam, &MapaSlamWidget::seguimientoActivado, this, [this] {
        ui->chkSeguirRobot->setChecked(true);
    });

    connect(ui->chkDemoSlam, &QCheckBox::toggled, this, [this](bool activo) {
        if (activo) m_timerDemo.start();
        else m_timerDemo.stop();
    });
    connect(ui->chkSeguirRobot, &QCheckBox::toggled, ui->mapaSlam, &MapaSlamWidget::setSeguirRobot);
    connect(ui->mapaSlam, &MapaSlamWidget::seguimientoDesactivado, this, [this] {
        ui->chkSeguirRobot->setChecked(false);
    });
    connect(ui->btnLimpiarSlam, &QPushButton::clicked, this, &SlamWidget::reiniciarDemostracion);
    connect(ui->btnGuardarSlam, &QPushButton::clicked, this, [this] {
        const QString ruta = QFileDialog::getSaveFileName(this, "Guardar mapa SLAM", "mapa_slam.png", "Imagen PNG (*.png)");
        if (ruta.isEmpty())
            return;
        // Formato explícito: si el nombre no termina en .png, igual se guarda como PNG
        if (!ui->mapaSlam->imagen().save(ruta, "PNG"))
            QMessageBox::warning(this, "Guardar mapa SLAM", "No se pudo guardar la imagen en:\n" + ruta);
    });

    connect(&m_timerDemo, &QTimer::timeout, this, &SlamWidget::pasoDemostracion);
    m_timerDemo.setInterval(int(kDt * 1000));
    reiniciarDemostracion();
    m_timerDemo.start();
}

SlamWidget::~SlamWidget()
{
    delete ui;
}

void SlamWidget::reiniciarDemostracion()
{
    ui->mapaSlam->reiniciar(400, 400, 0.05);   // 20 m × 20 m, celdas de 5 cm

    // Recinto de 16 m × 12 m con un tabique y tres obstáculos (coordenadas en metros)
    auto caja = [this](double x0, double y0, double x1, double y1) {
        m_paredes << QLineF(x0, y0, x1, y0) << QLineF(x1, y0, x1, y1) << QLineF(x1, y1, x0, y1) << QLineF(x0, y1, x0, y0);
    };
    m_paredes.clear();
    caja(-8, -6, 8, 6);                                  // paredes exteriores
    m_paredes << QLineF(-1, -6, -1, 1.5);                // tabique con paso arriba
    caja(3, 1, 4.5, 2.5);                                // obstáculos
    caja(-7.2, 2.5, -6.2, 3.5);
    caja(4, -4, 5, -2.5);

    m_ruta = {{-5, -4}, {-5, 4.5}, {0.5, 4.5}, {6.5, 4.5}, {6.5, -4.5}, {1.5, -4.5}, {1.5, 3.2}, {-3, 3.8}, {-5, -4}};
    m_objetivo = 1;
    m_pos = m_ruta.first();
    m_rumbo = 0.0;
    actualizarEtiquetas();
}

void SlamWidget::pasoDemostracion()
{
    // 1) Mover el UGV hacia el siguiente punto de su ruta de exploración
    const QPointF objetivo = m_ruta[m_objetivo];
    const QPointF d = objetivo - m_pos;
    const double distancia = std::hypot(d.x(), d.y());
    if (distancia < 0.3) {
        m_objetivo = (m_objetivo + 1) % m_ruta.size();
        return;
    }
    const double rumboDeseado = qRadiansToDegrees(std::atan2(d.x(), d.y()));   // 0° = Norte (+y)
    double error = std::remainder(rumboDeseado - m_rumbo, 360.0);
    const double giro = std::clamp(error, -12.0, 12.0);                        // gira poco a poco
    m_rumbo += giro;
    // Ángulo de las ruedas delanteras que produce ese giro (Ackermann: δ = atan(L·ω / v)), para dibujarlo
    const double omega = qDegreesToRadians(giro) / kDt;
    const double direccion = std::clamp(qRadiansToDegrees(std::atan(0.34 * omega / kVelocidad)), -30.0, 30.0);
    const double r = qDegreesToRadians(m_rumbo);
    m_pos += QPointF(std::sin(r), std::cos(r)) * kVelocidad * kDt;

    // 2) Lidar virtual: lanzar rayos en todas direcciones y buscar la pared más cercana
    for (int i = 0; i < kRayos; ++i) {
        const double angulo = r + 2.0 * M_PI * i / kRayos;
        const QPointF fin = m_pos + QPointF(std::sin(angulo), std::cos(angulo)) * kAlcanceLidar;
        const QLineF rayo(m_pos, fin);
        QPointF impacto = fin;
        double mejor = kAlcanceLidar;
        for (const QLineF &pared : m_paredes) {
            QPointF cruce;
            if (rayo.intersects(pared, &cruce) == QLineF::BoundedIntersection) {
                const double dist = QLineF(m_pos, cruce).length();
                if (dist < mejor) { mejor = dist; impacto = cruce; }
            }
        }
        ui->mapaSlam->marcarRayo(m_pos, impacto, mejor < kAlcanceLidar);
    }
    ui->mapaSlam->setPose(m_pos, m_rumbo, direccion);
    actualizarEtiquetas();
}

void SlamWidget::actualizarEtiquetas()
{
    ui->lblResolucion->setText(QString("<b>Resolución:</b> %1 cm").arg(ui->mapaSlam->resolucion() * 100, 0, 'f', 0));
    ui->lblExplorado->setText(QString("<b>Explorado:</b> %1 %").arg(ui->mapaSlam->fraccionExplorada() * 100, 0, 'f', 1));
    ui->lblPoseSlam->setText(QString("<b>Pose:</b> x %1 m, y %2 m, %3°")
                                 .arg(m_pos.x(), 0, 'f', 2).arg(m_pos.y(), 0, 'f', 2)
                                 .arg(std::fmod(m_rumbo + 360.0, 360.0), 0, 'f', 0));
}
