#ifndef NAVEGACION_H
#define NAVEGACION_H

#include <QPixmap>
#include <QVector>
#include <QWidget>

class QLabel;
class QStackedWidget;
class QTabBar;
class QToolButton;

// Iconos de línea dibujados con QPainter (sin archivos ni módulos extra)
namespace Iconos {
enum Tipo { Preparacion, Planificacion, Verificacion, Vuelo, Analisis, Enlace, Gnss, Bateria, Vehiculo };
QPixmap dibujar(Tipo tipo, const QColor &color, int tam);
}

// Indicador de la barra superior: icono + título + "● valor" con color de estado
class ChipEstado : public QWidget
{
    Q_OBJECT
public:
    ChipEstado(Iconos::Tipo icono, const QString &titulo, QWidget *parent = nullptr);
    void setEstado(const QString &valor, const QColor &color, const QString &ayuda = QString());
    void setCompacto(bool compacto);   // solo icono y valor
    void setClicable(bool clicable);   // cursor de mano; emite clicado() al pulsar

signals:
    void clicado();

protected:
    void mouseReleaseEvent(QMouseEvent *event) override;

private:
    bool m_clicable = false;
    QLabel *m_icono, *m_titulo, *m_valor;
};

// Armazón de la ventana: barra superior (logo y estados) + menú lateral con 5 secciones.
// Cada sección tiene sus páginas (las pestañas de antes) en una fila de pestañas.
class Navegacion : public QWidget
{
    Q_OBJECT
public:
    enum Seccion { Preparacion, Planificacion, Verificacion, Vuelo, Analisis, NumSecciones };

    explicit Navegacion(QWidget *parent = nullptr);

    // Añade una página (con desplazamiento si no cabe) y la devuelve
    QWidget *agregar(Seccion seccion, QWidget *contenido, const QString &titulo);
    void irA(QWidget *pagina);
    void irASeccion(int seccion);
    QWidget *paginaActual() const;

    ChipEstado *chipEnlace() const { return m_chips[0]; }
    ChipEstado *chipGnss() const { return m_chips[1]; }
    ChipEstado *chipBateria() const { return m_chips[2]; }
    ChipEstado *chipVehiculo() const { return m_chips[3]; }   // nombre y tipo del vehículo activo

protected:
    void resizeEvent(QResizeEvent *event) override;

private:
    struct InfoSeccion {
        QToolButton *boton = nullptr;
        QWidget *pagina = nullptr;     // título + pestañas + páginas
        QTabBar *pestanas = nullptr;
        QStackedWidget *paginas = nullptr;
    };
    void ajustarAncho();

    QVector<InfoSeccion> m_secciones;
    QStackedWidget *m_pila = nullptr;
    QWidget *m_lateral = nullptr;
    QLabel *m_subtitulo = nullptr;
    QVector<ChipEstado *> m_chips;
    bool m_compacto = false;
};

#endif // NAVEGACION_H
