#ifndef VISTAVIDEO_H
#define VISTAVIDEO_H

#include <QImage>
#include <QWidget>

// Lienzo del video: dibuja el último cuadro con su proporción (bandas negras si no encaja)
// y, encima, un HUD con los datos del vehículo. Sin video muestra un aviso centrado.
class VistaVideo : public QWidget
{
    Q_OBJECT
public:
    explicit VistaVideo(QWidget *parent = nullptr);

    void setCuadro(const QImage &cuadro);
    void limpiar(const QString &aviso);
    const QImage &cuadro() const { return m_cuadro; }

    void setHudVisible(bool visible);
    // Textos del HUD: arriba a la izquierda (modo) y la fila de abajo (rumbo, velocidad...)
    void setHud(const QString &arriba, const QStringList &abajo, bool viejo);

    // La imagen tal como se ve (con el HUD), para las capturas
    QImage imagenConHud() const;

signals:
    void dobleClic();

protected:
    void paintEvent(QPaintEvent *event) override;
    void mouseDoubleClickEvent(QMouseEvent *event) override;

private:
    void pintar(QPainter &p, const QRect &zona) const;

    QImage m_cuadro;
    QString m_aviso;
    bool m_hud = true;
    QString m_hudArriba;
    QStringList m_hudAbajo;
    bool m_hudViejo = true;
};

#endif // VISTAVIDEO_H
