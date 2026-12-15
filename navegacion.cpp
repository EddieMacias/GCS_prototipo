#include "navegacion.h"
#include "tema.h"

#include <QApplication>
#include <QFrame>
#include <QHBoxLayout>
#include <QIcon>
#include <QLabel>
#include <QMouseEvent>
#include <QPainter>
#include <QPainterPath>
#include <QScreen>
#include <QScrollArea>
#include <QStackedWidget>
#include <QTabBar>
#include <QToolButton>
#include <QVBoxLayout>
#include <QtMath>

// ---------- Iconos ----------

QPixmap Iconos::dibujar(Tipo tipo, const QColor &color, int tam)
{
    const qreal dpr = qApp->devicePixelRatio();
    QPixmap px(QSize(tam, tam) * dpr);
    px.setDevicePixelRatio(dpr);
    px.fill(Qt::transparent);
    QPainter p(&px);
    p.setRenderHint(QPainter::Antialiasing);
    p.scale(tam / 24.0, tam / 24.0);   // se dibuja en una rejilla de 24 x 24
    p.setPen(QPen(color, 1.7, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
    p.setBrush(Qt::NoBrush);

    switch (tipo) {
    case Preparacion: {   // engranaje
        QPainterPath dientes;
        for (int i = 0; i < 8; ++i) {
            p.save();
            p.translate(12, 12);
            p.rotate(i * 45.0);
            p.drawLine(QPointF(0, -7.2), QPointF(0, -9.8));
            p.restore();
        }
        p.drawEllipse(QPointF(12, 12), 7, 7);
        p.drawEllipse(QPointF(12, 12), 3, 3);
        break;
    }
    case Planificacion:   // mapa plegado
        p.drawPolygon(QPolygonF({{3, 6}, {9, 4}, {15, 6}, {21, 4}, {21, 18}, {15, 20}, {9, 18}, {3, 20}}));
        p.drawLine(QPointF(9, 4), QPointF(9, 18));
        p.drawLine(QPointF(15, 6), QPointF(15, 20));
        break;
    case Verificacion:   // círculo con visto bueno
        p.drawEllipse(QPointF(12, 12), 9, 9);
        p.drawPolyline(QPolygonF({{7.8, 12.2}, {10.7, 15}, {16.3, 9.2}}));
        break;
    case Vuelo:   // brújula: sección «Navegación», sirve igual para el UGV y el cuadricóptero
        p.drawEllipse(QPointF(12, 12), 9, 9);
        p.drawPolygon(QPolygonF({{15.5, 8.5}, {13.4, 13.4}, {8.5, 15.5}, {10.6, 10.6}}));
        p.setBrush(color);
        p.drawEllipse(QPointF(12, 12), 1.1, 1.1);
        break;
    case Analisis:   // barras
        p.drawRoundedRect(QRectF(4, 13, 3.4, 7), 1, 1);
        p.drawRoundedRect(QRectF(10.3, 8, 3.4, 12), 1, 1);
        p.drawRoundedRect(QRectF(16.6, 4, 3.4, 16), 1, 1);
        break;
    case Enlace:   // antena con ondas
        p.setBrush(color);
        p.drawEllipse(QPointF(12, 10), 1.6, 1.6);
        p.setBrush(Qt::NoBrush);
        p.drawLine(QPointF(12, 12), QPointF(12, 21));
        p.drawArc(QRectF(7.5, 5.5, 9, 9), 135 * 16, 90 * 16);
        p.drawArc(QRectF(7.5, 5.5, 9, 9), -45 * 16, 90 * 16);
        p.drawArc(QRectF(4, 2, 16, 16), 140 * 16, 80 * 16);
        p.drawArc(QRectF(4, 2, 16, 16), -40 * 16, 80 * 16);
        break;
    case Gnss: {   // satélite con paneles y señal
        p.save();
        p.translate(13, 11);
        p.rotate(45);
        p.drawRect(QRectF(-2.5, -3.5, 5, 7));
        p.drawRect(QRectF(-10, -2.5, 5.5, 5));
        p.drawRect(QRectF(4.5, -2.5, 5.5, 5));
        p.drawLine(QPointF(-4.5, 0), QPointF(-2.5, 0));
        p.drawLine(QPointF(2.5, 0), QPointF(4.5, 0));
        p.restore();
        p.drawArc(QRectF(-1, 13, 10, 10), 0, 90 * 16);
        p.drawArc(QRectF(-5, 9, 18, 18), 5 * 16, 80 * 16);
        break;
    }
    case Bateria:
        p.drawRoundedRect(QRectF(2, 7, 17, 10), 2, 2);
        p.setBrush(color);
        p.drawRect(QRectF(19.5, 10, 2, 4));
        p.drawRoundedRect(QRectF(4, 9, 9, 6), 1, 1);
        break;
    case Vehiculo:   // rover visto de lado: chasis, mástil y dos ruedas
        p.drawRoundedRect(QRectF(3, 9, 18, 6), 2, 2);
        p.drawLine(QPointF(15, 9), QPointF(15, 4));
        p.drawLine(QPointF(13, 4), QPointF(17, 4));
        p.drawEllipse(QPointF(7, 18), 2.6, 2.6);
        p.drawEllipse(QPointF(17, 18), 2.6, 2.6);
        break;
    }
    return px;
}

// ---------- Indicador de estado ----------

ChipEstado::ChipEstado(Iconos::Tipo icono, const QString &titulo, QWidget *parent)
    : QWidget(parent)
{
    auto *fila = new QHBoxLayout(this);
    fila->setContentsMargins(10, 0, 10, 0);
    fila->setSpacing(8);
    m_icono = new QLabel(this);
    m_icono->setPixmap(Iconos::dibujar(icono, Tema::color(Tema::Acento), 26));
    auto *col = new QVBoxLayout;
    col->setSpacing(0);
    m_titulo = new QLabel(titulo, this);
    m_titulo->setStyleSheet(QString("color:%1; font-weight:bold").arg(Tema::hex(Tema::Texto)));
    m_valor = new QLabel(this);
    col->addWidget(m_titulo);
    col->addWidget(m_valor);
    fila->addWidget(m_icono);
    fila->addLayout(col);
    setEstado("—", Tema::color(Tema::TextoSec));
}

void ChipEstado::setEstado(const QString &valor, const QColor &color, const QString &ayuda)
{
    const QString html = QString("<span style='color:%1'>●</span> <span style='color:%2'>%3</span>")
                             .arg(color.name(), color.name(), valor.toHtmlEscaped());
    if (m_valor->text() != html)
        m_valor->setText(html);
    setToolTip(ayuda);
}

void ChipEstado::setCompacto(bool compacto)
{
    m_titulo->setVisible(!compacto);
}

void ChipEstado::setClicable(bool clicable)
{
    m_clicable = clicable;
    setCursor(clicable ? Qt::PointingHandCursor : Qt::ArrowCursor);
}

void ChipEstado::mouseReleaseEvent(QMouseEvent *event)
{
    if (m_clicable && event->button() == Qt::LeftButton && rect().contains(event->position().toPoint()))
        emit clicado();
    QWidget::mouseReleaseEvent(event);
}

// ---------- Armazón ----------

namespace {
QFrame *separadorVertical(QWidget *padre)
{
    auto *l = new QFrame(padre);
    l->setFrameShape(QFrame::VLine);
    l->setFixedWidth(1);
    l->setStyleSheet(QString("background:%1; border:none").arg(Tema::hex(Tema::Borde)));
    return l;
}

QPixmap logoTenido(int alto)
{
    // El emblema es blanco con transparencia: se tiñe con el color del texto del tema
    const QImage original(":/imagenes/logo_grifo.png");
    const qreal dpr = qApp->devicePixelRatio();
    QImage img = original.scaledToHeight(int(alto * dpr), Qt::SmoothTransformation)
                     .convertToFormat(QImage::Format_ARGB32_Premultiplied);
    QPainter p(&img);
    p.setCompositionMode(QPainter::CompositionMode_SourceIn);
    p.fillRect(img.rect(), Tema::color(Tema::Texto));
    p.end();
    QPixmap px = QPixmap::fromImage(img);
    px.setDevicePixelRatio(dpr);
    return px;
}
} // namespace

Navegacion::Navegacion(QWidget *parent)
    : QWidget(parent)
{
    const QString fondo = Tema::hex(Tema::Fondo), borde = Tema::hex(Tema::Borde);
    auto *raiz = new QVBoxLayout(this);
    raiz->setContentsMargins(0, 0, 0, 0);
    raiz->setSpacing(0);

    // 1) Barra superior: emblema, nombre, subtítulo y estados del sistema
    auto *barra = new QWidget(this);
    barra->setObjectName("barraSuperior");
    barra->setAttribute(Qt::WA_StyledBackground);
    barra->setStyleSheet(QString("#barraSuperior { background:%1; border-bottom:1px solid %2; }").arg(fondo, borde));
    barra->setFixedHeight(56);
    auto *filaBarra = new QHBoxLayout(barra);
    filaBarra->setContentsMargins(14, 4, 10, 4);
    filaBarra->setSpacing(12);
    auto *logo = new QLabel(barra);
    logo->setPixmap(logoTenido(42));
    auto *nombre = new QLabel("GRIFO", barra);
    QFont f = nombre->font();
    f.setPixelSize(26);
    f.setBold(true);
    f.setLetterSpacing(QFont::PercentageSpacing, 112);
    nombre->setFont(f);
    nombre->setStyleSheet(QString("color:%1").arg(Tema::hex(Tema::Texto)));
    m_subtitulo = new QLabel("Gestión Robótica Integrada de<br>Flotas Operativas tierra-aire", barra);
    m_subtitulo->setStyleSheet(QString("color:%1").arg(Tema::hex(Tema::TextoSec)));
    filaBarra->addWidget(logo);
    filaBarra->addWidget(nombre);
    filaBarra->addWidget(separadorVertical(barra));
    filaBarra->addWidget(m_subtitulo);
    filaBarra->addStretch(1);
    m_chips = {new ChipEstado(Iconos::Enlace, "Enlace", barra), new ChipEstado(Iconos::Gnss, "GNSS", barra),
               new ChipEstado(Iconos::Bateria, "Batería", barra), new ChipEstado(Iconos::Vehiculo, "Vehículo", barra)};
    // Orden en la barra: Vehículo | Enlace | GNSS | Batería (qué vehículo se opera, y luego su estado)
    const int orden[] = {3, 0, 1, 2};
    for (int i = 0; i < 4; ++i) {
        if (i > 0)
            filaBarra->addWidget(separadorVertical(barra));
        filaBarra->addWidget(m_chips[orden[i]]);
    }
    raiz->addWidget(barra);

    // 2) Cuerpo: menú lateral | sección actual
    auto *cuerpo = new QHBoxLayout;
    cuerpo->setSpacing(0);
    m_lateral = new QWidget(this);
    m_lateral->setObjectName("lateral");
    m_lateral->setAttribute(Qt::WA_StyledBackground);
    m_lateral->setStyleSheet(QString(
        "#lateral { background:%1; border-right:1px solid %2; }"
        "QToolButton#botonSeccion { color:%3; background:transparent; border:none; border-left:3px solid transparent;"
        " border-radius:0; padding:8px 12px; font-size:14px; text-align:left; }"
        "QToolButton#botonSeccion:hover { background:%4; color:%5; }"
        "QToolButton#botonSeccion:checked { background:%6; color:%7; font-weight:bold; border-left:3px solid %8; }")
                                 .arg(fondo, borde, Tema::hex(Tema::TextoSec), Tema::hex(Tema::Panel),
                                      Tema::hex(Tema::Texto), Tema::hex(Tema::Seleccion),
                                      Tema::oscuro() ? QString("#FFFFFF") : Tema::hex(Tema::Texto),
                                      Tema::hex(Tema::Acento)));
    auto *colLateral = new QVBoxLayout(m_lateral);
    colLateral->setContentsMargins(0, 12, 0, 12);
    colLateral->setSpacing(2);
    m_pila = new QStackedWidget(this);

    const struct { const char *nombre; Iconos::Tipo icono; } defs[NumSecciones] = {
        {"Preparación", Iconos::Preparacion}, {"Planificación", Iconos::Planificacion},
        {"Verificación", Iconos::Verificacion}, {"Navegación", Iconos::Vuelo}, {"Análisis", Iconos::Analisis}};
    for (int i = 0; i < NumSecciones; ++i) {
        InfoSeccion s;
        s.boton = new QToolButton(m_lateral);
        s.boton->setObjectName("botonSeccion");
        s.boton->setText(defs[i].nombre);
        s.boton->setToolTip(defs[i].nombre);
        QIcon icono;
        icono.addPixmap(Iconos::dibujar(defs[i].icono, Tema::color(Tema::TextoSec), 22), QIcon::Normal, QIcon::Off);
        icono.addPixmap(Iconos::dibujar(defs[i].icono, Tema::oscuro() ? QColor(Qt::white) : Tema::color(Tema::Texto), 22),
                        QIcon::Normal, QIcon::On);
        s.boton->setIcon(icono);
        s.boton->setIconSize(QSize(22, 22));
        s.boton->setCheckable(true);
        s.boton->setAutoExclusive(true);
        s.boton->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
        s.boton->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
        s.boton->setFixedHeight(44);
        s.boton->setCursor(Qt::PointingHandCursor);
        colLateral->addWidget(s.boton);
        connect(s.boton, &QToolButton::clicked, this, [this, i] { irASeccion(i); });

        // Página de la sección: título grande + pestañas en la misma fila, y debajo las páginas
        s.pagina = new QWidget(m_pila);
        auto *col = new QVBoxLayout(s.pagina);
        col->setContentsMargins(12, 6, 8, 4);
        col->setSpacing(4);
        auto *fila = new QHBoxLayout;
        fila->setSpacing(10);
        auto *ico = new QLabel(s.pagina);
        ico->setPixmap(Iconos::dibujar(defs[i].icono, Tema::color(Tema::Acento), 24));
        auto *titulo = new QLabel(defs[i].nombre, s.pagina);
        QFont ft = titulo->font();
        ft.setPixelSize(20);
        ft.setBold(true);
        titulo->setFont(ft);
        titulo->setStyleSheet(QString("color:%1").arg(Tema::hex(Tema::Texto)));
        s.pestanas = new QTabBar(s.pagina);
        s.pestanas->setObjectName(QString("pestanasSeccion%1").arg(i));
        s.pestanas->setDrawBase(false);
        s.pestanas->setExpanding(false);
        s.pestanas->setUsesScrollButtons(false);
        s.paginas = new QStackedWidget(s.pagina);
        connect(s.pestanas, &QTabBar::currentChanged, s.paginas, &QStackedWidget::setCurrentIndex);
        fila->addWidget(ico);
        fila->addWidget(titulo);
        fila->addSpacing(18);
        fila->addWidget(s.pestanas, 0, Qt::AlignBottom);
        fila->addStretch(1);
        auto *linea = new QFrame(s.pagina);
        linea->setFixedHeight(1);
        linea->setStyleSheet(QString("background:%1; border:none").arg(borde));
        col->addLayout(fila);
        col->addWidget(linea);
        col->addWidget(s.paginas, 1);
        m_pila->addWidget(s.pagina);
        m_secciones << s;
    }
    colLateral->addStretch(1);
    cuerpo->addWidget(m_lateral);
    cuerpo->addWidget(m_pila, 1);
    raiz->addLayout(cuerpo, 1);
    irASeccion(Preparacion);
    ajustarAncho();
}

QWidget *Navegacion::agregar(Seccion seccion, QWidget *contenido, const QString &titulo)
{
    InfoSeccion &s = m_secciones[seccion];
    auto *area = new QScrollArea(s.paginas);
    area->setWidget(contenido);
    area->setWidgetResizable(true);
    area->setFrameShape(QFrame::NoFrame);
    s.paginas->addWidget(area);
    s.pestanas->addTab(titulo);
    s.pestanas->setVisible(s.pestanas->count() > 1);   // una sola página: sin pestañas
    return area;
}

void Navegacion::irASeccion(int seccion)
{
    if (seccion < 0 || seccion >= m_secciones.size())
        return;
    m_secciones[seccion].boton->setChecked(true);
    m_pila->setCurrentIndex(seccion);
}

void Navegacion::irA(QWidget *pagina)
{
    for (int i = 0; i < m_secciones.size(); ++i) {
        const int j = m_secciones[i].paginas->indexOf(pagina);
        if (j >= 0) {
            m_secciones[i].pestanas->setCurrentIndex(j);
            m_secciones[i].paginas->setCurrentIndex(j);
            irASeccion(i);
            return;
        }
    }
}

QWidget *Navegacion::paginaActual() const
{
    const InfoSeccion &s = m_secciones[m_pila->currentIndex()];
    return s.paginas->currentWidget();
}

void Navegacion::resizeEvent(QResizeEvent *event)
{
    QWidget::resizeEvent(event);
    ajustarAncho();
}

void Navegacion::ajustarAncho()
{
    // Pantalla estrecha: menú lateral solo con iconos, sin subtítulo ni títulos de los estados
    const bool compacto = width() < 1450;
    if (compacto == m_compacto && m_lateral->width() > 0)
        return;
    m_compacto = compacto;
    for (InfoSeccion &s : m_secciones)
        s.boton->setToolButtonStyle(compacto ? Qt::ToolButtonIconOnly : Qt::ToolButtonTextBesideIcon);
    m_lateral->setFixedWidth(compacto ? 58 : 184);
    m_subtitulo->setVisible(!compacto);
    for (ChipEstado *c : m_chips)
        c->setCompacto(compacto);
}
