#ifndef MUESTRACONTROL_H
#define MUESTRACONTROL_H

// Una muestra del guiado y el control del UGV en un instante.
// Hoy la genera el modo demostración; con el datalink vendrá de UGV_CONTROL_STATUS
// (v_ref/v, psi_ref/psi, delta_ref, ruedas: referencia y medida en el mismo tick),
// NAV_CONTROLLER_OUTPUT (xte, distancia) y MISSION_CURRENT (waypoint).
struct MuestraControl
{
    double t = 0.0;          // s (TICK × 0.1 + SUB × 1e-6)
    double vRef = 0.0;       // m/s   velocidad lineal de referencia
    double v = 0.0;          // m/s   velocidad lineal real
    double psiRef = 0.0;     // °     rumbo de referencia (sin saltos de 360°)
    double psi = 0.0;        // °     rumbo real
    double deltaRef = 0.0;   // °     ángulo de dirección de referencia
    double delta = 0.0;      // °     ángulo de dirección real (servo)
    double vlRef = 0.0;      // m/s   rueda izquierda: referencia
    double vl = 0.0;         // m/s   rueda izquierda: real
    double vrRef = 0.0;      // m/s   rueda derecha: referencia
    double vr = 0.0;         // m/s   rueda derecha: real
    double xte = 0.0;        // m     error transversal a la ruta
    double distanciaWp = 0.0;// m     distancia al waypoint activo
    int waypoint = 0;        // waypoint activo (1, 2, …)
    int totalWaypoints = 0;
};

#endif // MUESTRACONTROL_H
