#include "vistavideo.h"

#include <QDateTime>
#include <QFontMetrics>
#include <QPainter>
#include <QPainterPath>

namespace {
// Colores de la paleta acordada (tema oscuro): paneles del HUD y texto
const QColor kPanel(17, 24, 32, 200);
const QColor kBorde(52, 67, 79, 230);
const QColor kTexto(0xE6, 0xED, 0xF2);
const QColor kTextoSec(0x9B, 0xAA, 0xB5);
const QColor kRojo(0xE5, 0x6B, 0x6F);
}

VistaVideo::VistaVideo(QWidget *parent)
    : QWidget(parent)
{
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    setMinimumSize(320, 180);
    setAttribute(Qt::WA_OpaquePaintEvent);
}

void VistaVideo::setCuadro(const QImage &cuadro)
{
    m_cuadro = cuadro;
    update();
}

void VistaVideo::limpiar(const QString &aviso)
{
    m_cuadro = QImage();
    m_aviso = aviso;
    update();
}

void VistaVideo::setHudVisible(bool visible)
{
    m_hud = visible;
    update();
}

void VistaVideo::setHud(const QString &arriba, const QStringList &abajo, bool viejo)
{
    m_hudArriba = arriba;
    m_hudAbajo = abajo;
    m_hudViejo = viejo;
    update();
}

void VistaVideo::mouseDoubleClickEvent(QMouseEvent *)
{
    emit dobleClic();
}

void VistaVideo::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    pintar(p, rect());
}

QImage VistaVideo::imagenConHud() const
{
    if (m_cuadro.isNull())
        return QImage();
    QImage salida = m_cuadro.convertToFormat(QImage::Format_RGB32);
    QPainter p(&salida);
    pintar(p, salida.rect());
    return salida;
}

void VistaVideo::pintar(QPainter &p, const QRect &zona) const
{
    p.setRenderHint(QPainter::Antialiasing);
    p.setRenderHint(QPainter::SmoothPixmapTransform);
    p.fillRect(zona, Qt::black);

    // 1) El cuadro, centrado y con su proporción
    QRect video = zona;
    if (!m_cuadro.isNull()) {
        const QSize tam = m_cuadro.size().scaled(zona.size(), Qt::KeepAspectRatio);
        video = QRect(QPoint(0, 0), tam);
        video.moveCenter(zona.center());
        p.drawImage(video, m_cuadro);
    } else {
        // Sin video: la imagen "SIN SEÑAL DE VIDEO" sobre su mismo fondo, y el aviso en una pastilla abajo
        static const QImage sinVideo(":/imagenes/sin_video.jpg");
        p.fillRect(zona, QColor(3, 24, 33));
        QRect img(QPoint(0, 0), sinVideo.size().scaled(zona.size(), Qt::KeepAspectRatio));
        img.moveCenter(zona.center());
        p.drawImage(img, sinVideo);
        if (!m_aviso.isEmpty()) {
            const QFontMetrics fm(p.font());
            QRect pastilla(0, 0, fm.horizontalAdvance(m_aviso) + 24, fm.height() + 10);
            pastilla.moveCenter(QPoint(zona.center().x(), zona.bottom() - pastilla.height()));
            p.setPen(Qt::NoPen);
            p.setBrush(QColor(0, 0, 0, 170));
            p.drawRoundedRect(pastilla, pastilla.height() / 2.0, pastilla.height() / 2.0);
            p.setPen(kTextoSec);
            p.drawText(pastilla, Qt::AlignCenter, m_aviso);
        }
    }

    if (!m_hud || m_cuadro.isNull())
        return;   // sin video, solo el aviso centrado

    // 2) HUD: pastillas oscuras semitransparentes sobre el video
    QFont f = p.font();
    f.setPointSizeF(f.pointSizeF() + 1);
    f.setBold(true);
    p.setFont(f);
    const QFontMetrics fm(f);
    const int alto = fm.height() + 10, margen = 10;

    auto pastilla = [&](const QRect &r, const QString &texto, const QColor &color) {
        QPainterPath camino;
        camino.addRoundedRect(QRectF(r).adjusted(0.5, 0.5, -0.5, -0.5), 6, 6);
        p.fillPath(camino, kPanel);
        p.setPen(QPen(kBorde, 1));
        p.drawPath(camino);
        p.setPen(color);
        p.drawText(r, Qt::AlignCenter, texto);
    };

    // Arriba a la izquierda: modo del vehículo. Arriba a la derecha: hora local
    if (!m_hudArriba.isEmpty()) {
        const QRect r(video.left() + margen, video.top() + margen, fm.horizontalAdvance(m_hudArriba) + 20, alto);
        pastilla(r, m_hudArriba, kTexto);
    }
    const QString hora = QDateTime::currentDateTime().toString("HH:mm:ss");
    const int anchoHora = fm.horizontalAdvance(hora) + 20;
    pastilla(QRect(video.right() - margen - anchoHora, video.top() + margen, anchoHora, alto), hora, kTextoSec);

    // Abajo: fila de datos (rumbo, velocidad, waypoint), centrada
    if (!m_hudAbajo.isEmpty()) {
        const QString texto = m_hudAbajo.join("     ");
        const int ancho = (std::min)(fm.horizontalAdvance(texto) + 28, video.width() - 2 * margen);
        QRect r(0, video.bottom() - margen - alto, ancho, alto);
        r.moveLeft(video.center().x() - ancho / 2);
        pastilla(r, fm.elidedText(texto, Qt::ElideRight, ancho - 20), m_hudViejo ? kRojo : kTexto);
    }
}
