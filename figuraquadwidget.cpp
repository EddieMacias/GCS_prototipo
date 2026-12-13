#include "figuraquadwidget.h"

#include <QPainter>
#include <QPainterPath>
#include <QtMath>
#include <algorithm>

namespace {
// Mismo azul y cuadrícula que el plano del UGV
const QColor kAzulPlano(9, 26, 34);   // mismo fondo que la figura del UGV
const QColor kLinea(225, 235, 245);
const QColor kTenue(225, 235, 245, 90);
const QColor kCw(111, 168, 220);    // giro horario: azul claro
const QColor kCcw(233, 180, 76);    // giro antihorario: ámbar
const QColor kChoque(229, 107, 111);
constexpr double kMmPorPulgada = 25.4;

// Flecha curva sobre la hélice indicando el sentido de giro
void flechaGiro(QPainter &p, QPointF c, double r, bool horario, const QColor &color)
{
    const double inicio = horario ? 60.0 : 120.0;     // grados (Qt: antihorario positivo)
    const double barrido = horario ? -120.0 : 120.0;
    QRectF caja(c.x() - r, c.y() - r, 2 * r, 2 * r);
    QPainterPath arco;
    arco.arcMoveTo(caja, inicio);
    arco.arcTo(caja, inicio, barrido);
    p.setPen(QPen(color, 2.0, Qt::SolidLine, Qt::RoundCap));
    p.setBrush(Qt::NoBrush);
    p.drawPath(arco);
    // punta de flecha en el extremo final del arco
    const double fin = qDegreesToRadians(inicio + barrido);
    const QPointF punta(c.x() + r * std::cos(fin), c.y() - r * std::sin(fin));
    const double tangente = fin + (horario ? -M_PI / 2 : M_PI / 2);   // dirección del avance
    const QPointF dir(std::cos(tangente), -std::sin(tangente));
    const QPointF normal(-dir.y(), dir.x());
    const double t = 7.0;
    QPolygonF cabeza{punta + dir * t, punta - dir * 2 + normal * t * 0.6, punta - dir * 2 - normal * t * 0.6};
    p.setPen(Qt::NoPen);
    p.setBrush(color);
    p.drawPolygon(cabeza);
}
} // namespace

FiguraQuadWidget::FiguraQuadWidget(QWidget *parent)
    : QWidget(parent)
{
    setMinimumSize(320, 280);
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
}

void FiguraQuadWidget::setGeometria(double diagonalMm, double heliceIn, bool enX, double masaKg)
{
    m_diagonal = diagonalMm;
    m_helice = heliceIn;
    m_enX = enX;
    m_masa = masaKg;
    update();
}

