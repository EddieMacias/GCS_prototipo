#include "scopewidget.h"

#include <QMouseEvent>
#include <QPainter>
#include <QPainterPath>
#include <algorithm>
#include <cmath>

namespace {
const QColor kFondo(13, 17, 23);
const QColor kRejilla(48, 54, 61);
const QColor kTexto(201, 209, 217);

// Paso "bonito" (1, 2 o 5 × 10^n) para unas 5 divisiones
double pasoBonito(double rango)
{
    const double bruto = rango / 5.0;
    const double base = std::pow(10.0, std::floor(std::log10(bruto)));
    for (double m : {1.0, 2.0, 5.0, 10.0})
        if (bruto <= m * base)
            return m * base;
    return 10.0 * base;
}
}

ScopeWidget::ScopeWidget(QWidget *parent)
    : QWidget{parent}
{
    setMinimumSize(300, 160);
}

void ScopeWidget::setTitulo(const QString &titulo, const QString &unidad)
{
    m_titulo = titulo;
    m_unidad = unidad;
    update();
}

int ScopeWidget::agregarSerie(const QString &nombre, const QColor &color, bool discontinua)
{
    m_series.append({nombre, color, discontinua, {}});
    return m_series.size() - 1;
}

void ScopeWidget::agregarMuestra(int serie, double t, double valor)
{
    if (serie < 0 || serie >= m_series.size())
        return;
    QVector<QPointF> &datos = m_series[serie].datos;
    datos.append(QPointF(t, valor));
    // Guardar solo lo necesario: el doble de la ventana (de sobra para la ventana máxima)
    while (!datos.isEmpty() && datos.first().x() < t - 2.0 * (std::max)(m_ventana, 120.0))
        datos.removeFirst();
    m_tUltimo = (std::max)(m_tUltimo, t);
    if (!m_pausado)
        update();
}

void ScopeWidget::setVentana(double segundos)
{
    m_ventana = segundos;
    update();
}

void ScopeWidget::setRangoY(double minimo, double maximo)
{
    m_automatico = false;
    m_yMin = minimo;
    m_yMax = maximo;
    update();
}

void ScopeWidget::setRangoAutomatico()
{
    m_automatico = true;
    update();
}

void ScopeWidget::setSpanMinimo(double span)
{
    m_spanMinimo = span;
    update();
}

void ScopeWidget::mouseDoubleClickEvent(QMouseEvent *)
{
    emit dobleClic();
}

void ScopeWidget::setPausado(bool pausado)
{
    m_pausado = pausado;
    m_tPausa = m_tUltimo;
    update();
}

void ScopeWidget::limpiar()
{
    for (Serie &s : m_series)
        s.datos.clear();
    m_tUltimo = 0.0;
    m_tPausa = 0.0;
    update();
}

