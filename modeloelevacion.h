#ifndef MODELOELEVACION_H
#define MODELOELEVACION_H

#include <QByteArray>
#include <QCache>
#include <QHash>
#include <QImage>
#include <QObject>
#include <QSet>
#include <QString>
#include <QStringList>

class QNetworkAccessManager;

// Modelo digital de elevación (DEM) con dos fuentes:
//
// 1) Archivos .hgt locales (SRTM / NASADEM). Tienen prioridad cuando cubren el punto.
//    Cada archivo cubre 1° × 1°; su nombre dice la esquina suroeste: N04W075.hgt = lat 4..5, lon −75..−74.
//
// 2) En línea: "Terrain Tiles" de AWS (formato Terrarium), gratis y sin cuenta, con datos SRTM.
//    Son teselas PNG de 256 × 256 en el mismo sistema z/x/y que el mapa; cada píxel guarda la altura
//    en sus colores: altura = R × 256 + G + B / 256 − 32768 (metros sobre el nivel del mar).
//    Lo descargado se guarda en disco, así que después funciona sin internet.
class ModeloElevacion : public QObject
{
    Q_OBJECT
public:
    explicit ModeloElevacion(QObject *parent = nullptr);

    // --- Fuente local (.hgt) ---
    void setCarpeta(const QString &carpeta);
    QString carpeta() const { return m_carpeta; }
    QStringList teselas() const { return m_archivos.keys(); }

    // --- Fuente en línea (AWS Terrain Tiles) ---
    void setEnLinea(bool activo);
    bool enLinea() const { return m_enLinea; }
    int teselasEnDisco() const;
    int descargasPendientes() const { return int(m_pidiendo.size()); }
    // Descarga y guarda en disco todas las teselas de una zona (para trabajar sin internet)
    int precargarZona(double latMin, double latMax, double lonMin, double lonMax);

    // Altura del terreno en metros sobre el nivel del mar.
    // NaN si no hay datos todavía (si está en línea, la tesela se pide y luego llega datosNuevos()).
    double elevacion(double lat, double lon);

signals:
    void datosNuevos();   // llegó una tesela de internet: conviene recalcular las alturas

private:
    struct TeselaHgt
    {
        int n = 0;            // puntos por lado (3601 o 1201)
        QByteArray datos;
    };
    double elevacionHgt(double lat, double lon);
    double elevacionTerrarium(double lat, double lon);
    const TeselaHgt *teselaHgt(int latSur, int lonOeste);
    const QImage *teselaTerrarium(int x, int y);   // de memoria, de disco o (si no) la pide a internet
    bool pedirTerrarium(int x, int y);   // true si de verdad se envió la petición
    static QString nombreHgt(int latSur, int lonOeste);
    QString rutaDisco(int x, int y) const;

    // Local
    QString m_carpeta;
    QHash<QString, QString> m_archivos;    // "N04W075" → ruta del archivo
    QCache<QString, TeselaHgt> m_hgt;      // cargadas en memoria, con límite (≈ 26 MB cada SRTM1)
    QSet<QString> m_hgtInvalidos;          // archivos que no son .hgt válidos: no volver a leerlos

    // En línea
    bool m_enLinea = true;
    QNetworkAccessManager *m_red;
    QString m_dirCache;
    QCache<QString, QImage> m_terrarium;   // "x/y" → imagen, con límite (el disco es la copia permanente)
    QSet<QString> m_pidiendo, m_fallidas;
};

#endif // MODELOELEVACION_H
