#include "mainwindow.h"
#include "./ui_mainwindow.h"

#include "camarawidget.h"
#include "logwidget.h"
#include "navegacion.h"
#include "tema.h"
#include "comunicacioneswidget.h"
#include "fuentesmapa.h"
#include "graficaswidget.h"
#include "operacionwidget.h"
#include "plataformauavwidget.h"
#include "plataformawidget.h"
#include "logindialog.h"
#include "checklistmision.h"
#include "saludsistema.h"
#include "checklistwidget.h"
#include "saludsistemawidget.h"
#include "semaforowidget.h"
#include "sintonizacionganancias.h"
#include "sintonizacionwidget.h"
#include "simuladorugv.h"
#include "slamwidget.h"
#include "telemetriavehiculo.h"
#include "ubicacionpc.h"

#include <QBoxLayout>
#include <QCloseEvent>
#include <QCheckBox>
#include <QComboBox>
#include <QDoubleSpinBox>
#include <QSpinBox>
#include <QCryptographicHash>
#include <QGroupBox>
#include <QMenu>
#include <QPushButton>
#include <QDateTime>
#include <QFileDialog>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QInputDialog>
#include <QLineEdit>
#include <QMessageBox>
#include <QStandardPaths>
#include <QLabel>
#include <QSettings>
#include <QFile>
#include <QSaveFile>
#include <QFileInfo>
#include <QFrame>
#include <QtMath>   // M_PI también en Windows (MSVC)
#include <cmath>
#include <QScrollArea>
#include <QTabWidget>
#include <QTimer>
#include <QVBoxLayout>
#include <limits>

namespace {
// Punto inicial de los mapas: Madrid, Cundinamarca (cámbialo por tu zona de trabajo)
constexpr double kLatInicio = 4.7305555555556;
constexpr double kLonInicio = -74.263888888889;

// Columnas de la tabla de puntos
enum Columna { ColNum, ColLat, ColLon, ColTramo, ColTerreno, ColAgl, ColAmsl, ColRelativa, ColLibramiento, NumColumnas };
constexpr double kLibramientoMinimo = 10.0;   // m: por debajo, la celda se pinta de rojo
// Límites al abrir una misión (un archivo puede venir editado a mano o de otra herramienta)
constexpr double kAglMaxima = 1000.0;          // m: mismo máximo que la casilla "Altura sobre el terreno"
constexpr double kTerrenoMin = -500.0;         // m: punto más bajo razonable en tierra firme
constexpr double kTerrenoMax = 9000.0;         // m: más alto que el Everest
constexpr int kMaxWaypoints = 500;             // el vehículo no aceptará más
constexpr qint64 kMaxBytesMision = 5 * 1024 * 1024;
constexpr double kPasoPerfil = 20.0;          // m: cada cuánto se consulta el DEM a lo largo de un tramo

QString metros(double valor, int decimales = 1)
{
    return std::isnan(valor) ? QString("—") : QString::number(valor, 'f', decimales);
}

// Distancia aproximada en metros entre dos puntos cercanos (suficiente para tramos de una misión)
double distanciaMetros(double lat1, double lon1, double lat2, double lon2)
{
    const double r = 6371000.0, k = M_PI / 180.0;
    const double x = (lon2 - lon1) * k * std::cos((lat1 + lat2) / 2.0 * k);
    const double y = (lat2 - lat1) * k;
    return r * std::hypot(x, y);
}
}

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    organizarMision();
    crearPestanas();

    // Punto inicial de los dos mapas (Misión y Operación)
    ui->mapa->centrarEn(kLatInicio, kLonInicio);
    for (OperacionWidget *o : vistasOperacion())
        o->mapa()->centrarEn(kLatInicio, kLonInicio);
    prepararUbicacionPc();   // la 1.ª vez localiza el PC por su IP; después usa la última ubicación

    connect(ui->btnArriba,    &QPushButton::clicked, this, &MainWindow::moverArriba);
    connect(ui->btnAbajo,     &QPushButton::clicked, this, &MainWindow::moverAbajo);
    connect(ui->btnIzquierda, &QPushButton::clicked, this, &MainWindow::moverIzquierda);
    connect(ui->btnDerecha,   &QPushButton::clicked, this, &MainWindow::moverDerecha);
    connect(ui->btnZoomMas,   &QPushButton::clicked, this, &MainWindow::acercar);
    connect(ui->btnZoomMenos, &QPushButton::clicked, this, &MainWindow::alejar);

    // Cuando el mapa cambie de zoom (botones o rueda), mostrarlo abajo
    connect(ui->mapa, &MapWidget::zoomCambiado, this, [this](int zoom) {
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
        const double terreno = m_modoAereo ? m_dem.elevacion(lat, lon) : std::numeric_limits<double>::quiet_NaN();
        QString texto = QString("Cursor: %1, %2").arg(lat, 0, 'f', 6).arg(lon, 0, 'f', 6);
        if (!std::isnan(terreno))
            texto += QString(" · terreno %1 m").arg(terreno, 0, 'f', 0);
        ui->lblCursor->setText(texto);
    });

    // Clic en el mapa
    connect(ui->mapa, &MapWidget::puntoSeleccionado, this, [this](double lat, double lon) {
        ui->lblClic->setText(QString("Último clic: %1, %2").arg(lat, 0, 'f', 6).arg(lon, 0, 'f', 6));
    });

    // Cada clic en el mapa añade un punto; el clic derecho pone Home
    connect(ui->mapa, &MapWidget::puntoSeleccionado, this, &MainWindow::agregarPunto);
    connect(ui->mapa, &MapWidget::homeSeleccionado, this, &MainWindow::fijarHome);

    // Configurar la tabla de puntos
    ui->tblPuntos->setColumnCount(NumColumnas);
    ui->tblPuntos->setHorizontalHeaderLabels({"#", "Latitud", "Longitud", "Tramo\n(m)", "Terreno\n(m)", "AGL\n(m)",
                                              "AMSL\n(m)", "Relativa\n(m)", "Libram.\n(m)"});
    const QStringList ayudas = {"Número de waypoint", "Grados", "Grados",
                                "Distancia desde el punto anterior (para el 1, desde Home)",
                                "Altura del terreno sobre el nivel del mar, leída del DEM (editable; ✎ = escrita a mano)",
                                "Altura sobre el terreno que elige el operador (editable)",
                                "Altitud sobre el nivel del mar = terreno + AGL",
                                "Altura sobre el terreno de Home (sin Home: sobre el waypoint 1)",
                                "Distancia mínima al terreno en el tramo desde el punto anterior (para el 1, la subida desde Home)"};
    for (int col = 0; col < NumColumnas; ++col)
        ui->tblPuntos->horizontalHeaderItem(col)->setToolTip(ayudas[col]);
    ui->tblPuntos->verticalHeader()->hide();                              // ocultar los números de fila de Qt
    ui->tblPuntos->verticalHeader()->setDefaultSectionSize(ui->tblPuntos->fontMetrics().height() + 8);   // filas compactas
    ui->tblPuntos->setSelectionBehavior(QAbstractItemView::SelectRows);   // un clic selecciona la fila entera
    ui->tblPuntos->setEditTriggers(QAbstractItemView::DoubleClicked | QAbstractItemView::EditKeyPressed);
    // Columnas al ancho de su contenido; latitud y longitud se reparten el espacio que sobra
    ui->tblPuntos->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
    for (int col : {ColLat, ColLon})
        ui->tblPuntos->horizontalHeader()->setSectionResizeMode(col, QHeaderView::Stretch);
    connect(ui->tblPuntos, &QTableWidget::cellChanged, this, &MainWindow::celdaEditada);

    // Modelo de elevación (DEM): archivos .hgt propios (opcional) + AWS Terrain Tiles por internet
    connect(ui->btnCarpetaDem, &QPushButton::clicked, this, [this] {
        const QString carpeta = QFileDialog::getExistingDirectory(this, "Carpeta con los archivos .hgt", m_dem.carpeta());
        if (!carpeta.isEmpty()) {
            QSettings().setValue("dem/carpeta", carpeta);   // recordarla entre sesiones
            cargarDem(carpeta);
        }
    });
    connect(ui->chkDemInternet, &QCheckBox::toggled, this, [this](bool activo) {
        QSettings().setValue("dem/internet", activo);
        m_dem.setEnLinea(activo);
        cargarDem(m_dem.carpeta());   // recalcular con la fuente nueva
    });
    connect(ui->btnPrecargarDem, &QPushButton::clicked, this, [this] {
        const QRectF zona = ui->mapa->limitesGeo();   // x = lon, y = lat
        const int nuevas = m_dem.precargarZona(std::min(zona.top(), zona.bottom()), (std::max)(zona.top(), zona.bottom()),
                                               (std::min)(zona.left(), zona.right()), (std::max)(zona.left(), zona.right()));
        if (nuevas < 0)
            statusBar()->showMessage(QString("Zona demasiado grande (%1 teselas): acércate con el zoom").arg(-nuevas), 6000);
        else
            statusBar()->showMessage(nuevas == 0 ? QString("La elevación de esta zona ya está guardada")
                                                 : QString("Descargando %1 teselas de elevación…").arg(nuevas), 5000);
        actualizarEtiquetaDem();
    });
    // Cuando llega una tesela de internet: recalcular el terreno de los puntos
    // Si llegan muchas teselas seguidas (precarga), se recalcula UNA vez cuando se calman (200 ms)
    m_temporizadorDem.setSingleShot(true);
    m_temporizadorDem.setInterval(200);
    connect(&m_temporizadorDem, &QTimer::timeout, this, [this] { cargarDem(m_dem.carpeta()); });
    connect(&m_dem, &ModeloElevacion::datosNuevos, &m_temporizadorDem, qOverload<>(&QTimer::start));

    const bool internet = QSettings().value("dem/internet", true).toBool();
    ui->chkDemInternet->setChecked(internet);
    m_dem.setEnLinea(internet);
    cargarDem(QSettings().value("dem/carpeta").toString());

    // Vehículo de la misión: misma forma de poner puntos; solo cambia lo que se muestra
    connect(ui->cmbVehiculo, &QComboBox::currentIndexChanged, this, &MainWindow::aplicarModoVehiculo);
    {
        // Índice guardado fuera de rango (ajuste corrupto o de otra versión): volver a UGV
        const int guardado = QSettings().value("mision/vehiculo", 0).toInt();
        ui->cmbVehiculo->setCurrentIndex(guardado >= 0 && guardado < ui->cmbVehiculo->count() ? guardado : 0);
    }
    aplicarModoVehiculo(ui->cmbVehiculo->currentIndex());

    connect(ui->btnBorrarPunto, &QPushButton::clicked, this, &MainWindow::borrarPunto);
    connect(ui->btnLimpiar, &QPushButton::clicked, this, &MainWindow::limpiarPuntos);
    connect(ui->btnGuardarMision, &QPushButton::clicked, this, &MainWindow::guardarMision);
    connect(ui->btnAbrirMision, &QPushButton::clicked, this, &MainWindow::abrirMision);
    actualizarTitulo();
}

