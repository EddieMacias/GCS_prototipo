#include "estilocompacto.h"
#include "logindialog.h"
#include "mainwindow.h"

#include <QApplication>
#include <QScreen>
#include <QSettings>
#include <algorithm>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    // Nombre de la organización y de la app: QSettings guarda aquí los usuarios y ajustes
    QApplication::setOrganizationName("GRIFO");
    QApplication::setApplicationName("miniGcs");

    // Interfaz compacta (por defecto): letra 1 punto menor y menos espacio entre controles.
    // Para volver a la normal: ajuste "interfaz/compacta" = false.
    if (QSettings().value("interfaz/compacta", true).toBool()) {
        QApplication::setStyle(new EstiloCompacto);   // envuelve el estilo nativo del sistema
        QFont letra = QApplication::font();
        if (letra.pointSizeF() > 10)
            letra.setPointSizeF(letra.pointSizeF() - 1);
        QApplication::setFont(letra);
    }

    // 1) Pantalla de inicio con login: la app no sigue hasta que el usuario entra
    LoginDialog login;
    if (login.exec() != QDialog::Accepted)
        return 0;   // pulsó "Salir"

    // 2) Ventana principal
    MainWindow w;
    w.setUsuario(login.usuario());
    // Tamaño inicial según la pantalla: el 92 % del espacio útil (sin el menú ni el Dock), centrada.
    // En pantallas grandes no pasa de 1600 x 1000, que es cómodo para trabajar.
    const QRect util = w.screen()->availableGeometry();
    const QSize tam((std::min)(1600, int(util.width() * 0.92)), (std::min)(1000, int(util.height() * 0.92)));
    w.resize(tam);
    w.move(util.center() - QPoint(tam.width() / 2, tam.height() / 2));
    w.show();
    return QApplication::exec();
}
