#ifndef LOGTRAMAS_H
#define LOGTRAMAS_H

#include <QString>
#include <QStringList>
#include <QVector>

// Trama asíncrona (evento, comando, parámetro, waypoint…): no va a la tabla, se guarda aparte
struct EventoLog
{
    double t = 0;          // s, en la misma escala que TablaLog::t
    QString etiqueta;      // p. ej. "GUPAR"
    QStringList campos;    // valores tal como vienen (pueden ser texto), sin el tiempo
    QString texto;         // descripción legible, p. ej. "Parámetro KPVEL = 0.8"
};

struct WaypointLog
{
    int seq = 0;           // 0 = Home
    double lat = 0, lon = 0, radio = 0;
};

// Tabla de un log ya cargado: una columna numérica por variable y el tiempo en segundos.
struct TablaLog
{
    QStringList nombres;              // p. ej. "v_ref" (CSV) o "SSTM.lat" (tramas)
    QStringList unidades;             // misma longitud que nombres (puede ir vacía)
    QVector<QVector<double>> cols;
    QVector<double> t;                // s desde el inicio del log
    QString origenTiempo;             // de dónde sale el tiempo (para mostrarlo)
    QString descripcion;              // p. ej. "4 tramas: SSTM 10 Hz, CGM1 5 Hz…"
    int descartadas = 0;              // tramas dañadas que no se usaron
    QVector<EventoLog> eventos;       // tramas asíncronas, en orden de tiempo
    QVector<WaypointLog> waypoints;   // última misión recibida (tramas de tipo «waypoint»)
    int columna(const QString &nombre) const { return nombres.indexOf(nombre); }
};

// Figura del reporte por sistemas: título y una o varias gráficas apiladas (cada una con sus variables).
// tipo "trayectoria" dibuja la vista superior lat/lon.
struct FiguraReporte
{
    QString titulo;
    QString tipo;                          // "" (series en el tiempo), "trayectoria" o "eventos"
    QVector<QStringList> graficas;         // cada elemento: variables de una gráfica
};

// Definición de un formato de tramas con etiqueta ("SSTM:t,v1,v2,…"), leída de un JSON:
// {
//   "nombre": "…",
//   "tramas": [ {"etiqueta": "SSTM", "descripcion": "…", "campos": ["t", "vel", …], "unidades": ["s", "m/s", …]} ],
//   "trayectoria": {"lat": "SSTM.lat", "lon": "SSTM.lon", "alt": "SSTM.alt"},
//   "reporte": [ {"titulo": "…", "graficas": [["SSTM.alt"], ["VOTA.sats"]]}, {"titulo": "Trayectoria", "tipo": "trayectoria"} ]
// }
// Las tramas pueden ir al estilo NMEA: «$GUCTL,tick,v1,…*hh» (etiqueta separada por coma).
// "tipo": "evento" o "waypoint" en una trama la marca como asíncrona (admite texto).
// "escala_tiempo" pasa el primer campo a segundos (0.01 si es el tick de 10 ms).
// El primer campo de cada trama es el tiempo (en segundos salvo "escala_tiempo"). Sin definición, los campos se llaman c1, c2…
// Cada trama puede terminar en un checksum NMEA «*hh» (XOR de los caracteres antes del '*'): si no
// coincide, o si algún campo no es un número o falta, se descarta SOLO esa trama.
struct FormatoTramas
{
    struct Trama {
        QString etiqueta, descripcion;
        QString tipo;                      // "" (numérica), "evento" o "waypoint"
        QStringList campos, unidades;
        bool asincrona() const { return !tipo.isEmpty(); }
    };
    QString nombre, ruta;
    double escalaTiempo = 1.0;             // primer campo × escala = segundos
    QVector<Trama> tramas;
    QString lat, lon, alt;                 // columnas de la trayectoria (vacías = detectar)
    QVector<FiguraReporte> reporte;        // vacío = reporte automático

    bool cargar(const QString &ruta, QString *error = nullptr);
    bool cargarJson(const QByteArray &json, QString *error = nullptr);
    bool vacio() const { return tramas.isEmpty(); }
    // Formato de las tramas del UGV de GRIFO ($GU…, ICD 4.12), incluido en el programa
    static const FormatoTramas &grifoUgv();
    const Trama *buscar(const QString &etiqueta) const;
};

namespace LogTramas {
// ¿El archivo es de tramas con etiqueta (y no un CSV con encabezado)?
bool esDeTramas(const QString &ruta);
// Etiquetas que aparecen en las primeras líneas del archivo
QStringList etiquetas(const QString &ruta, int lineas = 400);
// Formato que conviene usar: el elegido si el archivo tiene sus tramas; si no, el de GRIFO
// si el archivo es de tramas $GU; si no, el elegido (o ninguno)
FormatoTramas formatoPara(const QString &ruta, const FormatoTramas &elegido);
// Lee el archivo de tramas y lo une en una sola tabla: la trama más frecuente marca las filas
// y las demás repiten su último valor hasta el siguiente (retención de orden cero).
bool cargar(const QString &ruta, const FormatoTramas &formato, TablaLog &tabla, QString *error = nullptr);
// Lee un CSV con encabezado (formato del ICD 4.12 o cualquier otro)
bool cargarCsv(const QString &ruta, TablaLog &tabla, QString *error = nullptr);
} // namespace LogTramas

#endif // LOGTRAMAS_H
