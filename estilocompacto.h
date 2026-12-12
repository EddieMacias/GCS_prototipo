#ifndef ESTILOCOMPACTO_H
#define ESTILOCOMPACTO_H

#include <QProxyStyle>

// Interfaz más compacta para que cada pestaña quepa sin tanto desplazamiento:
// menos margen dentro de los recuadros y menos espacio entre controles.
// Mantiene el aspecto nativo (macOS / Windows): solo cambia distancias.
// Se aplica en main.cpp junto con una letra 1 punto más pequeña.
class EstiloCompacto : public QProxyStyle
{
public:
    using QProxyStyle::QProxyStyle;

    int pixelMetric(PixelMetric m, const QStyleOption *opcion = nullptr, const QWidget *widget = nullptr) const override
    {
        switch (m) {
        case PM_LayoutLeftMargin:
        case PM_LayoutRightMargin:
            return 8;
        case PM_LayoutTopMargin:
        case PM_LayoutBottomMargin:
            return 6;
        case PM_LayoutHorizontalSpacing:
            return 6;
        case PM_LayoutVerticalSpacing:
            return 4;
        default:
            return QProxyStyle::pixelMetric(m, opcion, widget);
        }
    }

    // macOS calcula el espacio entre controles aquí (no con PM_Layout*Spacing)
    int layoutSpacing(QSizePolicy::ControlType c1, QSizePolicy::ControlType c2, Qt::Orientation orientacion,
                      const QStyleOption *opcion = nullptr, const QWidget *widget = nullptr) const override
    {
        Q_UNUSED(c1);
        Q_UNUSED(c2);
        Q_UNUSED(opcion);
        Q_UNUSED(widget);
        return orientacion == Qt::Horizontal ? 6 : 4;
    }
};

#endif // ESTILOCOMPACTO_H