MainWindow::~MainWindow()
{
    delete ui;
}

// ---------- Pestaña Misión: el mapa ocupa todo y los controles flotan encima ----------

namespace {
// Mantiene un control flotante pegado a una esquina de su padre (el mapa) cuando este cambia de tamaño
class AnclaEsquina : public QObject
{
public:
    AnclaEsquina(QWidget *flotante, Qt::Alignment esquina, int margen = 10)
        : QObject(flotante), m_flotante(flotante), m_esquina(esquina), m_margen(margen)
    {
        flotante->parentWidget()->installEventFilter(this);
        colocar();
    }
    bool eventFilter(QObject *, QEvent *e) override
    {
        if (e->type() == QEvent::Resize || e->type() == QEvent::Show)
            colocar();
        return false;
    }
    void colocar()
    {
        m_flotante->adjustSize();
        const QSize p = m_flotante->parentWidget()->size(), t = m_flotante->size();
        const int x = (m_esquina & Qt::AlignRight) ? p.width() - t.width() - m_margen : m_margen;
        const int y = (m_esquina & Qt::AlignBottom) ? p.height() - t.height() - m_margen : m_margen;
        m_flotante->move(x, y);
        m_flotante->raise();
    }

private:
    QWidget *m_flotante;
    Qt::Alignment m_esquina;
    int m_margen;
};

// Estilo de los paneles flotantes: oscuros y semitransparentes, para que el mapa siga siendo el centro
const char *kEstiloFlotante =
    "QFrame#flotante { background: rgba(17, 24, 32, 215); border: 1px solid rgba(52, 67, 79, 230); border-radius: 6px; }"
    "QFrame#flotante QLabel { color: #E6EDF2; }"
    "QFrame#flotante QPushButton { background: transparent; color: #E6EDF2; border: none; font-size: 18px;"
    " font-weight: bold; min-width: 30px; min-height: 30px; }"
    "QFrame#flotante QPushButton:hover { background: rgba(54, 184, 196, 70); border-radius: 4px; }";

QFrame *panelFlotante(QWidget *mapa, QBoxLayout::Direction direccion, QBoxLayout **capa)
{
    auto *panel = new QFrame(mapa);
    panel->setObjectName("flotante");
    panel->setStyleSheet(kEstiloFlotante);
    *capa = new QBoxLayout(direccion, panel);
    (*capa)->setContentsMargins(4, 4, 4, 4);
    (*capa)->setSpacing(2);
    return panel;
}
} // namespace

namespace {
QColor fondoHome()
{
    QColor verde = Tema::color(Tema::Ok);
    verde.setAlpha(Tema::oscuro() ? 60 : 45);
    return verde;
}
} // namespace

void MainWindow::organizarMision()
{
    // 1) El mapa ocupa toda la columna izquierda: fuera la rejilla con las flechas de desplazamiento
    //    (el mapa ya se mueve arrastrándolo con el ratón) y la fila "ZOOM"
    ui->gridMapa->removeWidget(ui->mapa);
    ui->layoutMision->removeItem(ui->gridMapa);
    for (QWidget *w : {static_cast<QWidget *>(ui->btnArriba), static_cast<QWidget *>(ui->btnAbajo),
                       static_cast<QWidget *>(ui->btnIzquierda), static_cast<QWidget *>(ui->btnDerecha),
                       static_cast<QWidget *>(ui->label_3)})
        w->hide();
    delete ui->gridMapa;   // borra solo la rejilla y sus espaciadores (los widgets siguen vivos)
    ui->gridMapa = nullptr;
    ui->layoutMision->insertWidget(0, ui->mapa, 1);

    // 2) Controles flotantes sobre el mapa
    QBoxLayout *capa = nullptr;
    // Capa del mapa (arriba a la derecha)
    QFrame *capaMapa = panelFlotante(ui->mapa, QBoxLayout::LeftToRight, &capa);
    capa->addWidget(new QLabel(" Capa", capaMapa));
    ui->cmbFuente->setParent(capaMapa);
    capa->addWidget(ui->cmbFuente);
    new AnclaEsquina(capaMapa, Qt::AlignTop | Qt::AlignRight);
    // Zoom + / − (abajo a la derecha, encima del aviso de © OpenStreetMap)
    QFrame *zoom = panelFlotante(ui->mapa, QBoxLayout::TopToBottom, &capa);
    for (QPushButton *b : {ui->btnZoomMas, ui->btnZoomMenos}) {
        b->setParent(zoom);
        capa->addWidget(b);
    }
    ui->btnZoomMas->setText("+");
    ui->btnZoomMenos->setText("−");
    ui->btnZoomMas->setToolTip("Acercar (también con la rueda del ratón)");
    ui->btnZoomMenos->setToolTip("Alejar");
    // Botón "Mi ubicación": centra el mapa en la ciudad donde está el PC
    m_btnUbicacion = new QPushButton("◎", zoom);
    m_btnUbicacion->setToolTip("Mi ubicación: ubicar este PC y elegir si se ven la cruz y el círculo.\n"
                               "Se calcula por la IP pública del PC (precisión de unos km),\n"
                               "consultando ipapi.co por internet. Clic derecho en el mapa = fijar Home.");
    m_btnUbicacion->setStyleSheet("QPushButton::menu-indicator { image: none; width: 0; }");
    capa->addWidget(m_btnUbicacion);
    new AnclaEsquina(zoom, Qt::AlignBottom | Qt::AlignRight, 28);
    // Coordenadas del cursor (abajo a la izquierda)
    QFrame *cursor = panelFlotante(ui->mapa, QBoxLayout::LeftToRight, &capa);
    ui->lblCursor->setParent(cursor);
    capa->addWidget(ui->lblCursor);
    auto *anclaCursor = new AnclaEsquina(cursor, Qt::AlignBottom | Qt::AlignLeft);
    // El texto del cursor cambia de largo: recolocar el panel
    connect(ui->mapa, &MapWidget::cursorMovido, anclaCursor, [anclaCursor] { anclaCursor->colocar(); },
            Qt::QueuedConnection);

    // 3) Panel derecho: "Waypoints", más estrecho, con los botones dentro
    ui->grpCoordenadas->setTitle("Waypoints");
    ui->colDerecha->removeItem(ui->filaBotonesWp);
    auto *filaEdicion = new QHBoxLayout;
    auto *filaArchivo = new QHBoxLayout;
    for (QPushButton *b : {ui->btnBorrarPunto, ui->btnLimpiar})
        filaEdicion->addWidget(b);
    for (QPushButton *b : {ui->btnAbrirMision, ui->btnGuardarMision})
        filaArchivo->addWidget(b);
    delete ui->filaBotonesWp;
    ui->filaBotonesWp = nullptr;
    // Debajo de la tabla: recorrido, edición y archivo; al final, estado del envío y "Enviar al vehículo"
    const int iResumen = ui->layoutCoordenadas->indexOf(ui->lblResumenRuta);
    ui->layoutCoordenadas->insertLayout(iResumen + 1, filaEdicion);
    ui->layoutCoordenadas->insertLayout(iResumen + 2, filaArchivo);
    ui->btnEnviarVehiculo->setMinimumHeight(32);
    ui->btnEnviarVehiculo->setStyleSheet("QPushButton { font-weight: bold; }");
    ui->layoutCoordenadas->insertWidget(ui->layoutCoordenadas->indexOf(ui->lblLeyendaAlturas),
                                        ui->btnEnviarVehiculo);
    ui->lblLeyendaAlturas->setStyleSheet("color: " + Tema::hex(Tema::TextoSec));
}

