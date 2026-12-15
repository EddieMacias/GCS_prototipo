#include "graficarespuesta.h"

#include <QPainter>
#include <QPainterPath>
#include <algorithm>
#include <cmath>

namespace {
// Mismos colores que el osciloscopio de la pestaña Gráficas
const QColor kFondo(13, 17, 23);
const QColor kRejilla(48, 54, 61);
const QColor kTexto(201, 209, 217);

// Paso "redondo" (1, 2, 5 × 10ⁿ) para unas `divisiones` marcas en el rango
double pasoBonito(double rango, int divisiones = 5)
{
    const double bruto = (std::max)(rango, 1e-9) / (std::max)(divisiones, 1);
    const double base = std::pow(10.0, std::floor(std::log10(bruto)));
    for (double m : {1.0, 2.0, 5.0, 10.0})
        if (bruto <= m * base)
            return m * base;
    return 10.0 * base;
}
}

GraficaRespuesta::GraficaRespuesta(QWidget *parent)
    : QWidget(parent)
{
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
}

void GraficaRespuesta::setTitulo(const QString &titulo, const QString &unidad)
{
    m_titulo = titulo;
    m_unidad = unidad;
    update();
}

int GraficaRespuesta::agregarSerie(const QString &nombre, const QColor &color, Estilo estilo)
{
    Serie s;
    s.nombre = nombre;
    s.color = color;
    s.estilo = estilo;
    m_series.append(s);
    return int(m_series.size()) - 1;
}

void GraficaRespuesta::setSerieVisible(int serie, bool visible)
{
    if (serie < 0 || serie >= m_series.size())
        return;
    m_series[serie].visible = visible;
    update();
}

void GraficaRespuesta::agregarMuestra(int serie, double t, double valor)
{
    if (serie < 0 || serie >= m_series.size() || !std::isfinite(valor))
        return;
    m_series[serie].datos.append(QPointF(t, valor));
    update();
}

void GraficaRespuesta::setDatos(int serie, const QVector<QPointF> &datos)
{
    if (serie < 0 || serie >= m_series.size())
        return;
    m_series[serie].datos = datos;
    update();
}

QVector<QPointF> GraficaRespuesta::datos(int serie) const
{
    return (serie < 0 || serie >= m_series.size()) ? QVector<QPointF>() : m_series[serie].datos;
}

void GraficaRespuesta::setDuracion(double segundos)
{
    m_duracion = (std::max)(segundos, 0.5);
    update();
}

void GraficaRespuesta::setLineaHorizontal(double y, const QString &texto)
{
    m_hayLinea = true;
    m_lineaY = y;
    m_lineaTexto = texto;
    update();
}

void GraficaRespuesta::quitarLineaHorizontal()
{
    m_hayLinea = false;
    update();
}

void GraficaRespuesta::limpiar()
{
    for (Serie &s : m_series)
        s.datos.clear();
    m_hayLinea = false;
    update();
}

void GraficaRespuesta::quitarSeries()
{
    m_series.clear();
    m_hayLinea = false;
    update();
}

