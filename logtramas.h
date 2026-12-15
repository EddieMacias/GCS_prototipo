#ifndef LOGTRAMAS_H
#define LOGTRAMAS_H

#include <QString>
#include <QStringList>
#include <QVector>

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
    int columna(const QString &nombre) const { return nombres.indexOf(nombre); }
};

// Figura del reporte por sistemas: título y una o varias gráficas apiladas (cada una con sus variables).
// tipo "trayectoria" dibuja la vista superior lat/lon.
struct FiguraReporte
{
    QString titulo;
    QString tipo;                          // "" (series en el tiempo) o "trayectoria"
    QVector<QStringList> graficas;         // cada elemento: variables de una gráfica
};

// Definición de un formato de tramas con etiqueta ("SSTM:t,v1,v2,…"), leída de un JSON:
// {
//   "nombre": "…",
//   "tramas": [ {"etiqueta": "SSTM", "descripcion": "…", "campos": ["t", "vel", …], "unidades": ["s", "m/s", …]} ],
//   "trayectoria": {"lat": "SSTM.lat", "lon": "SSTM.lon", "alt": "SSTM.alt"},
//   "reporte": [ {"titulo": "…", "graficas": [["SSTM.alt"], ["VOTA.sats"]]}, {"titulo": "Trayectoria", "tipo": "trayectoria"} ]
// }
// El primer campo de cada trama es el tiempo en segundos. Sin definición, los campos se llaman c1, c2…
// Cada trama puede terminar en un checksum NMEA «*hh» (XOR de los caracteres antes del '*'): si no
// coincide, o si algún campo no es un número o falta, se descarta SOLO esa trama.
struct FormatoTramas
{
    struct Trama {
        QString etiqueta, descripcion;
        QStringList campos, unidades;
    };
    QString nombre, ruta;
    QVector<Trama> tramas;
    QString lat, lon, alt;                 // columnas de la trayectoria (vacías = detectar)
    QVector<FiguraReporte> reporte;        // vacío = reporte automático

    bool cargar(const QString &ruta, QString *error = nullptr);
    const Trama *buscar(const QString &etiqueta) const;
};

namespace LogTramas {
// ¿El archivo es de tramas con etiqueta (y no un CSV con encabezado)?
bool esDeTramas(const QString &ruta);
// Lee el archivo de tramas y lo une en una sola tabla: la trama más frecuente marca las filas
// y las demás repiten su último valor hasta el siguiente (retención de orden cero).
bool cargar(const QString &ruta, const FormatoTramas &formato, TablaLog &tabla, QString *error = nullptr);
// Lee un CSV con encabezado (formato del ICD 4.12 o cualquier otro)
bool cargarCsv(const QString &ruta, TablaLog &tabla, QString *error = nullptr);
} // namespace LogTramas

#endif // LOGTRAMAS_H
