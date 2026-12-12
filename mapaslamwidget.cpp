#include "mapaslamwidget.h"
#include "iconougv.h"

#include <QMouseEvent>
#include <QPainter>
#include <QPainterPath>
#include <QResizeEvent>
#include <QToolButton>
#include <QWheelEvent>
#include <QtMath>
#include <algorithm>

namespace {
// Tamaño del UGV (m): el mismo que usa por defecto la pestaña Plataforma UGV
constexpr double kLargoUgv = 0.450;
constexpr double kAnchoUgv = 0.285;
}
#include <cmath>

namespace {
constexpr float kLibre = -0.4f;     // cuánto baja una celda por la que pasa un rayo
constexpr float kOcupado = 0.85f;   // cuánto sube la celda donde el rayo choca
constexpr float kLimite = 5.0f;
}

MapaSlamWidget::MapaSlamWidget(QWidget *parent)
    : QWidget{parent}
{
    setMinimumSize(300, 240);
    // Controles flotantes oscuros, como en los mapas de Misión y Operación
    auto boton = [this](const QString &texto, const QString &ayuda) {
        auto *b = new QToolButton(this);
        b->setText(texto);
        b->setToolTip(ayuda);
        b->setFixedSize(34, 34);
        b->setCursor(Qt::PointingHandCursor);
        b->setStyleSheet("QToolButton { background: rgba(17,24,32,215); border: 1px solid rgba(52,67,79,230);"
                         " border-radius: 6px; font-size: 18px; font-weight: bold; color: #E6EDF2; }"
                         "QToolButton:hover { background: rgba(23,106,115,230); }");
        return b;
    };
    m_btnAcercar = boton("+", "Acercar (también con la rueda del ratón)");
    m_btnAlejar = boton("−", "Alejar");
    m_btnCentrar = boton("⌖", "Centrar en el UGV y seguirlo");
    connect(m_btnAcercar, &QToolButton::clicked, this, [this] { zoom(1.25); });
    connect(m_btnAlejar, &QToolButton::clicked, this, [this] { zoom(1 / 1.25); });
    connect(m_btnCentrar, &QToolButton::clicked, this, [this] {
        setSeguirRobot(true);
        emit seguimientoActivado();
    });
    setToolTip("Rueda del ratón: zoom · arrastrar: mover (deja de seguir al UGV)");
    reiniciar(400, 400, 0.05);   // 20 m × 20 m a 5 cm por celda
}

void MapaSlamWidget::reiniciar(int celdasAncho, int celdasAlto, double resolucion)
{
    m_ancho = celdasAncho;
    m_alto = celdasAlto;
    m_resolucion = resolucion;
    m_logOdds = QVector<float>(m_ancho * m_alto, 0.0f);
    m_imagen = QImage(m_ancho, m_alto, QImage::Format_Grayscale8);
    m_imagen.fill(128);   // gris = sin explorar
    m_trayectoria.clear();
    update();
}

QPoint MapaSlamWidget::aCelda(QPointF metros) const
{
    // Origen en el centro; el Norte (y) hacia arriba en la imagen
    return QPoint(int(std::floor(metros.x() / m_resolucion)) + m_ancho / 2,
                  m_alto / 2 - 1 - int(std::floor(metros.y() / m_resolucion)));
}

void MapaSlamWidget::actualizarCelda(int cx, int cy, float incremento)
{
    if (cx < 0 || cy < 0 || cx >= m_ancho || cy >= m_alto)
        return;
    float &l = m_logOdds[cy * m_ancho + cx];
    l = std::clamp(l + incremento, -kLimite, kLimite);
    const double probabilidad = 1.0 - 1.0 / (1.0 + std::exp(l));   // 0 = libre, 1 = ocupada
    uchar *fila = m_imagen.scanLine(cy);
    fila[cx] = uchar(255.0 * (1.0 - probabilidad));                // blanco = libre, negro = ocupada
}