// ---------- Pestañas ----------

void MainWindow::crearPestanas()
{
    // El contenido diseñado en mainwindow.ui pasa a ser la pestaña "Misión"
    QWidget *contenidoMision = takeCentralWidget();   // quitarlo de la ventana SIN borrarlo

    // Nuevo contenido central: título arriba (se ve en todas las pestañas) + pestañas
    auto *central = new QWidget(this);
    auto *raiz = new QVBoxLayout(central);
    raiz->setContentsMargins(0, 0, 0, 0);

    // Barra superior + menú lateral con 5 secciones (Preparación → Análisis)
    m_nav = new Navegacion(central);
    QWidget *pestanas = m_nav;   // padre de las páginas
    // System Health + Checklist: un solo modelo para la pestaña y la barra de estado
    m_salud = new SaludSistema(this);
    m_salud->setVehiculo(m_modoAereo ? SaludSistema::Quadcopter : SaludSistema::Ugv);
    m_checklist = new ChecklistMision(m_salud, this);
    auto *plataformaUgv = new PlataformaWidget(pestanas);
    auto *plataformaUav = new PlataformaUavWidget(pestanas);
    // Qué grupo de cada pestaña de plataforma va en cada envío al vehículo
    // (las ganancias se muestran en la pestaña Sintonización, pero siguen siendo del vehículo)
    m_sintonia = new SintonizacionWidget(pestanas);
    struct GruposPlataforma { QWidget *pestana; QStringList plataforma; QStringList ganancias; QStringList seguridad; };
    const GruposPlataforma ugv{plataformaUgv, {"grpDimensiones", "grpGeometria", "grpServo", "grpTraccion"},
                               {"grpPid", "grpPidDireccion"}, {"grpNavegacion", "grpSeguridad"}};
    const GruposPlataforma uav{plataformaUav, {"grpGeometriaUav", "grpMotoresUav"},
                               {"grpPidUav"}, {"grpLimitesUav", "grpSeguridadUav"}};

    // Casillas que solo ayudan a editar en GRIFO: no se envían al vehículo
    for (const char *nombre : {"chkPidIguales", "chkPitchIgualRoll"})
        for (QWidget *pestana : {static_cast<QWidget *>(plataformaUgv), static_cast<QWidget *>(plataformaUav)})
            if (QWidget *w = pestana->findChild<QWidget *>(nombre))
                w->setProperty("soloGcs", true);

    // Los PID salen de las pestañas de plataforma y pasan a la pestaña Sintonización.
    // El UGV tiene dos bloques: control propulsivo (PID de los motores) y control de dirección.
    QGroupBox *pidMotores = plataformaUgv->sacarGrupo("grpPid");
    QGroupBox *pidDireccion = plataformaUgv->sacarGrupo("grpPidDireccion");
    QGroupBox *pidUav = plataformaUav->sacarGrupo("grpPidUav");

    // Modo sintonización: una protección de ganancias por vehículo
    auto usuario = [this] { return m_usuario; };
    m_sintUgv = new SintonizacionGanancias("UGV", plataformaUgv, {pidMotores, pidDireccion}, ugv.plataforma, usuario, this);
    m_sintUav = new SintonizacionGanancias("Quadcopter", plataformaUav, {pidUav}, uav.plataforma, usuario, this);
    m_sintonia->setUgv(pidMotores, pidDireccion, m_sintUgv->panel(),
                       [plataformaUgv, pidDireccion] {
                           const ParametrosUgv u = plataformaUgv->parametrosUgv();
                           ParametrosPlanta p;
                           p.velMax = plataformaUgv->velocidadMaxima();
                           p.batalla = u.batalla;
                           p.anguloMax = u.anguloMax;
                           p.velServo = u.velServo;
                           const auto *cmb = pidDireccion ? pidDireccion->findChild<QComboBox *>("cmbDirVariable") : nullptr;
                           p.variableDir = VariableDireccion(cmb ? std::max(0, cmb->currentIndex()) : 0);
                           return p;
                       },
                       [this] { return !m_sintUgv->bloqueadas(); });
    m_sintonia->setUav(pidUav, m_sintUav->panel(), [this] { return !m_sintUav->bloqueadas(); });
    m_sintonia->setVehiculoAereo(m_modoAereo);
    for (OperacionWidget *o : vistasOperacion())
        o->setVehiculoAereo(m_modoAereo);

    ChecklistMision::Proveedores prov;
    prov.elementosMision = [this] { return elementosMision(); };
    prov.numWaypoints = [this] { return int(m_puntos.size()); };
    prov.hayHome = [this] { return m_hayHome; };
    // Lo que se envía es lo de la pestaña de plataforma del vehículo elegido
    prov.elementosPlataforma = [this, ugv, uav] {
        const auto &g = m_modoAereo ? uav : ugv;
        return ChecklistMision::elementosDeGrupos(g.pestana, g.plataforma);
    };
    prov.elementosGanancias = [this, ugv, uav] {
        const auto &g = m_modoAereo ? uav : ugv;
        return ChecklistMision::elementosDeGrupos(m_sintonia, g.ganancias);   // están en la pestaña Sintonización
    };
    prov.elementosSeguridad = [this, ugv, uav] {
        const auto &g = m_modoAereo ? uav : ugv;
        return ChecklistMision::elementosDeGrupos(g.pestana, g.seguridad);
    };
    prov.gananciasBloqueadas = [this](QString *detalle) {
        return (m_modoAereo ? m_sintUav : m_sintUgv)->validas(detalle);
    };
    m_checklist->setProveedores(prov);
    // Origen WP0 (GPS_GLOBAL_ORIGIN): cruz en todos los mapas mientras el vehículo lo siga enviando
    connect(m_checklist, &ChecklistMision::cambiado, this, [this] {
        const bool hay = m_checklist->hayOrigen();
        for (MapWidget *m : mapasTodos())
            m->setOrigen(hay, m_checklist->origenLat(), m_checklist->origenLon());
    });
    // Cualquier cambio en las pestañas de plataforma cambia lo que se enviaría al vehículo:
    // el checklist recalcula su huella solo entonces (y no 5 veces por segundo)
    for (QWidget *pestana : {static_cast<QWidget *>(plataformaUgv), static_cast<QWidget *>(plataformaUav),
                             static_cast<QWidget *>(pidMotores), static_cast<QWidget *>(pidDireccion),
                             static_cast<QWidget *>(pidUav)}) {
        if (!pestana)
            continue;
        for (QDoubleSpinBox *w : pestana->findChildren<QDoubleSpinBox *>())
            connect(w, &QDoubleSpinBox::valueChanged, m_checklist, &ChecklistMision::marcarDatosCambiados);
        for (QSpinBox *w : pestana->findChildren<QSpinBox *>())
            connect(w, &QSpinBox::valueChanged, m_checklist, &ChecklistMision::marcarDatosCambiados);
        for (QCheckBox *w : pestana->findChildren<QCheckBox *>())
            connect(w, &QCheckBox::toggled, m_checklist, &ChecklistMision::marcarDatosCambiados);
        for (QComboBox *w : pestana->findChildren<QComboBox *>())
            connect(w, &QComboBox::currentIndexChanged, m_checklist, &ChecklistMision::marcarDatosCambiados);
    }
    // Otro vehículo = otro sistema remoto: lo confirmado antes ya no vale
    connect(m_salud, &SaludSistema::sensoresCambiados, m_checklist, &ChecklistMision::olvidarEnvios);
    for (SintonizacionGanancias *sint : {m_sintUgv, m_sintUav}) {
        connect(sint, &SintonizacionGanancias::cambiado, m_checklist, &ChecklistMision::evaluar);
        connect(sint, &SintonizacionGanancias::evento, m_checklist, &ChecklistMision::evento);   // al registro
    }
    // El botón "Enviar al UGV" de la pestaña Plataforma UGV (antes deshabilitado) envía sus parámetros
    if (auto *b = plataformaUgv->findChild<QPushButton *>("btnEnviarUgv")) {
        b->setEnabled(true);
        b->setToolTip("Envía plataforma, ganancias y límites/failsafe, y espera la confirmación del UGV");
        connect(b, &QPushButton::clicked, m_checklist, &ChecklistMision::solicitarEnvioParametros);
    }

    // Pestaña Misión: botón "Enviar al vehículo" + semáforo con el estado del envío.
    // Usa el mismo envío que el checklist, así que los dos muestran siempre lo mismo.
    m_ledEnvio = new SemaforoWidget(16, this);
    ui->filaEstadoEnvio->insertWidget(0, m_ledEnvio);
    connect(ui->btnEnviarVehiculo, &QPushButton::clicked, m_checklist, &ChecklistMision::solicitarEnvioMision);
    connect(m_checklist, &ChecklistMision::cambiado, this, &MainWindow::actualizarEstadoEnvio);
    actualizarEstadoEnvio();
    m_operacion = new OperacionWidget(pestanas);

    // Orden de trabajo en campo: conectar → configurar → planificar → verificar → operar → analizar
    auto *pestanaSalud = new SaludSistemaWidget(m_salud, m_checklist, pestanas);
    // Cada pestaña va dentro de un área con desplazamiento: si la pantalla es más pequeña
    // que el contenido aparecen barras de desplazamiento, en vez de que la ventana se salga.
    // Secciones: Preparación (conectar y configurar) → Planificación → Verificación → Navegación → Análisis
    Navegacion::Seccion seccion = Navegacion::Preparacion;
    auto agregar = [this, &seccion](QWidget *contenido, const QString &titulo) {
        return m_nav->agregar(seccion, contenido, titulo);
    };
    auto *comunicaciones = new ComunicacionesWidget(pestanas);
    agregar(comunicaciones, "Comunicaciones");
    agregar(plataformaUgv, "Plataforma UGV");
    agregar(plataformaUav, "Plataforma cuadricóptero");
    agregar(m_sintonia, "Sintonización");
    connect(m_sintonia, &SintonizacionWidget::enviarGananciasSolicitado, m_checklist,
            [this] { m_checklist->solicitarEnvio(ChecklistMision::EnvGanancias); });
    connect(m_sintonia, &SintonizacionWidget::evento, m_checklist, &ChecklistMision::evento);
    auto estadoGanancias = [this] {
        const auto &e = m_checklist->estado(ChecklistMision::Ganancias);
        m_sintonia->setEstadoGanancias(e.ok, e.detalle);
    };
    connect(m_checklist, &ChecklistMision::cambiado, m_sintonia, estadoGanancias);
    estadoGanancias();
    seccion = Navegacion::Planificacion;
    agregar(contenidoMision, "Misión");
    seccion = Navegacion::Verificacion;
    QWidget *paginaSalud = agregar(pestanaSalud, "Estado del sistema");
    auto *pestanaChecklist = new ChecklistWidget(m_salud, m_checklist, pestanas);
    agregar(pestanaChecklist, "Lista de comprobación");
    seccion = Navegacion::Vuelo;
    agregar(m_operacion, "Operación");
    // Cámara: la misma distribución que Operación, pero el video en el centro y el mapa pequeño a la derecha
    m_camara = new CamaraWidget(pestanas);
    m_vistaCamara = new OperacionWidget(pestanas);
    m_vistaCamara->ponerVideoEnCentro(m_camara);
    QWidget *paginaCamara = agregar(m_vistaCamara, "Cámara");
    connect(m_operacion, &OperacionWidget::miniaturaPulsada, this, [this, paginaCamara] { m_nav->irA(paginaCamara); });
    seccion = Navegacion::Analisis;
    agregar(new GraficasWidget(pestanas), "Gráficas");
    agregar(new SlamWidget(pestanas), "SLAM");
    agregar(new LogWidget(pestanas), "Log");   // log de la SD tras la misión: sintonización fina

    // Barra superior: qué vehículo se está operando (clic = cambiar su nombre)
    m_nav->chipVehiculo()->setClicable(true);
    connect(m_nav->chipVehiculo(), &ChipEstado::clicado, this, &MainWindow::renombrarVehiculo);
    actualizarChipVehiculo();
    // Operación y Cámara: mini Estado del sistema (solo lectura), franja de alarma, modo GNSS y enlace
    for (OperacionWidget *vista : vistasOperacion()) {
        auto *miniSalud = new MiniSaludWidget(m_salud, m_checklist, vista);
        vista->ponerSalud(miniSalud, new AlarmaSaludWidget(m_salud, vista));
        connect(miniSalud, &MiniSaludWidget::pulsada, this, [this, paginaSalud] {
            m_nav->irA(paginaSalud);
        });
        if (auto *lblGps = vista->findChild<QLabel *>("lblGps")) {
            lblGps->setWordWrap(true);
            connect(m_salud, &SaludSistema::actualizado, lblGps, [this, lblGps] {
                lblGps->setText(m_checklist->resumenGnssCompletoHtml());
            });
        }
        if (auto *lblEnlace = vista->findChild<QLabel *>("lblEnlace"))
            connect(m_salud, &SaludSistema::actualizado, lblEnlace, [this, lblEnlace] {
                const bool ok = m_salud->sano(SaludSistema::Enlace);
                lblEnlace->setText(QString("<span style='color:%1'>● %2</span>")
                                       .arg(ok ? Tema::hex(Tema::Ok) : Tema::hex(Tema::Error), ok ? "Enlace OK" : "Sin enlace"));
            });
    }
    // Acciones principales de cada página: botón cian (regla: el cian es para acciones y navegación)
    for (QPushButton *b : m_nav->findChildren<QPushButton *>()) {
        const QString t = b->text();
        if (t == "Conectar" || t == "▶ Conectar" || t == "Enviar al vehículo" || t == "▶ Iniciar prueba"
            || t.contains("Iniciar misión automática") || t == "Enviar al UGV" || t == "▶ Iniciar")
            Tema::marcarPrimario(b);
    }
    m_nav->irASeccion(Navegacion::Preparacion);   // abrir en Comunicaciones: lo primero en campo es conectar
    raiz->addWidget(pestanas);

    setCentralWidget(central);

    // Semáforos de System Health en la barra de estado (visibles en todas las pestañas)
    auto *barraSalud = new BarraSaludWidget(m_salud, this);
    statusBar()->addPermanentWidget(barraSalud);
    connect(barraSalud, &BarraSaludWidget::pulsada, this, [this, paginaSalud] {
        m_nav->irA(paginaSalud);
    });
    // Estados de la barra superior: enlace, GNSS (el mejor receptor) y batería del vehículo
    auto actualizarChips = [this] {
        const bool enlace = m_salud->sano(SaludSistema::Enlace);
        m_nav->chipEnlace()->setEstado(enlace ? "Operativo" : "Sin enlace", Tema::color(enlace ? Tema::Ok : Tema::Error));
        int fix = -1, sat = 0;
        for (int r : {ChecklistMision::Gps1, ChecklistMision::Gps2})
            if (m_checklist->gpsReciente(r) && m_checklist->tipoFix(r) > fix) {
                fix = m_checklist->tipoFix(r);
                sat = m_checklist->satelites(r);
            }
        if (fix < 0)
            m_nav->chipGnss()->setEstado("Sin datos", Tema::color(Tema::Error));
        else
            m_nav->chipGnss()->setEstado(QString("%1 · %2 sat").arg(ChecklistMision::nombreModoGnss(fix)).arg(sat),
                                         QColor(ChecklistMision::colorModoGnss(fix)));
        if (!m_checklist->bateriaReciente()) {
            m_nav->chipBateria()->setEstado("Sin datos", Tema::color(Tema::TextoSec));
        } else {
            const bool ok = m_checklist->voltios() >= m_checklist->minVoltaje();
            m_nav->chipBateria()->setEstado(QString("%1 V").arg(m_checklist->voltios(), 0, 'f', 1),
                                            Tema::color(ok ? Tema::Ok : Tema::Error),
                                            QString("Mínimo para iniciar: %1 V").arg(m_checklist->minVoltaje(), 0, 'f', 1));
        }
    };
    connect(m_salud, &SaludSistema::actualizado, this, actualizarChips);
    actualizarChips();
    // La base RTK se habilita en Comunicaciones; System Health lo muestra
    connect(comunicaciones, &ComunicacionesWidget::baseRtkCambiada, pestanaSalud, &SaludSistemaWidget::setBaseRtkHabilitada);
    // El selector de vehículo de esta pestaña y el de Misión son el mismo dato
    connect(pestanaSalud->selectorVehiculo(), &QComboBox::currentIndexChanged, ui->cmbVehiculo, &QComboBox::setCurrentIndex);
    // --- Vehículo en el mapa de Operación + simulador del UGV ---------------------------------
    // La telemetría (hoy la llena el simulador; mañana MAVLink) se muestra en Operación: icono,
    // instrumentos y tramo activo. Se refresca con cada dato y 5 veces por segundo (para que una
    // posición vieja pase a gris aunque no llegue nada nuevo).
    // Parámetros del UGV simulado: los de la pestaña Plataforma UGV, con la velocidad del simulador
    auto parametrosSimulados = [plataformaUgv, pestanaSalud] {
        ParametrosUgv p = plataformaUgv->parametrosUgv();
        p.velCrucero = pestanaSalud->velocidadSimulada();
        return p;
    };
    m_telemetria = new TelemetriaVehiculo(this);
    m_simUgv = new SimuladorUgv(m_telemetria, this);
    pestanaSalud->setTelemetria(m_telemetria);
    auto mostrarVehiculo = [this, plataformaUgv] {
        for (OperacionWidget *o : vistasOperacion())
            o->mostrarVehiculo(*m_telemetria, plataformaUgv->parametrosUgv());
    };
    connect(m_telemetria, &TelemetriaVehiculo::actualizada, this, mostrarVehiculo);
    // HUD de la cámara y miniatura del video en Operación
    auto hudCamara = [this] { m_camara->mostrarVehiculo(*m_telemetria); };
    connect(m_telemetria, &TelemetriaVehiculo::actualizada, this, hudCamara);
    hudCamara();
    connect(m_camara, &CamaraWidget::nuevoCuadro, m_operacion, &OperacionWidget::mostrarCuadro);
    connect(m_camara, &CamaraWidget::videoDetenido, m_operacion, [this] { m_operacion->mostrarCuadro(QImage()); });
    connect(m_salud, &SaludSistema::actualizado, this, mostrarVehiculo);
    connect(pestanaSalud, &SaludSistemaWidget::simulacionCambiada, this, [this, pestanaSalud, parametrosSimulados](bool activa) {
        m_simulacionActiva = activa;
        if (activa)
            m_simUgv->setMision(m_hayHome, m_home, m_puntos);
        m_simUgv->setActivo(activa && !m_modoAereo);   // el simulador de movimiento es del UGV
        // Solo simulación: si está marcado, recorre la misión enseguida (sin pasar por el Checklist)
        if (activa && !m_modoAereo && pestanaSalud->arranqueAutomatico() && !m_puntos.isEmpty()) {
            m_simUgv->iniciar(parametrosSimulados());
            statusBar()->showMessage("Simulador: el UGV recorre la misión a "
                                     + QString::number(pestanaSalud->velocidadSimulada(), 'f', 1) + " m/s", 4000);
        }
    });
    // La velocidad simulada se puede cambiar con el UGV en marcha
    connect(pestanaSalud, &SaludSistemaWidget::velocidadSimuladaCambiada, m_simUgv, &SimuladorUgv::setVelocidad);
    // "Iniciar misión automática" (Checklist completo) → el UGV simulado recorre la misión
    connect(pestanaChecklist, &ChecklistWidget::iniciarMisionSolicitada, this, [this, parametrosSimulados] {
        if (m_simUgv->activo())
            m_simUgv->iniciar(parametrosSimulados());
    });
    connect(pestanaChecklist, &ChecklistWidget::iniciarMisionSolicitada, this, [this] {
        statusBar()->showMessage("▶ Orden de iniciar misión automática enviada", 5000);
    });
    // Aviso cuando un sensor pasa a rojo
    connect(m_salud, &SaludSistema::estadoCambiado, this, [this](int s, bool sano) {
        if (!sano)
            statusBar()->showMessage("⚠ Estado del sistema: " + m_salud->info(s).nombre + " → "
                                     + m_salud->textoEstado(s), 5000);
    });
}