void GraficaRespuesta::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);
    // Colores de pantalla (oscuros) o de impresión (fondo blanco, para el reporte en PDF)
    const QColor cFondo = m_impresion ? QColor(Qt::white) : kFondo;
    const QColor cRejilla = m_impresion ? QColor(215, 218, 222) : kRejilla;
    const QColor cTexto = m_impresion ? QColor(30, 30, 30) : kTexto;
    p.fillRect(rect(), cFondo);

    const QFontMetrics fm = p.fontMetrics();
    const int margenIzq = fm.horizontalAdvance("-000.00") + 12;
    // Título y leyenda en una sola línea si caben; si no, la leyenda va en una segunda línea
    QFont negrita = font();
    negrita.setBold(true);
    const QString titulo = m_unidad.isEmpty() ? m_titulo : m_titulo + " (" + m_unidad + ")";
    double anchoLeyenda = 0;
    for (const Serie &s : m_series)
        if (s.visible)
            anchoLeyenda += fm.horizontalAdvance(s.nombre) + 34;
    const double anchoTitulo = QFontMetrics(negrita).horizontalAdvance(titulo) + 24;
    const bool unaLinea = margenIzq + anchoTitulo + anchoLeyenda <= width() - 8;
    const int lineasCabecera = unaLinea ? 1 : 2;
    const QRectF zona(margenIzq, fm.height() * lineasCabecera + 10, width() - margenIzq - 12,
                      height() - (lineasCabecera + 1) * fm.height() - 18);
    if (zona.width() < 20 || zona.height() < 20)
        return;

    // Rango Y según los datos visibles, con un 10 % de margen
    double yMin = 0, yMax = 0;
    bool hay = false;
    for (const Serie &s : m_series) {
        if (!s.visible)
            continue;
        for (const QPointF &d : s.datos) {
            yMin = hay ? (std::min)(yMin, d.y()) : d.y();
            yMax = hay ? (std::max)(yMax, d.y()) : d.y();
            hay = true;
        }
    }
    if (m_hayLinea && hay) {
        yMin = (std::min)(yMin, m_lineaY);
        yMax = (std::max)(yMax, m_lineaY);
    }
    if (!hay) { yMin = -1; yMax = 1; }
    const double margen = (std::max)((yMax - yMin) * 0.1, 0.05);
    yMin -= margen;
    yMax += margen;

    auto aPantalla = [&](double t, double y) {
        return QPointF(zona.left() + t / m_duracion * zona.width(),
                       zona.bottom() - (y - yMin) / (yMax - yMin) * zona.height());
    };

    // Rejilla
    // Tantas marcas como quepan con ~24 px entre ellas (entre 2 y 5): en una gráfica baja no se amontonan
    // (y al menos dos marcas con número, para poder leer la escala)
    int divisiones = std::clamp(int(zona.height() / 24), 2, 5);
    double pasoY = pasoBonito(yMax - yMin, divisiones);
    auto marcas = [&](double paso) { return int(std::floor(yMax / paso) - std::ceil(yMin / paso)) + 1; };
    while (marcas(pasoY) < 2 && divisiones < 10)
        pasoY = pasoBonito(yMax - yMin, ++divisiones);
    for (double y = std::ceil(yMin / pasoY) * pasoY; y <= yMax; y += pasoY) {
        const QPointF a = aPantalla(0, y);
        p.setPen(QPen(cRejilla, 1));
        p.drawLine(QPointF(zona.left(), a.y()), QPointF(zona.right(), a.y()));
        p.setPen(cTexto);
        p.drawText(QRectF(0, a.y() - fm.height() / 2.0, margenIzq - 6, fm.height()),
                   Qt::AlignRight | Qt::AlignVCenter, QString::number(std::abs(y) < pasoY * 1e-6 ? 0.0 : y, 'g', 4));
    }
    const double pasoT = pasoBonito(m_duracion);
    for (double t = 0; t <= m_duracion + 1e-9; t += pasoT) {
        const QPointF a = aPantalla(t, yMin);
        p.setPen(QPen(cRejilla, 1));
        p.drawLine(QPointF(a.x(), zona.top()), QPointF(a.x(), zona.bottom()));
        p.setPen(cTexto);
        p.drawText(QRectF(a.x() - 30, zona.bottom() + 2, 60, fm.height()), Qt::AlignCenter,
                   QString("%1 s").arg(t, 0, 'f', pasoT >= 1 ? 0 : (pasoT >= 0.1 ? 1 : 2)));
    }
    p.setPen(QPen(cRejilla.lighter(140), 1));
    p.drawRect(zona);

    // Línea horizontal de referencia (valor final, banda...)
    p.save();
    p.setClipRect(zona);
    if (m_hayLinea) {
        const double y = aPantalla(0, m_lineaY).y();
        p.setPen(QPen(QColor(255, 200, 0, 160), 1, Qt::DotLine));
        p.drawLine(QPointF(zona.left(), y), QPointF(zona.right(), y));
        p.drawText(QRectF(zona.left() + 4, y - fm.height() - 1, zona.width() - 8, fm.height()),
                   Qt::AlignLeft | Qt::AlignBottom, m_lineaTexto);
    }

    // Marcas de eventos: línea vertical punteada y su texto arriba (en dos alturas para que no se pisen)
    if (!m_marcas.isEmpty()) {
        const QColor cMarca = m_impresion ? QColor(150, 110, 20) : QColor(233, 180, 76);
        QFont chica = font();
        chica.setPointSizeF(std::max(6.0, chica.pointSizeF() * 0.8));
        p.setFont(chica);
        const QFontMetrics fmc(chica);
        double ultimoX[2] = {-1e9, -1e9};
        for (const auto &m : m_marcas) {
            if (m.first < 0 || m.first > m_duracion)
                continue;
            const double x = aPantalla(m.first, yMin).x();
            p.setPen(QPen(cMarca, 1, Qt::DotLine));
            p.drawLine(QPointF(x, zona.top()), QPointF(x, zona.bottom()));
            const QString texto = fmc.elidedText(m.second, Qt::ElideRight, 140);
            const int w = fmc.horizontalAdvance(texto) + 6;
            const int fila = x - ultimoX[0] > w ? 0 : (x - ultimoX[1] > w ? 1 : -1);
            if (fila < 0)
                continue;   // no cabe el texto: queda solo la línea
            p.setPen(cMarca);
            p.drawText(QPointF(x + 3, zona.top() + fmc.ascent() + 2 + fila * fmc.height()), texto);
            ultimoX[fila] = x;
        }
        p.setFont(font());
    }

    // Señales
    for (const Serie &s : m_series) {
        if (!s.visible || s.datos.isEmpty())
            continue;
        if (s.estilo == Puntos) {
            p.setPen(Qt::NoPen);
            p.setBrush(s.color);
            for (const QPointF &d : s.datos)
                p.drawEllipse(aPantalla(d.x(), d.y()), 3.0, 3.0);
            continue;
        }
        QPainterPath camino;
        camino.moveTo(aPantalla(s.datos.first().x(), s.datos.first().y()));
        for (int i = 1; i < s.datos.size(); ++i)
            camino.lineTo(aPantalla(s.datos[i].x(), s.datos[i].y()));
        p.setPen(QPen(s.color, s.estilo == Discontinua ? 1.5 : 2.0,
                      s.estilo == Discontinua ? Qt::DashLine : Qt::SolidLine));
        p.setBrush(Qt::NoBrush);
        p.drawPath(camino);
    }
    p.restore();

    // Título y leyenda (en la misma línea si caben)
    p.setPen(cTexto);
    p.setFont(negrita);
    p.drawText(QPointF(zona.left(), fm.height() + 2), titulo);
    p.setFont(font());
    double x = unaLinea ? zona.left() + anchoTitulo : zona.left();
    const double yLeyenda = unaLinea ? fm.height() + 2 : fm.height() * 2 + 4;
    for (const Serie &s : m_series) {
        if (!s.visible)
            continue;
        const QString texto = s.nombre;
        if (s.estilo == Puntos) {
            p.setPen(Qt::NoPen);
            p.setBrush(s.color);
            p.drawEllipse(QPointF(x + 8, yLeyenda - fm.height() / 2.0 + 2), 3.0, 3.0);
        } else {
            p.setPen(QPen(s.color, 2, s.estilo == Discontinua ? Qt::DashLine : Qt::SolidLine));
            p.drawLine(QPointF(x, yLeyenda - fm.height() / 2.0 + 2), QPointF(x + 16, yLeyenda - fm.height() / 2.0 + 2));
        }
        p.setPen(cTexto);
        p.drawText(QPointF(x + 20, yLeyenda), texto);
        x += fm.horizontalAdvance(texto) + 34;
    }
}
