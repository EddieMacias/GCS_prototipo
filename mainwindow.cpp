#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include "fuentesmapa.h"
#include "plataformawidget.h"
#include <QTabWidget>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // Pestañas: "Misión" (todo lo que ya teníamos) y "Plataforma UGV"
    QWidget *contenidoMision = takeCentralWidget();   // quitarlo de la ventana SIN borrarlo
    auto *pestanas = new QTabWidget(this);
    pestanas->addTab(contenidoMision, "Misión");
    pestanas->addTab(new PlataformaWidget(pestanas), "Plataforma UGV");
    setCentralWidget(pestanas);


    // Punto inicial del mapa (cámbialo por la zona donde trabajarás)
    ui->mapa->centrarEn(4.7305555555556, -74.263888888889);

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

    // Coordenadas bajo el cursor
    connect(ui->mapa, &MapWidget::cursorMovido, this, [this](double lat, double lon) {
        ui->lblCursor->setText(QString("Cursor: %1, %2").arg(lat, 0, 'f', 6).arg(lon, 0, 'f', 6));
    });

    // Clic en el mapa
    connect(ui->mapa, &MapWidget::puntoSeleccionado, this, [this](double lat, double lon) {
        ui->lblClic->setText(QString("Último clic: %1, %2").arg(lat, 0, 'f', 6).arg(lon, 0, 'f', 6));
    });

    // Cada clic en el mapa añade un punto
    connect(ui->mapa, &MapWidget::puntoSeleccionado, this, &MainWindow::agregarPunto);

    // Configurar la tabla de puntos
    ui->tblPuntos->setColumnCount(3);
    ui->tblPuntos->setHorizontalHeaderLabels({"#", "Latitud", "Longitud"});
    ui->tblPuntos->verticalHeader()->hide();                              // ocultar los números de fila de Qt
    ui->tblPuntos->setSelectionBehavior(QAbstractItemView::SelectRows);   // un clic selecciona la fila entera
    ui->tblPuntos->setEditTriggers(QAbstractItemView::NoEditTriggers);    // de momento, no editable
    ui->tblPuntos->horizontalHeader()->setStretchLastSection(true);       // la última columna ocupa el resto

    connect(ui->btnBorrarPunto, &QPushButton::clicked, this, &MainWindow::borrarPunto);
    connect(ui->btnLimpiar, &QPushButton::clicked, this, &MainWindow::limpiarPuntos);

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


// ---------- Puntos de la misión ----------

void MainWindow::agregarPunto(double lat, double lon)
{
    PuntoMision punto;
    punto.lat = lat;
    punto.lon = lon;
    m_puntos.append(punto);   // 1) cambiar los datos
    actualizarTabla();        // 2) mostrar los datos
}

void MainWindow::borrarPunto()
{
    const int fila = ui->tblPuntos->currentRow();   // fila seleccionada (−1 si no hay ninguna)
    if (fila < 0)
        return;
    m_puntos.removeAt(fila);
    actualizarTabla();
}

void MainWindow::limpiarPuntos()
{
    m_puntos.clear();
    actualizarTabla();
}

void MainWindow::actualizarTabla()
{
    // Volver a escribir la tabla entera a partir de m_puntos
    ui->tblPuntos->setRowCount(m_puntos.size());
    for (int i = 0; i < m_puntos.size(); ++i) {
        const PuntoMision &punto = m_puntos[i];
        ui->tblPuntos->setItem(i, 0, new QTableWidgetItem(QString::number(i + 1)));
        ui->tblPuntos->setItem(i, 1, new QTableWidgetItem(QString::number(punto.lat, 'f', 6)));
        ui->tblPuntos->setItem(i, 2, new QTableWidgetItem(QString::number(punto.lon, 'f', 6)));
    }
    // Y que el mapa dibuje los mismos puntos
    ui->mapa->setPuntos(m_puntos);
}