void MainWindow::setUsuario(const QString &usuario)
{
    m_usuario = usuario;
    statusBar()->addPermanentWidget(new QLabel("Operador: " + usuario, this));
    actualizarTitulo();

    // Menú GRIFO → Cambiar contraseña…
    // Texto verde de la versión clara (en el tema oscuro, el color lo da la paleta)
    if (!Tema::oscuro())
        setStyleSheet("color: #1b5e20;");
    // Tema visual: oscuro (por defecto) o claro, para trabajar al sol. Se aplica al reiniciar.
    QAction *temaOscuro = ui->menuGRIFO->addAction("Tema oscuro");
    temaOscuro->setCheckable(true);
    temaOscuro->setChecked(Tema::oscuro());
    connect(temaOscuro, &QAction::toggled, this, [this](bool oscuro) {
        Tema::guardarOscuro(oscuro);
        QMessageBox::information(this, "Tema", QString("El tema %1 se aplicará la próxima vez que abras GRIFO.")
                                                   .arg(oscuro ? "oscuro" : "claro"));
    });
    ui->menuGRIFO->addSeparator();
    QAction *cambiar = ui->menuGRIFO->addAction("Cambiar contraseña…");
    connect(cambiar, &QAction::triggered, this, [this] {
        if (LoginDialog::cambiarContrasena(this, m_usuario))
            statusBar()->showMessage("Contraseña cambiada", 4000);
    });

    // Si un identificador de plataforma guardado era una contraseña, se borra y se avisa
    bool borrado = false;
    for (SintonizacionGanancias *s : {m_sintUgv, m_sintUav})
        borrado = s->sanearIdentificador() || borrado;
    if (borrado)
        QTimer::singleShot(0, this, [this] {
            QMessageBox::warning(this, "Seguridad",
                                 "Se encontró una contraseña guardada como nombre de plataforma y se borró "
                                 "de los ajustes y del historial.\n\nComo estuvo visible en pantalla, cámbiala: "
                                 "menú GRIFO → Cambiar contraseña…\n\nDespués vuelve a «Validar y bloquear» las "
                                 "ganancias con un nombre como GRIFO-Q1.");
        });
}

