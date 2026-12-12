#include "mapaslamwidget.h"

#include <QMouseEvent>
#include <QPainter>
#include <QWheelEvent>
#include <QtMath>
#include <algorithm>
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

void MapaSlamWidget::setPose(QPointF posicion, double rumboGrados)
{
    m_pose = posicion;
    m_rumbo = rumboGrados;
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

void MapaSlamWidget::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.fillRect(rect(), QColor(60, 60, 60));

    // 1) Escala: la cuadrícula entera cabe en el widget, multiplicada por el zoom
    const double escala = (std::min)(width() / double(m_ancho), height() / double(m_alto)) * m_zoom;
    QPointF centro = QPointF(width() / 2.0, height() / 2.0) + m_desplazamiento;
    if (m_seguir) {   // centrar la vista en el UGV
        const QPoint c = aCelda(m_pose);
        centro = QPointF(width() / 2.0, height() / 2.0) - (QPointF(c) - QPointF(m_ancho / 2.0, m_alto / 2.0)) * escala;
    }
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

    const QPointF r = aPantalla(m_pose);
    p.save();
    p.translate(r);
    p.rotate(m_rumbo);   // 0° = Norte (arriba)
    p.setPen(QPen(Qt::black, 1.5));
    p.setBrush(QColor(255, 120, 30));
    p.drawPolygon(QPolygonF({QPointF(0, -12), QPointF(8, 9), QPointF(0, 4), QPointF(-8, 9)}));
    p.restore();

    // 4) Barra de escala de 1 m
    const double unMetro = escala / m_resolucion;
    const QPointF b(16, height() - 20);
    p.setPen(QPen(Qt::white, 3));
    p.drawLine(b, b + QPointF(unMetro, 0));
    p.drawText(QPointF(b.x(), b.y() - 8), "1 m");
}

void MapaSlamWidget::wheelEvent(QWheelEvent *event)
{
    m_zoom = std::clamp(m_zoom * (event->angleDelta().y() > 0 ? 1.15 : 1 / 1.15), 0.5, 20.0);
    update();
}

void MapaSlamWidget::mousePressEvent(QMouseEvent *event)
{
    m_ultimoMouse = event->position().toPoint();
}

void MapaSlamWidget::mouseMoveEvent(QMouseEvent *event)
{
    if (!(event->buttons() & Qt::LeftButton))
        return;
    if (m_seguir) {     // al arrastrar, dejar de seguir al UGV
        m_seguir = false;
        emit seguimientoDesactivado();
    }
    m_desplazamiento += event->position().toPoint() - m_ultimoMouse;
    m_ultimoMouse = event->position().toPoint();
    update();
}
