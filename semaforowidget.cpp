#include "semaforowidget.h"

#include <QPainter>
#include <QRadialGradient>

SemaforoWidget::SemaforoWidget(int diametro, QWidget *parent)
    : QWidget(parent), m_diametro(diametro)
{
    setFixedSize(sizeHint());
}

void SemaforoWidget::setVerde(bool verde)
{
    if (verde == m_verde)
        return;
    m_verde = verde;
    setToolTip(verde ? "OK" : "Falla / sin datos");
    update();   // pide a Qt que vuelva a llamar a paintEvent
}

void SemaforoWidget::setApagado(bool apagado)
{
    if (apagado == m_apagado)
        return;
    m_apagado = apagado;
    setToolTip(apagado ? "No instalado" : (m_verde ? "OK" : "Falla / sin datos"));
    update();
}

void SemaforoWidget::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);

    const QRectF r(2, 2, m_diametro, m_diametro);
    const QColor base = m_apagado ? QColor(170, 170, 170) : m_verde ? QColor(30, 190, 70) : QColor(220, 40, 40);

    // Degradado: brillo arriba a la izquierda para que parezca una luz
    QRadialGradient g(r.left() + r.width() * 0.35, r.top() + r.height() * 0.35, r.width() * 0.65);
    g.setColorAt(0.0, base.lighter(170));
    g.setColorAt(0.6, base);
    g.setColorAt(1.0, base.darker(150));

    p.setPen(QPen(QColor(40, 40, 40), 1));
    p.setBrush(g);
    p.drawEllipse(r);
}