// ---------- Botones del mapa ----------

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
    if (m_modoAereo)
        punto.terreno = m_dem.elevacion(lat, lon);   // NaN si no hay DEM para esa zona
    punto.agl = ui->spnAglDefecto->value();
    m_puntos.append(punto);   // 1) cambiar los datos
    actualizarTabla();        // 2) mostrar los datos
    marcarModificada();
}

void MainWindow::fijarHome(double lat, double lon)
{
    m_home = PuntoMision();
    m_home.lat = lat;
    m_home.lon = lon;
    if (m_modoAereo)
        m_home.terreno = m_dem.elevacion(lat, lon);
    m_home.agl = 0.0;          // Home está en el suelo
    m_hayHome = true;
    ui->mapa->setHome(true, lat, lon);
    for (OperacionWidget *o : vistasOperacion())
        o->mapa()->setHome(true, lat, lon);
    actualizarTabla();
    marcarModificada();
}

void MainWindow::borrarPunto()
{
    const int fila = ui->tblPuntos->currentRow();   // fila seleccionada (−1 si no hay ninguna)
    if (fila < 0)
        return;
    if (fila == filaHome()) {   // borrar Home
        m_hayHome = false;
        ui->mapa->setHome(false);
        for (OperacionWidget *o : vistasOperacion())
            o->mapa()->setHome(false);
    } else {
        m_puntos.removeAt(indiceDeFila(fila));
    }
    actualizarTabla();
    marcarModificada();
}

void MainWindow::limpiarPuntos()
{
    m_puntos.clear();   // Home se mantiene: es el lugar de despegue, no un waypoint
    actualizarTabla();
    marcarModificada();
}

void MainWindow::actualizarTabla()
{
    // Volver a escribir la tabla entera: Home (si existe) en la primera fila, luego los waypoints
    m_rellenandoTabla = true;
    const int filas = int(m_puntos.size()) + (m_hayHome ? 1 : 0);
    ui->tblPuntos->setRowCount(filas);
    for (int fila = 0; fila < filas; ++fila) {
        const bool esHome = fila == filaHome();
        const PuntoMision &p = esHome ? m_home : m_puntos[indiceDeFila(fila)];
        for (int col = 0; col < NumColumnas; ++col) {
            auto *celda = new QTableWidgetItem;
            celda->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);
            const bool editable = col == ColTerreno || (col == ColAgl && !esHome);   // Home: AGL siempre 0
            if (!editable)
                celda->setFlags(celda->flags() & ~Qt::ItemIsEditable);
            if (esHome) {
                // Resaltar la fila de Home con un verde tenue sobre el fondo del tema (legible en oscuro y claro)
                celda->setBackground(fondoHome());
                celda->setForeground(Tema::color(Tema::Texto));
            }
            ui->tblPuntos->setItem(fila, col, celda);
        }
        ui->tblPuntos->item(fila, ColNum)->setText(esHome ? "⌂ Home" : QString::number(indiceDeFila(fila) + 1));
        ui->tblPuntos->item(fila, ColLat)->setText(QString::number(p.lat, 'f', 6));
        ui->tblPuntos->item(fila, ColLon)->setText(QString::number(p.lon, 'f', 6));
    }
    m_rellenandoTabla = false;
    actualizarAlturas();
}

void MainWindow::actualizarAlturas()
{
    // Escribe las columnas de alturas en las celdas que ya existen (sin borrar ni crear filas).
    // Si la tabla no corresponde a los datos (p. ej. a mitad de abrir una misión), se rehace entera.
    if (ui->tblPuntos->rowCount() != int(m_puntos.size()) + (m_hayHome ? 1 : 0)) {
        actualizarTabla();   // termina llamando de nuevo a actualizarAlturas, ya con las filas correctas
        return;
    }
    m_rellenandoTabla = true;
    // Referencia de las alturas relativas: el terreno de Home (o, sin Home, el del waypoint 1)
    const double referencia = m_hayHome ? m_home.terreno : (m_puntos.isEmpty() ? 0.0 : m_puntos.first().terreno);
    const int filas = ui->tblPuntos->rowCount();
    double recorrido = 0.0;
    for (int fila = 0; fila < filas; ++fila) {
        const bool esHome = fila == filaHome();
        const int i = indiceDeFila(fila);
        const PuntoMision &p = esHome ? m_home : m_puntos[i];

        // Distancia del tramo: desde el punto anterior o, para el primero, desde Home (sirve a los dos vehículos)
        const PuntoMision *anterior = esHome ? nullptr : (i > 0 ? &m_puntos[i - 1] : (m_hayHome ? &m_home : nullptr));
        const double tramo = anterior ? distanciaMetros(anterior->lat, anterior->lon, p.lat, p.lon)
                                      : std::numeric_limits<double>::quiet_NaN();
        ui->tblPuntos->item(fila, ColTramo)->setText(metros(tramo));
        if (!std::isnan(tramo))
            recorrido += tramo;

        if (!m_modoAereo)
            continue;   // UGV: sin alturas ni avisos de terreno
        ui->tblPuntos->item(fila, ColTerreno)->setText(metros(p.terreno) + (p.terrenoManual ? " ✎" : ""));
        ui->tblPuntos->item(fila, ColAgl)->setText(metros(p.agl));
        ui->tblPuntos->item(fila, ColAmsl)->setText(metros(p.altitud()));
        ui->tblPuntos->item(fila, ColRelativa)->setText(metros(p.altitud() - referencia));

        QTableWidgetItem *celda = ui->tblPuntos->item(fila, ColLibramiento);
        const double libramiento = esHome ? std::numeric_limits<double>::quiet_NaN() : libramientoTramo(i);
        celda->setText(metros(libramiento));
        const bool peligro = !std::isnan(libramiento) && libramiento < kLibramientoMinimo;
        QColor rojo = Tema::color(Tema::Error);
        rojo.setAlpha(110);
        celda->setBackground(peligro ? QBrush(rojo) : (esHome ? QBrush(fondoHome()) : QBrush()));
        celda->setToolTip(peligro ? QString("¡Atención! En este tramo el vehículo pasa a menos de %1 m del terreno")
                                        .arg(kLibramientoMinimo)
                                  : QString());
    }
    m_rellenandoTabla = false;
    ui->lblResumenRuta->setText(m_puntos.isEmpty() ? QString("Recorrido total: —")
                                                   : QString("<b>Recorrido total:</b> %1 m · %2 waypoint(s)%3")
                                                         .arg(recorrido, 0, 'f', 0).arg(m_puntos.size())
                                                         .arg(m_hayHome ? " · con Home" : ""));

    // Y que los DOS mapas dibujen los mismos puntos (una sola "verdad", varias vistas)
    ui->mapa->setPuntos(m_puntos);
    for (OperacionWidget *o : vistasOperacion())
        o->mapa()->setPuntos(m_puntos);
    if (m_checklist)
        m_checklist->marcarDatosCambiados();   // la huella de la misión debe recalcularse
    if (m_simUgv)
        m_simUgv->setMision(m_hayHome, m_home, m_puntos);   // quieto: se coloca en Home
}

