#ifndef GRAFICARESPUESTA_H
#define GRAFICARESPUESTA_H

#include <QColor>
#include <QPointF>
#include <QVector>
#include <QWidget>

// Gráfica de una prueba de sintonización: eje X fijo de 0 a la duración de la prueba
// (no se desplaza como el osciloscopio) y eje Y automático. Cada serie puede dibujarse como
// línea continua, discontinua o como puntos (p. ej. lo que llega por telemetría a 5 Hz).
class GraficaRespuesta : public QWidget
{
    Q_OBJECT
public:
    enum Estilo { Linea, Discontinua, Puntos };

    explicit GraficaRespuesta(QWidget *parent = nullptr);

    void setTitulo(const QString &titulo, const QString &unidad);
    int agregarSerie(const QString &nombre, const QColor &color, Estilo estilo = Linea);
    void setSerieVisible(int serie, bool visible);
    void agregarMuestra(int serie, double t, double valor);
    void setDatos(int serie, const QVector<QPointF> &datos);
    QVector<QPointF> datos(int serie) const;
    void setDuracion(double segundos);
    void setLineaHorizontal(double y, const QString &texto);   // p. ej. banda o valor final
    void quitarLineaHorizontal();
    // Marcas verticales (eventos del log): t en el eje de la gráfica y un texto corto
    void setMarcas(const QVector<QPair<double, QString>> &marcas) { m_marcas = marcas; update(); }
    void limpiar();
    void quitarSeries();
    void setImpresion(bool impresion) { m_impresion = impresion; update(); }   // fondo blanco (PDF)

    QSize minimumSizeHint() const override { return QSize(320, 150); }

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    struct Serie {
        QString nombre;
        QColor color;
        Estilo estilo = Linea;
        bool visible = true;
        QVector<QPointF> datos;
    };
    QVector<Serie> m_series;
    QString m_titulo, m_unidad;
    double m_duracion = 5.0;
    bool m_impresion = false;
    bool m_hayLinea = false;
    double m_lineaY = 0;
    QString m_lineaTexto;
    QVector<QPair<double, QString>> m_marcas;
};

#endif // GRAFICARESPUESTA_H
