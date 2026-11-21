#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "puntomision.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private slots:
    void moverArriba();
    void moverAbajo();
    void moverIzquierda();
    void moverDerecha();
    void acercar();
    void alejar();

    void agregarPunto(double lat, double lon);
    void borrarPunto();
    void limpiarPuntos();

private:


private:
    Ui::MainWindow *ui;

    void actualizarTabla();
    QList<PuntoMision> m_puntos;   // LA lista de puntos de la misión (la única "verdad")
};
#endif // MAINWINDOW_H