void MainWindow::celdaEditada(int fila, int columna)
{
    if (m_rellenandoTabla || fila < 0 || fila >= ui->tblPuntos->rowCount())
        return;   // el cambio lo hicimos nosotros, o la fila ya no existe
    PuntoMision &p = fila == filaHome() ? m_home : m_puntos[indiceDeFila(fila)];
    QString texto = ui->tblPuntos->item(fila, columna)->text();
    texto.remove("✎").replace(',', '.');   // acepta 12,5 y 12.5
    bool ok = false;
    const double valor = texto.trimmed().toDouble(&ok);
    if (ok && columna == ColAgl && valor >= 0.0) {
        p.agl = valor;
        marcarModificada();
    } else if (ok && columna == ColTerreno) {
        p.terreno = valor;
        p.terrenoManual = true;   // a partir de ahora, el DEM no lo cambia
        marcarModificada();
    }
    actualizarAlturas();   // muestra el valor guardado (o el anterior, si se escribió algo inválido)
}

double MainWindow::libramientoTramo(int indice)
{
    const PuntoMision &b = m_puntos[indice];
    if (indice == 0 && !m_hayHome)
        return b.agl;   // sin Home, el primer punto no tiene tramo anterior
    // Tramo anterior: desde el punto anterior o, para el primero, la subida desde Home
    const PuntoMision &a = indice == 0 ? m_home : m_puntos[indice - 1];

    // Recorre el tramo a → b cada ~20 m: altura del vehículo (interpolada) menos el terreno debajo
    const double largo = distanciaMetros(a.lat, a.lon, b.lat, b.lon);
    const int pasos = (std::max)(2, int(std::ceil(largo / kPasoPerfil)));
    double minimo = std::numeric_limits<double>::infinity();
    for (int k = indice == 0 ? 1 : 0; k <= pasos; ++k) {   // desde Home se empieza en el suelo: saltar k = 0
        const double f = double(k) / pasos;
        const double terreno = m_dem.elevacion(a.lat + f * (b.lat - a.lat), a.lon + f * (b.lon - a.lon));
        const double altura = a.altitud() + f * (b.altitud() - a.altitud());
        if (std::isnan(terreno) || std::isnan(altura))
            return std::numeric_limits<double>::quiet_NaN();   // sin DEM no se puede comprobar
        minimo = (std::min)(minimo, altura - terreno);
    }
    return minimo;
}

void MainWindow::cargarDem(const QString &carpeta)
{
    if (carpeta != m_dem.carpeta())
        m_dem.setCarpeta(carpeta);
    if (!m_modoAereo) {   // UGV: no hace falta el terreno (ni descargarlo)
        actualizarEtiquetaDem();
        actualizarAlturas();
        return;
    }
    // Recalcular el terreno de Home y de los puntos que no se escribieron a mano
    if (m_hayHome && !m_home.terrenoManual)
        m_home.terreno = m_dem.elevacion(m_home.lat, m_home.lon);
    for (PuntoMision &p : m_puntos)
        if (!p.terrenoManual)
            p.terreno = m_dem.elevacion(p.lat, p.lon);
    actualizarEtiquetaDem();
    actualizarAlturas();
}

void MainWindow::aplicarModoVehiculo(int indice)
{
    if (indice < 0)
        return;   // el selector quedó vacío: no guardar ni aplicar nada
    if (m_modoAereo != (indice == 1) && (!m_puntos.isEmpty() || m_hayHome))
        marcarModificada();   // cambiar el vehículo de una misión con puntos es un cambio de la misión
    m_modoAereo = indice == 1;
    QSettings().setValue("mision/vehiculo", indice);
    if (m_salud)
        m_salud->setVehiculo(indice);   // System Health muestra los sensores de este vehículo
    if (m_simUgv)
        m_simUgv->setActivo(m_simulacionActiva && !m_modoAereo);   // el simulador de movimiento es del UGV
    if (m_sintonia)
        m_sintonia->setVehiculoAereo(m_modoAereo);
    for (OperacionWidget *o : vistasOperacion())
        o->setVehiculoAereo(m_modoAereo);   // tarjetas del UGV o del dron
    actualizarChipVehiculo();

    // UGV: ocultar todo lo de alturas. Quadcopter: mostrarlo
    ui->panelAlturas->setVisible(m_modoAereo);
    // Panel de waypoints: estrecho para el UGV (4 columnas), más ancho para el dron (9 columnas)
    ui->grpCoordenadas->setMaximumWidth(m_modoAereo ? 600 : 400);
    for (int col : {ColTerreno, ColAgl, ColAmsl, ColRelativa, ColLibramiento})
        ui->tblPuntos->setColumnHidden(col, !m_modoAereo);

    ui->lblLeyendaAlturas->setText(m_modoAereo
        ? "Clic izquierdo = waypoint · clic derecho = Home (casita). AGL = sobre el terreno · AMSL = sobre el nivel del mar · "
          "Relativa = sobre el terreno de Home · Libram. = distancia mínima al terreno en el tramo desde el punto anterior "
          "o desde Home (rojo si es menor de " + QString::number(kLibramientoMinimo, 'f', 0) + " m). "
          "Terreno y AGL se editan con doble clic."
        : "Clic izquierdo = waypoint · clic derecho = Home (casita) · arrastrar = mover el mapa. "
          "Tramo = distancia desde el punto anterior (para el 1, desde Home).");

    cargarDem(m_dem.carpeta());   // en modo aéreo, obtiene el terreno de los puntos que ya hay
}

QList<OperacionWidget *> MainWindow::vistasOperacion() const
{
    QList<OperacionWidget *> v;
    for (OperacionWidget *o : {m_operacion, m_vistaCamara})
        if (o)
            v << o;
    return v;
}

QList<MapWidget *> MainWindow::mapasTodos() const
{
    QList<MapWidget *> m{ui->mapa};
    for (OperacionWidget *o : vistasOperacion())
        m << o->mapa();
    return m;
}

QString MainWindow::nombreVehiculoActivo() const
{
    // Un nombre por tipo: al cambiar de UGV a cuadricóptero se ve el nombre de ese vehículo
    return m_modoAereo ? QSettings().value("vehiculo/nombreQuad", "GRIFO-Q1").toString()
                       : QSettings().value("vehiculo/nombreUgv", "GRIFO-UGV1").toString();
}

void MainWindow::actualizarChipVehiculo()
{
    if (!m_nav)
        return;
    const QString tipo = m_modoAereo ? "Cuadricóptero" : "UGV terrestre";
    m_nav->chipVehiculo()->setEstado(nombreVehiculoActivo() + " · " + tipo, Tema::color(Tema::Info),
                                     "Vehículo que se está operando: " + nombreVehiculoActivo() + " (" + tipo + ").\n"
                                     "Clic para cambiar el nombre. El tipo se elige en Planificación → Misión "
                                     "(«Vehículo de la misión»).");
}

void MainWindow::renombrarVehiculo()
{
    bool ok = false;
    const QString tipo = m_modoAereo ? "cuadricóptero" : "UGV";
    QString nombre = QInputDialog::getText(this, "Nombre del vehículo",
                                           "Nombre del " + tipo + " (por ejemplo, el que lleva pintado):",
                                           QLineEdit::Normal, nombreVehiculoActivo(), &ok).trimmed();
    if (!ok || nombre.isEmpty())
        return;
    nombre.truncate(24);   // que quepa en la barra superior
    QSettings().setValue(m_modoAereo ? "vehiculo/nombreQuad" : "vehiculo/nombreUgv", nombre);
    actualizarChipVehiculo();
}

