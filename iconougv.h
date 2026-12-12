#ifndef ICONOUGV_H
#define ICONOUGV_H

#include <QPointF>

class QPainter;

// Dibujo del UGV visto desde arriba (chasis, 4 ruedas con dirección Ackermann y flecha al frente).
// Lo usan el mapa de la misión (Operación) y el mapa SLAM, para que el vehículo sea el mismo.
//   centro       : posición en pantalla
//   largoPx      : largo del vehículo en píxeles (el ancho sale de 'proporcion' = ancho / largo)
//   rumboDeg     : 0° = arriba (norte), sentido horario
//   direccionDeg : ángulo de las ruedas delanteras (+ = a la derecha)
//   viejo        : telemetría vieja → se pinta en gris
void dibujarIconoUgv(QPainter &p, QPointF centro, double largoPx, double proporcion,
                     double rumboDeg, double direccionDeg, bool viejo = false);

#endif // ICONOUGV_H