void MapaSlamWidget::marcarRayo(QPointF desde, QPointF hasta, bool impacto)
{
    // Algoritmo de Bresenham: recorre las celdas de la línea desde → hasta
    const QPoint a = aCelda(desde), b = aCelda(hasta);
    int x = a.x(), y = a.y();
    const int dx = std::abs(b.x() - x), dy = -std::abs(b.y() - y);
    const int sx = x < b.x() ? 1 : -1, sy = y < b.y() ? 1 : -1;
    int error = dx + dy;
    while (x != b.x() || y != b.y()) {
        actualizarCelda(x, y, kLibre);          // el láser pasó por aquí: está libre
        const int e2 = 2 * error;
        if (e2 >= dy) { error += dy; x += sx; }
        if (e2 <= dx) { error += dx; y += sy; }
    }
    if (impacto)
        actualizarCelda(b.x(), b.y(), kOcupado); // aquí chocó: obstáculo
}

void MapaSlamWidget::setPose(QPointF posicion, double rumboGrados, double direccionGrados)
{
    m_pose = posicion;
    m_rumbo = rumboGrados;
    m_direccion = direccionGrados;
    if (m_trayectoria.isEmpty() || std::hypot(m_trayectoria.last().x() - posicion.x(),
                                              m_trayectoria.last().y() - posicion.y()) > 0.05)
        m_trayectoria.append(posicion);
    update();
}

void MapaSlamWidget::setSeguirRobot(bool seguir)
{
    m_seguir = seguir;
    update();
}

double MapaSlamWidget::fraccionExplorada() const
{
    const qsizetype exploradas = std::count_if(m_logOdds.begin(), m_logOdds.end(),
                                               [](float l) { return std::abs(l) > 0.01f; });
    return m_logOdds.isEmpty() ? 0.0 : double(exploradas) / m_logOdds.size();
}

double MapaSlamWidget::escala() const
{
    if (m_ancho <= 0 || m_alto <= 0)
        return 1.0;
    return (std::min)(width() / double(m_ancho), height() / double(m_alto)) * m_zoom;
}

QPointF MapaSlamWidget::centroSeguimiento() const
{
    const QPoint c = aCelda(m_pose);
    return -(QPointF(c) - QPointF(m_ancho / 2.0, m_alto / 2.0)) * escala();
}

void MapaSlamWidget::zoom(double factor)
{
    const double antes = m_zoom;
    m_zoom = std::clamp(m_zoom * factor, 0.5, 20.0);
    m_desplazamiento *= m_zoom / antes;   // acercar sobre el centro de la vista
    update();
}

void MapaSlamWidget::resizeEvent(QResizeEvent *)
{
    const int m = 10;
    m_btnAcercar->move(width() - m - 34, m);
    m_btnAlejar->move(width() - m - 34, m + 40);
    m_btnCentrar->move(width() - m - 34, m + 86);
}