void MainWindow::actualizarEtiquetaDem()
{
    QStringList partes;
    if (!m_dem.teselas().isEmpty())
        partes << QString("%1 archivo(s) .hgt").arg(m_dem.teselas().size());
    if (m_dem.enLinea())
        partes << "en línea";
    partes << QString("%1 teselas guardadas").arg(m_dem.teselasEnDisco());
    if (m_dem.descargasPendientes() > 0)
        partes << QString("descargando %1…").arg(m_dem.descargasPendientes());
    ui->lblDem->setText("DEM: " + partes.join(" · "));
    ui->lblDem->setToolTip("Elevación: archivos .hgt propios (si cubren la zona) o AWS Terrain Tiles, "
                           "datos SRTM (NASA). Alturas sobre el nivel del mar.");
}

// ---------- Guardar y abrir misiones ----------

namespace {
// Un punto ↔ objeto JSON. El terreno se guarda siempre (null si es desconocido)
QJsonObject puntoAJson(const PuntoMision &p, bool conAgl)
{
    QJsonObject o;
    o["lat"] = p.lat;
    o["lon"] = p.lon;
    if (conAgl)
        o["agl"] = p.agl;
    o["terreno"] = std::isnan(p.terreno) ? QJsonValue() : QJsonValue(p.terreno);
    o["terrenoManual"] = p.terrenoManual;
    return o;
}

bool jsonAPunto(const QJsonValue &v, PuntoMision &p, bool conAgl, QString *motivo)
{
    // Todo tiene que ser del tipo correcto y estar en rango: un archivo puede venir editado a mano.
    // toDouble() devuelve 0 si el valor es texto o null: sin estas comprobaciones, un "lat":"4.6"
    // pondría el punto en (0, 0), en el golfo de Guinea.
    auto falla = [motivo](const QString &texto) { if (motivo) *motivo = texto; return false; };
    if (!v.isObject())
        return falla("no es un objeto");
    const QJsonObject o = v.toObject();
    if (!o["lat"].isDouble() || !o["lon"].isDouble())
        return falla("latitud o longitud ausente o no numérica");
    p.lat = o["lat"].toDouble();
    p.lon = o["lon"].toDouble();
    if (!std::isfinite(p.lat) || !std::isfinite(p.lon) || p.lat < -90 || p.lat > 90 || p.lon < -180 || p.lon > 180)
        return falla("latitud o longitud fuera de rango");
    if (conAgl && o.contains("agl")) {
        if (!o["agl"].isDouble() || !std::isfinite(o["agl"].toDouble())
            || o["agl"].toDouble() < 0 || o["agl"].toDouble() > kAglMaxima)
            return falla(QString("AGL no numérica o fuera de 0–%1 m").arg(kAglMaxima, 0, 'f', 0));
        p.agl = o["agl"].toDouble();
    }
    if (o["terreno"].isNull() || o["terreno"].isUndefined())
        p.terreno = std::numeric_limits<double>::quiet_NaN();
    else if (o["terreno"].isDouble() && std::isfinite(o["terreno"].toDouble())
             && o["terreno"].toDouble() >= kTerrenoMin && o["terreno"].toDouble() <= kTerrenoMax)
        p.terreno = o["terreno"].toDouble();
    else
        return falla(QString("terreno no numérico o fuera de %1–%2 m").arg(kTerrenoMin, 0, 'f', 0).arg(kTerrenoMax, 0, 'f', 0));
    p.terrenoManual = o["terrenoManual"].toBool(false) && !std::isnan(p.terreno);
    return true;
}
}

void MainWindow::actualizarEstadoEnvio()
{
    const auto &e = m_checklist->estado(ChecklistMision::Waypoints);
    m_ledEnvio->setVerde(e.ok);
    ui->lblEstadoEnvio->setText("Misión en el vehículo: " + e.detalle);
    const QString estilo = e.ok ? "color:" + Tema::hex(Tema::Ok) + "; font-weight:bold" : "color:" + Tema::hex(Tema::Error) + "; font-weight:bold";
    if (ui->lblEstadoEnvio->styleSheet() != estilo)   // setStyleSheet es caro: solo si cambia
        ui->lblEstadoEnvio->setStyleSheet(estilo);
    ui->btnEnviarVehiculo->setEnabled(!m_checklist->enviando(ChecklistMision::EnvWaypoints) && !m_puntos.isEmpty());
}

QVector<ChecklistMision::Elemento> MainWindow::elementosMision() const
{
    // Lo que viaja al vehículo, ya cuantizado como en MISSION_ITEM_INT:
    // lat/lon en enteros de 1e-7 grados y la altura en float32.
    //   · Quadcopter: altura RELATIVA al terreno de Home (frame GLOBAL_RELATIVE_ALT_INT)
    //   · UGV: altura 0 (solo importa la posición)
    using C = ChecklistMision;
    QVector<C::Elemento> lista;
    const double referencia = m_hayHome ? m_home.terreno : qQNaN();
    auto altura = [&](const PuntoMision &p) {
        if (!m_modoAereo)
            return 0.0;
        const double rel = p.altitud() - referencia;
        return std::isnan(rel) ? p.agl : rel;   // sin DEM: la AGL es la mejor aproximación
    };
    if (m_hayHome)
        lista.append({"WP0", {C::comoEntero1e7(m_home.lat), C::comoEntero1e7(m_home.lon), 0.0}});
    for (int i = 0; i < m_puntos.size(); ++i) {
        const PuntoMision &p = m_puntos[i];
        lista.append({QString("WP%1").arg(i + 1),
                      {C::comoEntero1e7(p.lat), C::comoEntero1e7(p.lon), C::comoFloat32(altura(p))}});
    }
    return lista;
}

bool MainWindow::guardarMisionEn(const QString &ruta, QString *error)
{
    QJsonObject mision;
    mision["formato"] = "GRIFO-mision";
    mision["version"] = 1;
    mision["vehiculo"] = m_modoAereo ? "Quadcopter" : "UGV";
    mision["creadaPor"] = m_usuario;
    mision["fecha"] = QDateTime::currentDateTime().toString(Qt::ISODate);
    mision["home"] = m_hayHome ? QJsonValue(puntoAJson(m_home, false)) : QJsonValue();
    QJsonArray waypoints;
    for (const PuntoMision &p : m_puntos)
        waypoints.append(puntoAJson(p, true));
    mision["waypoints"] = waypoints;

    // QSaveFile escribe en un archivo temporal y solo reemplaza el original si TODO salió bien:
    // con el disco lleno o un pendrive desconectado, la misión anterior no se pierde.
    QSaveFile archivo(ruta);
    const QByteArray datos = QJsonDocument(mision).toJson(QJsonDocument::Indented);   // legible con cualquier editor
    if (!archivo.open(QIODevice::WriteOnly) || archivo.write(datos) != datos.size() || !archivo.commit()) {
        if (error) *error = archivo.errorString();
        return false;
    }
    m_archivoMision = ruta;
    marcarModificada(false);
    return true;
}

