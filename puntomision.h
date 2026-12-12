#ifndef PUNTOMISION_H
#define PUNTOMISION_H

#include <limits>

// Un punto (waypoint) de la misión
struct PuntoMision
{
    double lat = 0.0;   // latitud en grados  (+ norte, − sur)
    double lon = 0.0;   // longitud en grados (+ este,  − oeste)

    // Alturas (en metros)
    double terreno = std::numeric_limits<double>::quiet_NaN();   // del DEM, sobre el nivel del mar; NaN = desconocido
    bool terrenoManual = false;   // true si el operador lo escribió a mano (el DEM no lo sobrescribe)
    double agl = 30.0;            // altura sobre el terreno que elige el operador (AGL)

    double altitud() const { return terreno + agl; }   // altitud sobre el nivel del mar (AMSL)
};

#endif // PUNTOMISION_H