void FiguraQuadWidget::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);

    // 1) Fondo de plano con cuadrícula
    p.fillRect(rect(), kAzulPlano);
    p.setPen(QPen(QColor(54, 184, 196, 24), 1));   // cuadrícula cian suave, como la del UGV
    const int paso = 24;
    for (int x = width() / 2 % paso; x < width(); x += paso)
        p.drawLine(x, 0, x, height());
    for (int y = height() / 2 % paso; y < height(); y += paso)
        p.drawLine(0, y, width(), y);
    // Arco cian de fondo, como el marco de la figura del UGV
    p.setPen(QPen(QColor(54, 184, 196, 90), 1.5));
    p.setBrush(Qt::NoBrush);
    p.drawEllipse(QRectF(rect()).adjusted(-width() * 0.06, height() * 0.08, width() * 0.06, -height() * 0.08));

    // 2) Escala: el dron (motores + hélices) ocupa la mayor parte del recuadro
    const double R = m_diagonal / 2.0;                         // centro → motor (mm)
    const double rHelice = m_helice * kMmPorPulgada / 2.0;     // radio de hélice (mm)
    const double ladoUtil = (std::min)(width() * 0.85, (height() - 70) * 0.80);
    const double escala = ladoUtil / (2.0 * (R + rHelice));    // px por mm
    const QPointF c(width() / 2.0, (height() - 30) / 2.0 + 10);

    // Posiciones de los motores (numeración PX4) y sentido de giro.
    // Quad X: 1 delante-dcha (antihorario), 2 detrás-izq (antihorario), 3 delante-izq (horario), 4 detrás-dcha (horario)
    // Quad +: 1 dcha (antihorario), 2 izq (antihorario), 3 delante (horario), 4 detrás (horario)
    struct Motor { double angulo; int numero; bool horario; };   // ángulo desde "delante", sentido horario
    const QList<Motor> motores = m_enX
        ? QList<Motor>{{45, 1, false}, {225, 2, false}, {315, 3, true}, {135, 4, true}}
        : QList<Motor>{{90, 1, false}, {270, 2, false}, {0, 3, true}, {180, 4, true}};
    auto posicion = [&](double anguloGrados) {
        const double a = qDegreesToRadians(anguloGrados);
        return c + QPointF(std::sin(a), -std::cos(a)) * (R * escala);
    };

    // ¿Se tocan las hélices? Motores vecinos a 90°: distancia = R·√2
    const double separacion = R * M_SQRT2 - 2.0 * rHelice;   // mm entre puntas
    const bool choque = separacion < 0.0;

    // 3) Brazos y cuerpo
    p.setPen(QPen(kLinea, 4.0, Qt::SolidLine, Qt::RoundCap));
    for (const Motor &m : motores)
        p.drawLine(c, posicion(m.angulo));
    QFont f = font();

    // Cota de la diagonal (motores 3 y 4, opuestos): línea discontinua sobre los brazos, debajo del
    // cuerpo y de los motores (que la tapan), y el valor junto al brazo, entre el cuerpo y el motor 4
    {
        const QPointF p1 = posicion(m_enX ? 315 : 0), p2 = posicion(m_enX ? 135 : 180);
        QPointF d = p2 - p1;
        d /= std::hypot(d.x(), d.y());
        const QPointF n(d.y(), -d.x());   // perpendicular
        p.setPen(QPen(kLinea, 1.2, Qt::DashLine));
        p.drawLine(p1, p2);
        // ángulo del texto (siempre legible, nunca boca abajo)
        double ang = qRadiansToDegrees(std::atan2(d.y(), d.x()));
        if (ang > 90) ang -= 180;
        if (ang < -90) ang += 180;
        const QPointF medio = c + (p2 - c) * 0.55 + n * 16;
        p.save();
        p.translate(medio);
        p.rotate(ang);
        f.setPointSizeF(font().pointSizeF() + 2);
        f.setBold(true);
        p.setFont(f);
        p.setPen(kLinea);
        p.drawText(QRectF(-80, -12, 160, 24), Qt::AlignCenter, QString("⌀ %1 mm").arg(m_diagonal, 0, 'f', 0));
        p.restore();
        f = font();
        p.setFont(f);
    }

    const double cuerpo = std::clamp(R * escala * 0.32, 18.0, 60.0);
    p.setBrush(QColor(26, 52, 62));
    p.setPen(QPen(kLinea, 2.0));
    p.drawRoundedRect(QRectF(c.x() - cuerpo / 2, c.y() - cuerpo / 2, cuerpo, cuerpo), 6, 6);
    // flecha "delante" sobre el cuerpo
    p.setPen(Qt::NoPen);
    p.setBrush(kLinea);
    p.drawPolygon(QPolygonF{c + QPointF(0, -cuerpo * 0.35), c + QPointF(-cuerpo * 0.2, cuerpo * 0.1),
                            c + QPointF(cuerpo * 0.2, cuerpo * 0.1)});

    // 4) Hélices, motores, número y sentido de giro
    for (const Motor &m : motores) {
        const QPointF pm = posicion(m.angulo);
        const QColor colorGiro = m.horario ? kCw : kCcw;
        const double rh = rHelice * escala;
        p.setPen(QPen(choque ? kChoque : kTenue, choque ? 2.0 : 1.2, Qt::DashLine));
        p.setBrush(choque ? QColor(229, 107, 111, 40) : QColor(255, 255, 255, 16));
        p.drawEllipse(pm, rh, rh);
        flechaGiro(p, pm, rh * 0.72, m.horario, colorGiro);
        p.setPen(QPen(kLinea, 2.0));
        p.setBrush(QColor(14, 34, 44));
        const double rm = std::clamp(rh * 0.28, 9.0, 16.0);
        p.drawEllipse(pm, rm, rm);
        f.setBold(true);
        p.setFont(f);
        p.setPen(kLinea);
        p.drawText(QRectF(pm.x() - rm, pm.y() - rm, 2 * rm, 2 * rm), Qt::AlignCenter, QString::number(m.numero));
    }
    f.setBold(false);
    p.setFont(f);

    // 5) Leyenda inferior
    const double y0 = height() - 26;
    p.setPen(kLinea);
    p.drawText(QRectF(12, y0, width() / 2.0, 20), Qt::AlignLeft | Qt::AlignVCenter,
               QString("%1 · hélice %2 in · %3 kg").arg(m_enX ? "Quad X" : "Quad +").arg(m_helice, 0, 'f', 1)
                   .arg(m_masa, 0, 'f', 2));
    // sentido de giro
    double x = width() - 230;
    for (const auto &[horario, texto] : {std::pair{true, QString("horario")}, std::pair{false, QString("antihorario")}}) {
        p.setBrush(horario ? kCw : kCcw);
        p.setPen(Qt::NoPen);
        p.drawEllipse(QPointF(x, y0 + 10), 5, 5);
        p.setPen(kLinea);
        p.drawText(QRectF(x + 9, y0, 100, 20), Qt::AlignLeft | Qt::AlignVCenter, texto);
        x += horario ? 90 : 110;
    }
    p.setPen(kTenue);
    p.drawText(QRectF(12, 8, width() - 24, 20), Qt::AlignLeft | Qt::AlignVCenter,
               "Vista superior · ▲ delante · numeración de motores PX4");

    if (choque) {
        f.setBold(true);
        p.setFont(f);
        p.setPen(kChoque);
        p.drawText(QRectF(12, 28, width() - 24, 20), Qt::AlignLeft | Qt::AlignVCenter,
                   QString("¡Las hélices se tocan! Faltan %1 mm: más diagonal o hélice más pequeña.")
                       .arg(-separacion, 0, 'f', 0));
    }
}
