#ifndef SCOPEWIDGET_H
#define SCOPEWIDGET_H

#include <QColor>
#include <QPointF>
#include <QVector>
#include <QWidget>

// Gráfica en tiempo real al estilo del "Scope" de Simulink:
// varias señales sobre el tiempo, la más reciente a la derecha.
class ScopeWidget : public QWidget
{
    Q_OBJECT
public:
    explicit ScopeWidget(QWidget *parent = nullptr);

    void setTitulo(const QString &titulo, const QString &unidad);
    int agregarSerie(const QString &nombre, const QColor &color, bool discontinua = false);
    void agregarMuestra(int serie, double t, double valor);

    void setVentana(double segundos);            // cuántos segundos se ven
    void setRangoY(double minimo, double maximo); // eje Y fijo
    void setRangoAutomatico();                    // eje Y según los datos
    void setPausado(bool pausado);
    void limpiar();

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    struct Serie
    {
        QString nombre;
        QColor color;
        bool discontinua = false;
        QVector<QPointF> datos;   // x = tiempo (s), y = valor
    };

    QVector<Serie> m_series;
    QString m_titulo, m_unidad;
    double m_ventana = 30.0;
    bool m_automatico = true;
    double m_yMin = 0.0, m_yMax = 1.0;
    double m_tUltimo = 0.0;      // tiempo de la muestra más reciente
    bool m_pausado = false;
    double m_tPausa = 0.0;       // tiempo congelado mientras está en pausa
};

#endif // SCOPEWIDGET_H
