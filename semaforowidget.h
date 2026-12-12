#ifndef SEMAFOROWIDGET_H
#define SEMAFOROWIDGET_H

#include <QWidget>

// Un "LED" redondo: verde = OK, rojo = falla, gris = apagado (p. ej. sensor no instalado).
// Se dibuja con QPainter.
class SemaforoWidget : public QWidget
{
    Q_OBJECT

public:
    explicit SemaforoWidget(int diametro = 18, QWidget *parent = nullptr);

    void setVerde(bool verde);
    bool verde() const { return m_verde; }
    void setApagado(bool apagado);   // gris: tiene prioridad sobre verde/rojo
    QSize sizeHint() const override { return QSize(m_diametro + 4, m_diametro + 4); }

protected:
    void paintEvent(QPaintEvent *) override;

private:
    int m_diametro;
    bool m_verde = false;
    bool m_apagado = false;
};

#endif // SEMAFOROWIDGET_H
