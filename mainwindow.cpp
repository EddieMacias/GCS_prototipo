#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include "fuentesmapa.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // Punto inicial del mapa (cámbialo por la zona donde trabajarás)
    ui->mapa->centrarEn(4.7305555555556, -74.263888888889);

    //ui->mapa->setFuente(catalogoMapas().at(0));   // PRUEBA: ficha nº 1 = Esri satélite

    connect(ui->btnArriba,    &QPushButton::clicked, this, &MainWindow::moverArriba);
    connect(ui->btnAbajo,     &QPushButton::clicked, this, &MainWindow::moverAbajo);
    connect(ui->btnIzquierda, &QPushButton::clicked, this, &MainWindow::moverIzquierda);
    connect(ui->btnDerecha,   &QPushButton::clicked, this, &MainWindow::moverDerecha);
    connect(ui->btnZoomMas,   &QPushButton::clicked, this, &MainWindow::acercar);
    connect(ui->btnZoomMenos, &QPushButton::clicked, this, &MainWindow::alejar);


    // Cuando el mapa cambie de zoom (botones o rueda), mostrarlo abajo
    connect(ui->mapa, &MapWidget::zoomCambiado, this, [this](int zoom)
    {
        statusBar()->showMessage(QString("Zoom: %1").arg(zoom), 2000);
    });

    // Llenar el combo con todas las fichas del catálogo, en el mismo orden
    ui->cmbFuente->clear();
    for (const FuenteMapa &fuente : catalogoMapas())
        ui->cmbFuente->addItem(fuente.nombre);

    // Al elegir una opción, usar la ficha que está en la MISMA posición del catálogo
    connect(ui->cmbFuente, &QComboBox::currentIndexChanged, this, [this](int indice) {
        if (indice >= 0)
            ui->mapa->setFuente(catalogoMapas().at(indice));
    });

}



MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::moverArriba()
{
    ui->mapa->mover(0, -100);
}

void MainWindow::moverAbajo()
{
    ui->mapa->mover(0, 100);
}

void MainWindow::moverIzquierda()
{
    ui->mapa->mover(-100, 0);
}

void MainWindow::moverDerecha()
{
    ui->mapa->mover(100, 0);
}

void MainWindow::acercar()
{
    ui->mapa->acercar();
}

void MainWindow::alejar()
{
    ui->mapa->alejar();
}
