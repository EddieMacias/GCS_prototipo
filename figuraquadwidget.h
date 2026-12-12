#ifndef FIGURAQUADWIDGET_H
#define FIGURAQUADWIDGET_H

#include <QWidget>

// Vista superior del quadcopter, dibujada a escala con los parámetros del formulario:
// brazos, motores numerados con su sentido de giro, hélices y la cota de la diagonal.
// Si las hélices se tocan, se pintan en rojo y se avisa.
class FiguraQuadWidget : public QWidget
{
    Q_OBJECT
public:
    explicit FiguraQuadWidget(QWidget *parent = nullptr);

    // diagonalMm: distancia entre motores opuestos; heliceIn: diámetro de hélice en pulgadas;
    // enX: true = Quad X, false = Quad +
    void setGeometria(double diagonalMm, double heliceIn, bool enX, double masaKg);

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    double m_diagonal = 450.0;   // mm
    double m_helice = 10.0;      // in
    bool m_enX = true;
    double m_masa = 1.2;         // kg
};

#endif // FIGURAQUADWIDGET_H
