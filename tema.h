#ifndef TEMA_H
#define TEMA_H

#include <QColor>
#include <QString>

class QApplication;
class QPushButton;

// Tema visual de GRIFO: oscuro (por defecto, paleta acordada) o claro (para trabajar al sol).
// Regla: el cian es solo para navegación, foco y acciones; verde, ámbar y rojo, solo para estados.
// Se elige en el menú GRIFO y se aplica al volver a abrir la aplicación.
namespace Tema {

enum Rol {
    Fondo,        // fondo principal
    Panel,        // recuadros
    Superficie,   // campos y superficies elevadas
    Borde,        // bordes y separadores
    Texto,        // texto principal
    TextoSec,     // texto secundario
    Acento,       // navegación, foco, acción principal
    Seleccion,    // selección activa
    Ok,           // estado normal / conectado
    Precaucion,   // estado de precaución
    Error,        // estado de error / crítico
    Info          // información
};

bool oscuro();
void guardarOscuro(bool oscuro);   // se aplica al reiniciar

QColor color(Rol rol);
QString hex(Rol rol);                                         // "#36B8C4"
QString span(Rol rol, const QString &texto, bool negrita = false);   // texto HTML coloreado

// Botón de acción principal (relleno cian en el tema oscuro)
void marcarPrimario(QPushButton *boton);

// Paleta, estilo y hoja de estilo global. Llamar una vez en main(), antes de crear ventanas.
void aplicar(QApplication &app);

} // namespace Tema

#endif // TEMA_H