void ScopeWidget::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);
    p.fillRect(rect(), kFondo);

    const QFontMetrics fm = p.fontMetrics();
    const int margenIzq = fm.horizontalAdvance("-000.0") + 12;
    // A la derecha, sitio para la última etiqueta de tiempo ("30 s")
    const int margenDer = fm.horizontalAdvance("000 s") / 2 + 6;
    const QRectF zona(margenIzq, fm.height() + 10, width() - margenIzq - margenDer, height() - 2 * fm.height() - 18);

    // 1) Ventana de tiempo visible: [tFin − ventana, tFin]
    const double tFin = (std::max)(m_pausado ? m_tPausa : m_tUltimo, m_ventana);
    const double tIni = tFin - m_ventana;

    // 2) Rango Y: fijo, o según los datos visibles (+10 % de margen)
    double yMin = m_yMin, yMax = m_yMax;
    if (m_automatico) {
        bool hay = false;
        for (const Serie &s : m_series)
            for (const QPointF &d : s.datos)
                if (d.x() >= tIni && d.x() <= tFin) {
                    yMin = hay ? (std::min)(yMin, d.y()) : d.y();
                    yMax = hay ? (std::max)(yMax, d.y()) : d.y();
                    hay = true;
                }
        if (!hay) { yMin = -1.0; yMax = 1.0; }
        // Alto mínimo del eje: si la señal casi no cambia, el ruido no se ve como una oscilación enorme
        if (yMax - yMin < m_spanMinimo) {
            const double centro = (yMin + yMax) / 2.0;
            yMin = centro - m_spanMinimo / 2.0;
            yMax = centro + m_spanMinimo / 2.0;
        }
        const double margen = (yMax - yMin) * 0.1;
        yMin -= margen;
        yMax += margen;
    }

    auto aPantalla = [&](double t, double y) {
        return QPointF(zona.left() + (t - tIni) / m_ventana * zona.width(),
                       zona.bottom() - (y - yMin) / (yMax - yMin) * zona.height());
    };

    // 3) Rejilla y etiquetas
    p.setPen(QPen(kRejilla, 1));
    // Unas 5 rayas; menos si la gráfica es bajita (pantallas pequeñas), para que no se amontonen
    const double divisiones = std::clamp(zona.height() / 30.0, 3.0, 5.0);
    const double pasoY = pasoBonito((yMax - yMin) * 5.0 / divisiones);
    for (double y = std::ceil(yMin / pasoY) * pasoY; y <= yMax; y += pasoY) {
        const QPointF a = aPantalla(tIni, y);
        p.setPen(QPen(kRejilla, 1));
        p.drawLine(QPointF(zona.left(), a.y()), QPointF(zona.right(), a.y()));
        p.setPen(kTexto);
        p.drawText(QRectF(0, a.y() - fm.height() / 2.0, margenIzq - 6, fm.height()),
                   Qt::AlignRight | Qt::AlignVCenter, QString::number(y, 'g', 4));
    }
    const double pasoT = pasoBonito(m_ventana);
    for (double t = std::ceil(tIni / pasoT) * pasoT; t <= tFin; t += pasoT) {
        const QPointF a = aPantalla(t, yMin);
        p.setPen(QPen(kRejilla, 1));
        p.drawLine(QPointF(a.x(), zona.top()), QPointF(a.x(), zona.bottom()));
        p.setPen(kTexto);
        p.drawText(QRectF(a.x() - 30, zona.bottom() + 2, 60, fm.height()), Qt::AlignCenter,
                   QString("%1 s").arg(t, 0, 'f', 0));
    }
    p.setPen(QPen(kRejilla.lighter(140), 1));
    p.drawRect(zona);

    // 4) Las señales (recortadas a la zona de la gráfica)
    p.save();
    p.setClipRect(zona);
    for (const Serie &s : m_series) {
        QPainterPath camino;
        bool primero = true;
        for (const QPointF &d : s.datos) {
            if (d.x() < tIni - 1.0 || d.x() > tFin)
                continue;
            const QPointF q = aPantalla(d.x(), d.y());
            if (primero) { camino.moveTo(q); primero = false; }
            else camino.lineTo(q);
        }
        p.setPen(QPen(s.color, s.discontinua ? 1.5 : 2.0, s.discontinua ? Qt::DashLine : Qt::SolidLine));
        p.drawPath(camino);
    }
    p.restore();

    // 5) Título y leyenda con el valor actual de cada señal
    p.setPen(kTexto);
    QFont negrita = p.font();
    negrita.setBold(true);
    p.setFont(negrita);
    const QString titulo = m_unidad.isEmpty() ? m_titulo : m_titulo + " (" + m_unidad + ")";
    p.drawText(QPointF(zona.left(), fm.height() + 2), titulo);
    const qreal finTitulo = zona.left() + QFontMetrics(negrita).horizontalAdvance(titulo);
    p.setFont(font());
    if (m_ampliado) {   // ayuda discreta junto al título
        p.setPen(kRejilla.lighter(220));
        p.drawText(QPointF(finTitulo + 10, fm.height() + 2), "· doble clic para ver todas");
    }
    double x = zona.right();
    for (int i = m_series.size() - 1; i >= 0; --i) {
        const Serie &s = m_series[i];
        const QString valor = s.datos.isEmpty() ? "—" : QString::number(s.datos.last().y(), 'f', 2);
        const QString texto = s.nombre + ": " + valor;
        x -= fm.horizontalAdvance(texto) + 28;
        p.setPen(QPen(s.color, 2, s.discontinua ? Qt::DashLine : Qt::SolidLine));
        p.drawLine(QPointF(x, fm.height() / 2.0 + 4), QPointF(x + 16, fm.height() / 2.0 + 4));
        p.setPen(kTexto);
        p.drawText(QPointF(x + 20, fm.height() + 2), texto);
    }
    if (m_pausado) {
        p.setPen(QColor(255, 200, 0));
        p.drawText(zona.adjusted(0, 4, -6, 0), Qt::AlignRight | Qt::AlignTop, "EN PAUSA");
    }
}
