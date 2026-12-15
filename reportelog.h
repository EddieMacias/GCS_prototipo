#ifndef REPORTELOG_H
#define REPORTELOG_H

#include "logtramas.h"

#include <QWidget>

// Vista superior de la trayectoria (lat/lon con la misma escala en los dos ejes, en metros)
class VistaTrayectoria : public QWidget
{
    Q_OBJECT
public:
    explicit VistaTrayectoria(QWidget *parent = nullptr);
    void setDatos(const QVector<double> &lat, const QVector<double> &lon, const QString &titulo = QString());
    void setWaypoints(const QVector<WaypointLog> &wps) { m_wps = wps; update(); }
    void setImpresion(bool impresion) { m_impresion = impresion; update(); }
    QSize minimumSizeHint() const override { return QSize(240, 200); }

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    QVector<double> m_lat, m_lon;
    QVector<WaypointLog> m_wps;
    QString m_titulo;
    bool m_impresion = false;
};

namespace ReporteLog {
struct Trayectoria
{
    QString colLat, colLon, colAlt;   // columnas usadas
    QVector<double> lat, lon, alt;    // solo puntos válidos (sin 0,0 ni NaN)
};
// Busca las columnas de latitud, longitud y altitud (las del formato o por su nombre)
Trayectoria trayectoria(const TablaLog &tabla, const FormatoTramas &formato, int desde, int hasta);
bool exportarKml(const QString &ruta, const Trayectoria &tray, const QString &nombre, QString *error = nullptr,
                 const QVector<WaypointLog> &waypoints = {});
// Eventos que se marcan en las gráficas (los parámetros solo si cambian después del arranque)
QVector<QPair<double, QString>> marcas(const TablaLog &tabla, int desde, int hasta);

// Figuras del reporte: las del formato, o automáticas (lazos del UGV si es el CSV del ICD 4.12;
// si no, una figura por trama con sus campos que cambian)
QVector<FiguraReporte> figuras(const TablaLog &tabla, const FormatoTramas &formato, int desde, int hasta);
// «Reporte por sistemas» en PDF: portada con notas del vuelo e índice, y una figura por página
// con renglones de comentarios (como el reporte de MATLAB)
bool generarPdf(const QString &ruta, const TablaLog &tabla, const FormatoTramas &formato, int desde, int hasta,
                const QString &archivoLog, QString *error = nullptr);
} // namespace ReporteLog

#endif // REPORTELOG_H