void MapaSlamWidget::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.fillRect(rect(), QColor(0x11, 0x18, 0x20));   // fondo del tema oscuro fuera del mapa

    // 1) Escala: la cuadrícula entera cabe en el widget, multiplicada por el zoom
    const double escala = this->escala();
    const QPointF centro = QPointF(width() / 2.0, height() / 2.0) + (m_seguir ? centroSeguimiento() : m_desplazamiento);
    const QRectF destino(centro.x() - m_ancho * escala / 2.0, centro.y() - m_alto * escala / 2.0,
                         m_ancho * escala, m_alto * escala);
    auto aPantalla = [&](QPointF metros) {
        const QPointF celda(metros.x() / m_resolucion + m_ancho / 2.0, m_alto / 2.0 - metros.y() / m_resolucion);
        return destino.topLeft() + celda * escala;
    };

    // 2) El mapa (sin suavizar, para ver las celdas nítidas)
    p.drawImage(destino, m_imagen);

    // 3) Trayectoria y UGV
    p.setRenderHint(QPainter::Antialiasing);
    QPolygonF camino;
    for (const QPointF &q : m_trayectoria)
        camino << aPantalla(q);
    p.setPen(QPen(QColor(255, 200, 0), 2));
    p.drawPolyline(camino);

    // El mismo UGV que en el mapa de la misión, a escala real (con un tamaño mínimo para que se vea)
    const double largoUgv = (std::max)(kLargoUgv * escala / m_resolucion, 34.0);
    dibujarIconoUgv(p, aPantalla(m_pose), largoUgv, kAnchoUgv / kLargoUgv, m_rumbo, m_direccion);

    // 4) Paneles flotantes: escala (abajo a la izquierda) y leyenda (abajo a la derecha)
    const QFontMetrics fm = p.fontMetrics();
    auto panel = [&](const QRectF &r) {
        QPainterPath c;
        c.addRoundedRect(r.adjusted(0.5, 0.5, -0.5, -0.5), 6, 6);
        p.fillPath(c, QColor(17, 24, 32, 215));
        p.setPen(QPen(QColor(52, 67, 79, 230), 1));
        p.drawPath(c);
    };

    // Barra de escala "bonita" (1, 2, 5, 10 m...) de unos 60-150 px
    const double pxMetro = escala / m_resolucion;
    double metros = 1.0;
    for (double m : {0.1, 0.2, 0.5, 1.0, 2.0, 5.0, 10.0, 20.0, 50.0})
        if (m * pxMetro >= 50) { metros = m; break; }
    const double largo = metros * pxMetro;
    const QString textoEscala = metros < 1 ? QString("%1 cm").arg(metros * 100, 0, 'f', 0)
                                           : QString("%1 m").arg(metros, 0, 'f', 0);
    const QRectF rEsc(10, height() - 10 - fm.height() - 22, largo + 24, fm.height() + 22);
    panel(rEsc);
    p.setPen(QColor(0xE6, 0xED, 0xF2));
    p.drawText(QPointF(rEsc.left() + 12, rEsc.top() + fm.ascent() + 4), textoEscala);
    p.setPen(QPen(QColor(0xE6, 0xED, 0xF2), 3));
    p.drawLine(QPointF(rEsc.left() + 12, rEsc.bottom() - 8), QPointF(rEsc.left() + 12 + largo, rEsc.bottom() - 8));

    // Leyenda
    struct Item { QColor color; QString texto; bool linea; };
    const QList<Item> items = {{Qt::white, "Libre", false}, {Qt::black, "Obstáculo", false},
                               {QColor(128, 128, 128), "Sin explorar", false},
                               {QColor(255, 200, 0), "Trayectoria", true}, {QColor(11, 110, 153), "UGV", false}};
    qreal ancho = 12;
    for (const Item &it : items)
        ancho += 16 + fm.horizontalAdvance(it.texto) + 14;
    const QRectF rLey(width() - 10 - ancho, height() - 10 - fm.height() - 14, ancho, fm.height() + 14);
    panel(rLey);
    qreal x = rLey.left() + 12;
    const qreal yc = rLey.center().y();
    for (const Item &it : items) {
        if (it.linea) {
            p.setPen(QPen(it.color, 3));
            p.drawLine(QPointF(x, yc), QPointF(x + 12, yc));
        } else {
            p.setPen(QPen(QColor(0x9B, 0xAA, 0xB5), 1));
            p.setBrush(it.color);
            p.drawRect(QRectF(x, yc - 6, 12, 12));
            p.setBrush(Qt::NoBrush);
        }
        p.setPen(QColor(0xE6, 0xED, 0xF2));
        p.drawText(QPointF(x + 16, yc + fm.ascent() / 2.0 - 1), it.texto);
        x += 16 + fm.horizontalAdvance(it.texto) + 14;
    }
}

void MapaSlamWidget::wheelEvent(QWheelEvent *event)
{
    zoom(event->angleDelta().y() > 0 ? 1.15 : 1 / 1.15);
}

void MapaSlamWidget::mousePressEvent(QMouseEvent *event)
{
    m_ultimoMouse = event->position().toPoint();
}

void MapaSlamWidget::mouseMoveEvent(QMouseEvent *event)
{
    if (!(event->buttons() & Qt::LeftButton))
        return;
    if (m_seguir) {     // al arrastrar, dejar de seguir al UGV (sin que la vista salte)
        m_desplazamiento = centroSeguimiento();
        m_seguir = false;
        emit seguimientoDesactivado();
    }
    m_desplazamiento += event->position().toPoint() - m_ultimoMouse;
    m_ultimoMouse = event->position().toPoint();
    update();
}
