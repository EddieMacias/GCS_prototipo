#ifndef PUNTOMISION_H
#define PUNTOMISION_H

// Un punto (waypoint) de la misión
struct PuntoMision
{
    double lat = 0.0;   // latitud en grados  (+ norte, − sur)
    double lon = 0.0;   // longitud en grados (+ este,  − oeste)
    double alt = 0.0;   // altura en metros (la usaremos más adelante)
};

#endif // PUNTOMISION_H