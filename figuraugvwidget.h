#ifndef FIGURAUGVWIDGET_H
#define FIGURAUGVWIDGET_H

#include <QPixmap>
#include <QToolButton>
#include <QWidget>

// Muestra el plano del UGV y escribe encima sus medidas (configurables)
class FiguraUgvWidget : public QWidget
{
    Q_OBJECT
public:
    explicit FiguraUgvWidget(QWidget *parent = nullptr);

    void setDimensiones(double largoMm, double anchoMm, double altoMm);
    // Ventana con la lámina de geometría completa (vistas frontal, lateral, superior y rueda)
    static void mostrarGeometria(QWidget *padre);

protected:
    void paintEvent(QPaintEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;

private:
    QRectF zonaImagen() const;
    void dibujarCota(QPainter &p, const QRectF &zonaImagen, double fx, double fy,
                     double anguloGrados, double valorMm);

    QPixmap m_plano;
    QToolButton *m_btnAyuda;
    double m_largo = 450.0;   // mm (medidas reales del UGV)
    double m_ancho = 285.0;   // mm
    double m_alto = 160.0;    // mm
};

#endif // FIGURAUGVWIDGET_H
