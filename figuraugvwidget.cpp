#include "figuraugvwidget.h"

#include <QDialog>
#include <QDialogButtonBox>
#include <QLabel>
#include <QGuiApplication>
#include <QPainter>
#include <QScreen>
#include <QVBoxLayout>
#include <algorithm>

namespace {
// Muestra una imagen ajustada al tamaño del widget, sin deformarla (para la lámina de ayuda)
class ImagenAjustada : public QWidget
{
public:
    explicit ImagenAjustada(const QPixmap &imagen, QWidget *padre = nullptr) : QWidget(padre), m_imagen(imagen)
    {
        setMinimumSize(480, 320);
    }

protected:
    void paintEvent(QPaintEvent *) override
    {
        QPainter p(this);
        p.fillRect(rect(), QColor(13, 17, 23));   // mismo fondo oscuro de la lámina
        p.setRenderHint(QPainter::SmoothPixmapTransform);
        const QSizeF tam = QSizeF(m_imagen.size()).scaled(size(), Qt::KeepAspectRatio);
        p.drawPixmap(QRectF(QPointF((width() - tam.width()) / 2, (height() - tam.height()) / 2), tam),
                     m_imagen, m_imagen.rect());
    }

private:
    QPixmap m_imagen;
};
}

FiguraUgvWidget::FiguraUgvWidget(QWidget *parent)
    : QWidget{parent}
    , m_plano(":/imagenes/ugv_plano.png")
{
    setMinimumSize(360, 240);

    // Botón de ayuda "?" en la esquina superior derecha de la figura
    m_btnAyuda = new QToolButton(this);
    m_btnAyuda->setText("?");
    m_btnAyuda->setToolTip("Ver la geometría completa del UGV (vistas y dimensiones)");
    m_btnAyuda->setFixedSize(30, 30);
    m_btnAyuda->setCursor(Qt::PointingHandCursor);
    m_btnAyuda->setStyleSheet("QToolButton { background: rgba(255,255,255,220); border: 1px solid #888; border-radius: 15px;"
                              " font-size: 16px; font-weight: bold; color: #1b5e20; }"
                              "QToolButton:hover { background: white; }");
    connect(m_btnAyuda, &QToolButton::clicked, this, [this] { mostrarGeometria(this); });
}

void FiguraUgvWidget::setDimensiones(double largoMm, double anchoMm, double altoMm)
{
    m_largo = largoMm;
    m_ancho = anchoMm;
    m_alto = altoMm;
    update();   // redibujar con las medidas nuevas
}

void FiguraUgvWidget::resizeEvent(QResizeEvent *event)
{
    QWidget::resizeEvent(event);
    m_btnAyuda->move(width() - m_btnAyuda->width() - 8, 8);   // esquina superior derecha
}

void FiguraUgvWidget::mostrarGeometria(QWidget *padre)
{
    QDialog d(padre);
    d.setWindowTitle("Geometría del UGV · vistas y dimensiones");
    auto *capa = new QVBoxLayout(&d);
    capa->addWidget(new ImagenAjustada(QPixmap(":/imagenes/ugv_geometria.png"), &d), 1);
    auto *nota = new QLabel("Lámina de referencia. Las medidas que usa GRIFO (figura, simulador y mapa) son las del "
                            "formulario de la pestaña Plataforma UGV.", &d);
    nota->setWordWrap(true);
    nota->setStyleSheet("color: gray");
    capa->addWidget(nota);
    auto *botones = new QDialogButtonBox(QDialogButtonBox::Close, &d);
    QObject::connect(botones, &QDialogButtonBox::rejected, &d, &QDialog::reject);
    capa->addWidget(botones);
    // Tamaño: el 85 % de la pantalla, sin pasar de la resolución de la lámina
    const QRect util = (padre ? padre->screen() : QGuiApplication::primaryScreen())->availableGeometry();
    d.resize((std::min)(int(util.width() * 0.85), 1600), (std::min)(int(util.height() * 0.85), 1120));
    d.exec();
}

// Rectángulo donde cabe la imagen sin deformarla, centrada en el recuadro.
// El resto del recuadro se pinta del mismo azul que el borde del plano, así la figura
// ocupa toda la columna (todo el alto disponible) sin franjas vacías.
QRectF FiguraUgvWidget::zonaImagen() const
{
    const double escala = (std::min)(width() / double(m_plano.width()), height() / double(m_plano.height()));
    const QSizeF tam(m_plano.width() * escala, m_plano.height() * escala);
    return QRectF(QPointF((width() - tam.width()) / 2.0, (height() - tam.height()) / 2.0), tam);
}

void FiguraUgvWidget::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);
    p.setRenderHint(QPainter::SmoothPixmapTransform);

    // 1) Fondo azul del plano en todo el recuadro, con una cuadrícula suave como la del plano
    static const QColor kAzulPlano(9, 26, 34);          // mismo fondo que la imagen
    p.fillRect(rect(), kAzulPlano);
    p.setPen(QPen(QColor(54, 184, 196, 38), 1));        // cuadrícula cian suave
    const int paso = 24;
    for (int x = width() / 2 % paso; x < width(); x += paso)
        p.drawLine(x, 0, x, height());
    for (int y = height() / 2 % paso; y < height(); y += paso)
        p.drawLine(0, y, width(), y);

    // 2) El rectángulo donde cabe la imagen sin deformarla
    const QRectF zona = zonaImagen();

    // 3) La imagen del plano (se le borraron los textos de las medidas)
    p.drawPixmap(zona, m_plano, m_plano.rect());

    // 4) Las cotas, en el mismo lugar donde estaban en el plano original: así siempre muestran
    //    las medidas del formulario. Posición en fracciones de la imagen (0..1) y ángulo del texto.
    dibujarCota(p, zona, 0.0622, 0.5282, -90.0, m_alto);  // alto  (vertical, a la izquierda)
    dibujarCota(p, zona, 0.2292, 0.8619, 0.0, m_ancho);   // ancho (cota delantera)
    dibujarCota(p, zona, 0.7771, 0.7945, 0.0, m_largo);   // largo (cota lateral)
}

void FiguraUgvWidget::dibujarCota(QPainter &p, const QRectF &zonaImagen, double fx, double fy,
                                  double anguloGrados, double valorMm)
{
    // Punto de la cota dentro de la imagen ya escalada
    const QPointF centro(zonaImagen.left() + fx * zonaImagen.width(),
                         zonaImagen.top() + fy * zonaImagen.height());

    // Tamaño de letra proporcional a la imagen (en el original medía unos 30 px)
    QFont fuente = p.font();
    fuente.setPixelSize((std::max)(9, int(30.0 * zonaImagen.width() / m_plano.width())));
    p.setFont(fuente);

    const QString texto = QString("%1 mm").arg(valorMm, 0, 'f', 0);

    p.save();                    // guardar el estado (posición, giro) del pincel
    p.translate(centro);         // mover el origen al punto de la cota
    p.rotate(anguloGrados);      // girar el "papel" para escribir inclinado
    const QRectF caja(-120, -24, 240, 48);
    p.setPen(QColor(235, 242, 255));
    p.drawText(caja, Qt::AlignCenter, texto);
    p.restore();                 // volver al estado guardado
}
