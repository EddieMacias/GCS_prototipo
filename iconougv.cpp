#include "iconougv.h"

#include <QPainter>

void dibujarIconoUgv(QPainter &p, QPointF centro, double largoPx, double proporcion,
                     double rumboDeg, double direccionDeg, bool viejo)
{
    const double largo = largoPx;
    const double ancho = largo * proporcion;
    const QColor cuerpo = viejo ? QColor(150, 150, 150) : QColor(11, 110, 153);

    p.save();
    p.setRenderHint(QPainter::Antialiasing);
    p.translate(centro);
    p.rotate(rumboDeg);   // 0° = norte (arriba), sentido horario: igual que el rumbo NED

    // Ruedas: traseras fijas, delanteras giradas con la dirección (Ackermann)
    const double rLargo = largo * 0.26, rAncho = ancho * 0.22;
    auto rueda = [&](double x, double y, double giroDeg) {
        p.save();
        p.translate(x, y);
        p.rotate(giroDeg);
        p.setPen(QPen(Qt::white, 1));
        p.setBrush(QColor(30, 30, 30));
        p.drawRoundedRect(QRectF(-rAncho / 2, -rLargo / 2, rAncho, rLargo), 2, 2);
        p.restore();
    };
    const double xr = ancho / 2, yDel = -largo * 0.30, yTras = largo * 0.30;
    rueda(-xr, yDel, direccionDeg);
    rueda(xr, yDel, direccionDeg);
    rueda(-xr, yTras, 0);
    rueda(xr, yTras, 0);

    // Chasis con contorno blanco (se ve sobre satélite, calles y el mapa SLAM)
    p.setPen(QPen(Qt::white, 2));
    p.setBrush(cuerpo);
    p.drawRoundedRect(QRectF(-ancho * 0.38, -largo / 2, ancho * 0.76, largo), 4, 4);

    // Flecha hacia el frente
    QPolygonF flecha;
    flecha << QPointF(0, -largo * 0.42) << QPointF(ancho * 0.24, -largo * 0.08) << QPointF(-ancho * 0.24, -largo * 0.08);
    p.setPen(Qt::NoPen);
    p.setBrush(Qt::white);
    p.drawPolygon(flecha);
    p.restore();
}