bool MainWindow::abrirMisionDe(const QString &ruta, QString *error)
{
    QFile archivo(ruta);
    if (!archivo.open(QIODevice::ReadOnly)) {
        if (error) *error = archivo.errorString();
        return false;
    }
    auto falla = [error](const QString &texto) { if (error) *error = texto; return false; };
    if (archivo.size() > kMaxBytesMision)
        return falla("El archivo es demasiado grande para ser una misión de GRIFO.");
    QJsonParseError fallo;
    const QJsonDocument doc = QJsonDocument::fromJson(archivo.readAll(), &fallo);
    if (!doc.isObject())
        return falla(doc.isNull() ? fallo.errorString() : QString("No es un archivo de misión de GRIFO."));
    const QJsonObject mision = doc.object();
    if (mision["formato"].toString() != "GRIFO-mision")
        return falla("No es un archivo de misión de GRIFO.");
    if (!mision["version"].isDouble() || mision["version"].toDouble() != 1.0)
        return falla(mision["version"].toDouble() > 1 ? "La misión se guardó con una versión más nueva de GRIFO."
                                                      : "La versión del archivo de misión no es válida.");
    // El vehículo debe ser exactamente uno de los conocidos: nada de suponer UGV si viene mal escrito
    const QString vehiculo = mision["vehiculo"].toString();
    if (vehiculo != "UGV" && vehiculo != "Quadcopter")
        return falla("Vehículo desconocido en la misión: «" + vehiculo + "» (se esperaba UGV o Quadcopter, el nombre interno del cuadricóptero).");
    if (!mision["waypoints"].isArray())
        return falla("La misión no tiene una lista de waypoints válida.");
    const QJsonArray lista = mision["waypoints"].toArray();
    if (lista.size() > kMaxWaypoints)
        return falla(QString("La misión tiene %1 waypoints; el máximo es %2.").arg(lista.size()).arg(kMaxWaypoints));

    // Leer todo antes de tocar la misión actual: si algo está mal, no se pierde nada
    QList<PuntoMision> puntos;
    for (int i = 0; i < lista.size(); ++i) {
        PuntoMision p;
        QString motivo;
        if (!jsonAPunto(lista[i], p, true, &motivo))
            return falla(QString("Waypoint %1: %2.").arg(i + 1).arg(motivo));
        puntos.append(p);
    }
    // Home: ausente o null = sin Home. Presente pero inválido = error (no se descarta en silencio)
    PuntoMision home;
    bool hayHome = false;
    if (!mision["home"].isNull() && !mision["home"].isUndefined()) {
        QString motivo;
        if (!jsonAPunto(mision["home"], home, false, &motivo))
            return falla("Home: " + motivo + ".");
        hayHome = true;
    }
    home.agl = 0.0;

    // Aplicar, en orden: primero los datos y la tabla, DESPUÉS el vehículo. Cambiar el vehículo
    // recalcula alturas al momento, y la tabla ya tiene que corresponder a la misión nueva.
    m_puntos = puntos;
    m_hayHome = hayHome;
    m_home = home;
    ui->mapa->setHome(hayHome, home.lat, home.lon);
    for (OperacionWidget *o : vistasOperacion())
        o->mapa()->setHome(hayHome, home.lat, home.lon);
    actualizarTabla();
    const int indiceVehiculo = vehiculo == "Quadcopter" ? 1 : 0;
    {
        const QSignalBlocker bloqueo(ui->cmbVehiculo);   // aplicamos el modo a mano, una sola vez
        ui->cmbVehiculo->setCurrentIndex(indiceVehiculo);
    }
    aplicarModoVehiculo(indiceVehiculo);   // incluye cargarDem: actualiza el terreno no escrito a mano

    // Centrar los mapas en la misión (el promedio de sus puntos)
    QList<PuntoMision> todos = m_puntos;
    if (m_hayHome)
        todos.append(m_home);
    if (!todos.isEmpty()) {
        double lat = 0, lon = 0;
        for (const PuntoMision &p : todos) { lat += p.lat; lon += p.lon; }
        ui->mapa->centrarEn(lat / todos.size(), lon / todos.size());
        for (OperacionWidget *o : vistasOperacion())
            o->mapa()->centrarEn(lat / todos.size(), lon / todos.size());
    }
    m_archivoMision = ruta;
    marcarModificada(false);
    return true;
}

void MainWindow::guardarMision()
{
    const QString carpeta = QSettings().value("mision/carpeta",
        QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation)).toString();
    const QString sugerido = m_archivoMision.isEmpty() ? carpeta + "/mision.json" : m_archivoMision;
    const QString ruta = QFileDialog::getSaveFileName(this, "Guardar misión", sugerido, "Misión de GRIFO (*.json)");
    if (ruta.isEmpty())
        return;
    QString error;
    if (!guardarMisionEn(ruta, &error)) {
        QMessageBox::warning(this, "No se pudo guardar", "No se pudo guardar la misión:\n" + error);
        return;
    }
    QSettings().setValue("mision/carpeta", QFileInfo(ruta).absolutePath());
    statusBar()->showMessage("Misión guardada: " + QFileInfo(ruta).fileName(), 4000);
}

void MainWindow::abrirMision()
{
    if (!confirmarDescartarCambios())
        return;
    const QString carpeta = QSettings().value("mision/carpeta",
        QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation)).toString();
    const QString ruta = QFileDialog::getOpenFileName(this, "Abrir misión", carpeta, "Misión de GRIFO (*.json)");
    if (ruta.isEmpty())
        return;
    QString error;
    if (!abrirMisionDe(ruta, &error)) {
        QMessageBox::warning(this, "No se pudo abrir", "No se pudo abrir la misión:\n" + error);
        return;
    }
    QSettings().setValue("mision/carpeta", QFileInfo(ruta).absolutePath());
    statusBar()->showMessage("Misión abierta: " + QFileInfo(ruta).fileName(), 4000);
}

void MainWindow::marcarModificada(bool modificada)
{
    setWindowModified(modificada);   // Qt pone el "*" en el lugar de "[*]" del título
    actualizarTitulo();
}

void MainWindow::actualizarTitulo()
{
    const QString nombre = m_archivoMision.isEmpty() ? QString("Misión sin guardar") : QFileInfo(m_archivoMision).fileName();
    setWindowTitle(QString("GRIFO — %1[*]%2").arg(nombre, m_usuario.isEmpty() ? QString() : " · " + m_usuario));
}

bool MainWindow::confirmarDescartarCambios()
{
    if (!isWindowModified())
        return true;
    const auto respuesta = QMessageBox::question(this, "Cambios sin guardar",
        "La misión tiene cambios sin guardar. ¿Quieres guardarlos?",
        QMessageBox::Save | QMessageBox::Discard | QMessageBox::Cancel, QMessageBox::Save);
    if (respuesta == QMessageBox::Cancel)
        return false;
    if (respuesta == QMessageBox::Save) {
        guardarMision();
        return !isWindowModified();   // si canceló el diálogo de guardar, no seguir
    }
    return true;   // descartar
}

void MainWindow::closeEvent(QCloseEvent *event)
{
    if (confirmarDescartarCambios())
        event->accept();
    else
        event->ignore();   // el usuario canceló: la ventana sigue abierta
}

// ----------------------------------------------------------------------------------------------
// Ubicación aproximada del PC (site survey): la primera vez que se abre GRIFO se localiza por IP
// y los mapas se centran allí; después se recuerda la última ubicación (sirve sin internet).
void MainWindow::prepararUbicacionPc()
{
    m_ubicacionPc = new UbicacionPc(this);
    connect(m_ubicacionPc, &UbicacionPc::encontrada, this,
            [this](double lat, double lon, const QString &lugar, double precisionKm) {
        QSettings s;
        s.setValue("ubicacionPc/lat", lat);
        s.setValue("ubicacionPc/lon", lon);
        s.setValue("ubicacionPc/lugar", lugar);
        s.setValue("ubicacionPc/precisionKm", precisionKm);
        mostrarUbicacionPc(lat, lon, lugar, precisionKm, true);
        m_btnUbicacion->setEnabled(true);
        statusBar()->showMessage(QString("◎ Este PC está en %1 (%2, %3; por IP, ± %4 km)")
                                     .arg(lugar.isEmpty() ? QString("la zona marcada") : lugar)
                                     .arg(lat, 0, 'f', 4).arg(lon, 0, 'f', 4).arg(precisionKm, 0, 'f', 0), 8000);
    });
    connect(m_ubicacionPc, &UbicacionPc::fallo, this, [this](const QString &motivo) {
        m_btnUbicacion->setEnabled(true);
        statusBar()->showMessage("◎ No se pudo ubicar el PC (¿sin internet?): " + motivo, 8000);
    });
    // El botón ◎ abre un menú: ubicar de nuevo y elegir qué se dibuja (cruz y círculo)
    QSettings s;
    auto *menu = new QMenu(m_btnUbicacion);
    QAction *ubicar = menu->addAction("◎ Ubicar este PC (por su IP)");
    menu->addSeparator();
    QAction *verCruz = menu->addAction("Mostrar la cruz «Este PC»");
    QAction *verCirculo = menu->addAction("Mostrar el círculo de precisión");
    verCruz->setCheckable(true);
    verCirculo->setCheckable(true);
    verCruz->setChecked(s.value("ubicacionPc/verCruz", true).toBool());
    verCirculo->setChecked(s.value("ubicacionPc/verCirculo", true).toBool());
    m_btnUbicacion->setMenu(menu);
    connect(ubicar, &QAction::triggered, this, [this] {
        m_btnUbicacion->setEnabled(false);
        statusBar()->showMessage("◎ Buscando la ubicación de este PC…");
        m_ubicacionPc->solicitar();
    });
    auto aplicarPartes = [this, verCruz, verCirculo] {
        QSettings().setValue("ubicacionPc/verCruz", verCruz->isChecked());
        QSettings().setValue("ubicacionPc/verCirculo", verCirculo->isChecked());
        for (MapWidget *m : mapasTodos())
            m->setPartesUbicacionPc(verCruz->isChecked(), verCirculo->isChecked());
    };
    connect(verCruz, &QAction::toggled, this, aplicarPartes);
    connect(verCirculo, &QAction::toggled, this, aplicarPartes);
    aplicarPartes();

    if (s.contains("ubicacionPc/lat")) {
        // Ya se ubicó antes: abrir los mapas allí sin consultar internet
        mostrarUbicacionPc(s.value("ubicacionPc/lat").toDouble(), s.value("ubicacionPc/lon").toDouble(),
                           s.value("ubicacionPc/lugar").toStringList().join(", "), s.value("ubicacionPc/precisionKm", 10.0).toDouble(),
                           true);
    } else if (!qEnvironmentVariableIsSet("GRIFO_SIN_UBICACION")) {
        // Primera vez: localizar automáticamente
        m_btnUbicacion->setEnabled(false);
        m_ubicacionPc->solicitar();
    }
}

void MainWindow::mostrarUbicacionPc(double lat, double lon, const QString &lugar, double precisionKm, bool centrar)
{
    for (MapWidget *m : mapasTodos()) {
        m->setUbicacionPc(true, lat, lon, lugar, precisionKm);
        if (centrar)
            m->irA(lat, lon, 13);   // zoom de ciudad: la ubicación por IP no da la calle
    }
}
