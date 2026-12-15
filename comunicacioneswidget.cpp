#include "comunicacioneswidget.h"
#include "tema.h"

#include "semaforowidget.h"

#include <QApplication>
#include <QBoxLayout>
#include <QClipboard>
#include <QComboBox>
#include <QDoubleSpinBox>
#include <QFormLayout>
#include <QGridLayout>
#include <QGroupBox>
#include <QLabel>
#include <QLineEdit>
#include <QProgressBar>
#include <QPushButton>
#include <QSettings>
#include <QSpinBox>
#include <QTextDocumentFragment>
#include <QToolButton>
#include <algorithm>

#ifdef GRIFO_SERIAL
#include <QSerialPortInfo>   // solo si Qt Serial Port está instalado (ver CMakeLists.txt)
#endif

namespace {
// Texto gris pequeño para las explicaciones (así no ocupan tanto)
QLabel *nota(const QString &texto, QWidget *padre)
{
    auto *l = new QLabel(texto, padre);
    l->setWordWrap(true);
    l->setStyleSheet("color: " + Tema::hex(Tema::TextoSec) + "; font-size: 11px;");
    return l;
}

QToolButton *botonRefrescar(QWidget *padre)
{
    auto *b = new QToolButton(padre);
    b->setText("↻");
    b->setToolTip("Buscar puertos de nuevo");
    return b;
}

QComboBox *listaPuertos(QWidget *padre)
{
    auto *c = new QComboBox(padre);
    c->setEditable(true);   // se puede escribir el puerto a mano
    c->setMinimumWidth(220);
    return c;
}

// Una fila "etiqueta: valor" de la calidad del enlace
QLabel *valor(const QString &nombre, QWidget *padre)
{
    auto *l = new QLabel("—", padre);
    l->setObjectName(nombre);
    l->setTextInteractionFlags(Qt::TextSelectableByMouse);
    return l;
}
}

ComunicacionesWidget::ComunicacionesWidget(QWidget *parent)
    : QWidget(parent)
{
    auto *capa = new QHBoxLayout(this);
    auto *izquierda = new QVBoxLayout;
    auto *derecha = new QVBoxLayout;
    izquierda->addWidget(crearDatalink());
    izquierda->addWidget(crearRtk());
    izquierda->addStretch(1);
    derecha->addWidget(crearCamara());
    derecha->addWidget(crearCalidad());
    derecha->addWidget(crearPruebaXbee());
    derecha->addStretch(1);
    capa->addLayout(izquierda, 1);
    capa->addLayout(derecha, 1);

    refrescarPuertos();

    // Restaurar lo de la última sesión
    QSettings s;
    m_cmbPuerto->setCurrentText(s.value("datalink/puerto").toString());
    const int baudios = s.value("datalink/baudios", 115200).toInt();
    m_cmbBaudios->setCurrentIndex((std::max)(0, m_cmbBaudios->findData(baudios)));
    m_cmbPerfil->setCurrentIndex(std::clamp(s.value("datalink/perfil", 1).toInt(), 0, 2));
    m_spnSysGcs->setValue(s.value("datalink/sysidGcs", 255).toInt());
    m_spnSysVehiculo->setValue(s.value("datalink/sysidVehiculo", 1).toInt());
    m_grpRtk->setChecked(s.value("rtk/habilitado", false).toBool());
    m_cmbPuertoRtk->setCurrentText(s.value("rtk/puerto").toString());
    m_cmbBaudiosRtk->setCurrentIndex(std::clamp(s.value("rtk/baudios", 0).toInt(), 0, m_cmbBaudiosRtk->count() - 1));
    m_cmbModoRtk->setCurrentIndex(std::clamp(s.value("rtk/modo", 0).toInt(), 0, 1));
    m_spnSurveyTiempo->setValue(s.value("rtk/surveyTiempo", 120).toInt());
    m_spnSurveyPrecision->setValue(s.value("rtk/surveyPrecision", 2.0).toDouble());
    m_ledUrlCamara->setText(s.value("camara/url", "rtsp://192.168.1.50:8554/camara").toString());
    m_spnLineas->setValue(s.value("xbee/lineas", 500).toInt());
    m_spnLongitud->setValue(s.value("xbee/longitud", 64).toInt());
    m_cmbModoPrueba->setCurrentIndex(std::clamp(s.value("xbee/modo", 0).toInt(), 0, 1));
    m_cargando = false;

    // Cualquier cambio se recuerda para la próxima vez
    for (QComboBox *c : {m_cmbPuerto, m_cmbPuertoRtk})
        connect(c, &QComboBox::currentTextChanged, this, &ComunicacionesWidget::guardar);
    for (QComboBox *c : {m_cmbBaudios, m_cmbPerfil, m_cmbBaudiosRtk, m_cmbModoRtk, m_cmbModoPrueba})
        connect(c, &QComboBox::currentIndexChanged, this, &ComunicacionesWidget::guardar);
    for (QSpinBox *c : {m_spnSysGcs, m_spnSysVehiculo, m_spnSurveyTiempo, m_spnLineas, m_spnLongitud})
        connect(c, &QSpinBox::valueChanged, this, &ComunicacionesWidget::guardar);
    connect(m_spnSurveyPrecision, &QDoubleSpinBox::valueChanged, this, &ComunicacionesWidget::guardar);
    connect(m_ledUrlCamara, &QLineEdit::editingFinished, this, &ComunicacionesWidget::guardar);

    connect(m_cmbBaudios, &QComboBox::currentIndexChanged, this, &ComunicacionesWidget::actualizarPresupuesto);
    connect(m_cmbPerfil, &QComboBox::currentIndexChanged, this, [this](int p) {
        actualizarPresupuesto();
        emit perfilCambiado(p);   // con MAVLink: PARAM_SET TELEMPROFILE (con eco)
    });
    connect(m_grpRtk, &QGroupBox::toggled, this, [this](bool usar) {
        aplicarRtk();
        guardar();
        emit baseRtkCambiada(usar);
    });
    connect(m_cmbModoRtk, &QComboBox::currentIndexChanged, this, &ComunicacionesWidget::aplicarRtk);
    actualizarPresupuesto();
    aplicarRtk();
}

// ------------------------------------------------------------------ Datalink

QGroupBox *ComunicacionesWidget::crearDatalink()
{
    auto *g = new QGroupBox("Enlace de datos · XBee-PRO 900HP (MAVLink 2)", this);
    auto *f = new QFormLayout(g);

    auto *filaPuerto = new QHBoxLayout;
    m_cmbPuerto = listaPuertos(g);
    m_cmbPuerto->setObjectName("cmbPuerto");
    auto *refrescar = botonRefrescar(g);
    filaPuerto->addWidget(m_cmbPuerto, 1);
    filaPuerto->addWidget(refrescar);
    f->addRow("Puerto serie", filaPuerto);
    connect(refrescar, &QToolButton::clicked, this, &ComunicacionesWidget::refrescarPuertos);

    m_cmbBaudios = new QComboBox(g);
    m_cmbBaudios->setObjectName("cmbBaudios");
    for (int b : {57600, 115200, 230400})
        m_cmbBaudios->addItem(QString::number(b) + (b == 115200 ? "  (ICD)" : ""), b);
    m_cmbBaudios->setToolTip("Debe coincidir con el parámetro BD de los dos XBee. El ICD usa 115200 8N1");
    f->addRow("Velocidad (baudios)", m_cmbBaudios);

    m_cmbPerfil = new QComboBox(g);
    m_cmbPerfil->setObjectName("cmbPerfil");
    m_cmbPerfil->addItem("MÍNIMO — enlace malo o largo alcance");
    m_cmbPerfil->addItem("NORMAL — operación");
    m_cmbPerfil->addItem("AJUSTE EN MESA — vehículo cerca");
    m_cmbPerfil->setToolTip("Parámetro TELEMPROFILE: qué mensajes envía el vehículo y a qué tasa (5 Hz o 1 Hz). "
                            "Tabla en el ICD, sección 6");
    f->addRow("Perfil de telemetría", m_cmbPerfil);
    m_lblPresupuesto = nota(QString(), g);
    m_lblPresupuesto->setObjectName("lblPresupuesto");
    f->addRow(QString(), m_lblPresupuesto);

    auto *filaIds = new QHBoxLayout;
    m_spnSysGcs = new QSpinBox(g);
    m_spnSysGcs->setRange(1, 255);
    m_spnSysGcs->setToolTip("sysid de GRIFO (ICD: 255)");
    m_spnSysVehiculo = new QSpinBox(g);
    m_spnSysVehiculo->setRange(1, 254);
    m_spnSysVehiculo->setToolTip("sysid del vehículo (ICD: UGV = 1, quads = 2, 3…)");
    filaIds->addWidget(new QLabel("GRIFO", g));
    filaIds->addWidget(m_spnSysGcs);
    filaIds->addSpacing(12);
    filaIds->addWidget(new QLabel("Vehículo", g));
    filaIds->addWidget(m_spnSysVehiculo);
    filaIds->addStretch(1);
    f->addRow("ID (sysid)", filaIds);
    f->addRow("Protocolo", new QLabel("MAVLink 2 · dialecto grifo.xml v1 (incluido en GRIFO)", g));

    auto *filaConectar = new QHBoxLayout;
    m_btnConectar = new QPushButton("Conectar", g);
    m_lblEstado = new QLabel("● Desconectado", g);
    m_lblEstado->setWordWrap(true);
    filaConectar->addWidget(m_btnConectar);
    filaConectar->addWidget(m_lblEstado, 1);
    f->addRow(filaConectar);
    connect(m_btnConectar, &QPushButton::clicked, this, [this] {
        m_lblEstado->setText("● Pendiente: la conexión MAVLink se implementará en el siguiente paso");
    });
    return g;
}

int ComunicacionesWidget::bytesPorSegundo(bool quad, int perfil)
{
    // ICD, sección 6 (bajada, vehículo → GCS)
    static const int ugv[3] = {459, 1424, 1620};
    static const int uav[3] = {499, 1494, 1690};
    perfil = std::clamp(perfil, 0, 2);
    return quad ? uav[perfil] : ugv[perfil];
}

int ComunicacionesWidget::perfilTelemetria() const
{
    return m_cmbPerfil->currentIndex();
}

void ComunicacionesWidget::actualizarPresupuesto()
{
    const int p = m_cmbPerfil->currentIndex();
    const double uart = m_cmbBaudios->currentData().toInt() / 10.0;   // B/s (8N1)
    const int bUgv = bytesPorSegundo(false, p), bUav = bytesPorSegundo(true, p);
    m_lblPresupuesto->setText(QString("Bajada ≈ UGV %1 B/s (%2 %) · Quad %3 B/s (%4 %) de la UART. "
                                      "Regla: < 50 % del caudal medido del XBee (prueba de la derecha).")
                                  .arg(bUgv).arg(100.0 * bUgv / uart, 0, 'f', 1)
                                  .arg(bUav).arg(100.0 * bUav / uart, 0, 'f', 1));
}

// ------------------------------------------------------------------ Base RTK

QGroupBox *ComunicacionesWidget::crearRtk()
{
    m_grpRtk = new QGroupBox("Base RTK u-blox ZED-F9P (uso futuro)", this);
    m_grpRtk->setObjectName("grpRtk");
    m_grpRtk->setCheckable(true);   // la casilla del título = "usar base RTK"; sin marcar se pliega
    m_grpRtk->setToolTip("Marca para usar la base: enviará correcciones RTCM al vehículo (GPS_RTCM_DATA)");
    auto *capa = new QVBoxLayout(m_grpRtk);
    m_contenidoRtk = new QWidget(m_grpRtk);
    capa->addWidget(m_contenidoRtk);
    auto *rej = new QGridLayout(m_contenidoRtk);
    rej->setContentsMargins(0, 0, 0, 0);

    m_cmbPuertoRtk = listaPuertos(m_contenidoRtk);
    auto *refrescar = botonRefrescar(m_contenidoRtk);
    connect(refrescar, &QToolButton::clicked, this, &ComunicacionesWidget::refrescarPuertos);
    m_cmbBaudiosRtk = new QComboBox(m_contenidoRtk);
    m_cmbBaudiosRtk->addItems({"38400 (F9P de fábrica)", "115200", "230400", "460800"});
    m_cmbBaudiosRtk->setToolTip("Por USB la velocidad no importa; por la UART1 del F9P, de fábrica es 38400");
    m_cmbModoRtk = new QComboBox(m_contenidoRtk);
    m_cmbModoRtk->addItems({"Survey-in (calcula su posición)", "Posición fija (coordenadas conocidas)"});
    m_spnSurveyTiempo = new QSpinBox(m_contenidoRtk);
    m_spnSurveyTiempo->setRange(10, 86400);
    m_spnSurveyTiempo->setSuffix(" s");
    m_spnSurveyPrecision = new QDoubleSpinBox(m_contenidoRtk);
    m_spnSurveyPrecision->setRange(0.01, 50.0);
    m_spnSurveyPrecision->setDecimals(2);
    m_spnSurveyPrecision->setSuffix(" m");
    m_spnSurveyPrecision->setToolTip("La base deja de promediar cuando su posición es mejor que esto");

    auto *filaPuerto = new QHBoxLayout;
    filaPuerto->addWidget(m_cmbPuertoRtk, 1);
    filaPuerto->addWidget(refrescar);
    rej->addWidget(new QLabel("Puerto", m_contenidoRtk), 0, 0);
    rej->addLayout(filaPuerto, 0, 1, 1, 3);
    rej->addWidget(new QLabel("Baudios", m_contenidoRtk), 1, 0);
    rej->addWidget(m_cmbBaudiosRtk, 1, 1);
    rej->addWidget(new QLabel("Modo", m_contenidoRtk), 1, 2);
    rej->addWidget(m_cmbModoRtk, 1, 3);
    rej->addWidget(new QLabel("Survey-in: tiempo mín.", m_contenidoRtk), 2, 0);
    rej->addWidget(m_spnSurveyTiempo, 2, 1);
    rej->addWidget(new QLabel("precisión", m_contenidoRtk), 2, 2);
    rej->addWidget(m_spnSurveyPrecision, 2, 3);
    rej->setColumnStretch(1, 1);
    rej->setColumnStretch(3, 1);

    auto *filaConectar = new QHBoxLayout;
    auto *btn = new QPushButton("Conectar base", m_contenidoRtk);
    m_lblEstadoRtk = new QLabel("● Desconectada", m_contenidoRtk);
    filaConectar->addWidget(btn);
    filaConectar->addWidget(m_lblEstadoRtk, 1);
    rej->addLayout(filaConectar, 3, 0, 1, 4);
    rej->addWidget(nota("Correcciones RTCM3 ≈ 0.5–1 kB/s hacia el vehículo por el XBee. El vehículo necesita su "
                        "propio ZED-F9P: el M9N no usa RTK.", m_contenidoRtk), 4, 0, 1, 4);
    connect(btn, &QPushButton::clicked, this, [this] {
        m_lblEstadoRtk->setText("● Pendiente: la lectura de la base RTK se implementará más adelante");
    });
    return m_grpRtk;
}

void ComunicacionesWidget::aplicarRtk()
{
    // Sin usar, el recuadro se pliega para no ocupar sitio (queda solo la casilla del título)
    m_contenidoRtk->setVisible(m_grpRtk->isChecked());
    m_grpRtk->setFlat(!m_grpRtk->isChecked());
    m_grpRtk->setMaximumHeight(m_grpRtk->isChecked() ? QWIDGETSIZE_MAX : m_grpRtk->fontMetrics().height() + 8);
    const bool surveyIn = m_cmbModoRtk->currentIndex() == 0;
    m_spnSurveyTiempo->setEnabled(surveyIn);
    m_spnSurveyPrecision->setEnabled(surveyIn);
}

bool ComunicacionesWidget::baseRtkHabilitada() const
{
    return m_grpRtk->isChecked();
}

// ------------------------------------------------------------------ Cámara

QGroupBox *ComunicacionesWidget::crearCamara()
{
    auto *g = new QGroupBox("Cámara · Raspberry Pi por Wi-Fi", this);
    auto *f = new QFormLayout(g);
    auto *fila = new QHBoxLayout;
    m_ledUrlCamara = new QLineEdit(g);
    m_ledUrlCamara->setObjectName("ledUrlCamara");
    m_ledUrlCamara->setPlaceholderText("rtsp://192.168.1.50:8554/camara");
    auto *probar = new QPushButton("Probar", g);
    fila->addWidget(m_ledUrlCamara, 1);
    fila->addWidget(probar);
    f->addRow("URL del video", fila);
    m_lblEstadoCamara = new QLabel("● Sin probar", g);
    f->addRow("Estado", m_lblEstadoCamara);
    f->addRow(nota("El video no va por el XBee: usa la Wi-Fi de la RPi4. Se ve en la pestaña Cámara.", g));
    connect(probar, &QPushButton::clicked, this, [this] {
        m_lblEstadoCamara->setText(m_ledUrlCamara->text().trimmed().isEmpty()
                                       ? "● Escribe primero la URL del video"
                                       : "● Pendiente: el video se implementará en la pestaña Cámara");
    });
    return g;
}

// ------------------------------------------------------------------ Calidad del enlace

QGroupBox *ComunicacionesWidget::crearCalidad()
{
    auto *g = new QGroupBox("Calidad del enlace", this);
    auto *rej = new QGridLayout(g);
    auto *led = new SemaforoWidget(14, g);
    led->setApagado(true);
    led->setObjectName("ledHeartbeat");
    auto *filaHb = new QHBoxLayout;
    filaHb->addWidget(led);
    filaHb->addWidget(valor("lblHeartbeat", g), 1);
    // Dos columnas: bajada (lo mide GRIFO) y subida (lo mide el vehículo: GRIFO_LINK_STATS)
    rej->addWidget(new QLabel("Heartbeat del vehículo", g), 0, 0);
    rej->addLayout(filaHb, 0, 1);
    rej->addWidget(new QLabel("RSSI (RADIO_STATUS)", g), 0, 2);
    rej->addWidget(valor("lblRssi", g), 0, 3);
    rej->addWidget(new QLabel("<b>Bajada</b> (vehículo → GRIFO)", g), 1, 0, 1, 2);
    rej->addWidget(new QLabel("<b>Subida</b> (GRIFO → vehículo)", g), 1, 2, 1, 2);
    rej->addWidget(new QLabel("Paquetes / perdidos", g), 2, 0);
    rej->addWidget(valor("lblBajadaPaquetes", g), 2, 1);
    rej->addWidget(new QLabel("Paquetes / perdidos", g), 2, 2);
    rej->addWidget(valor("lblSubidaPaquetes", g), 2, 3);
    rej->addWidget(new QLabel("Caudal (uso de la UART)", g), 3, 0);
    rej->addWidget(valor("lblBajadaCaudal", g), 3, 1);
    rej->addWidget(new QLabel("Errores CRC / desbordes", g), 3, 2);
    rej->addWidget(valor("lblSubidaErrores", g), 3, 3);
    rej->setColumnStretch(1, 1);
    rej->setColumnStretch(3, 1);
    rej->addWidget(nota("Se llenará al conectar el enlace de datos (MAVLink): la bajada la mide GRIFO por la secuencia "
                        "de los paquetes; la subida la informa el vehículo en GRIFO_LINK_STATS.", g), 4, 0, 1, 4);
    return g;
}

// ------------------------------------------------------------------ Prueba del XBee

QGroupBox *ComunicacionesWidget::crearPruebaXbee()
{
    auto *g = new QGroupBox("Prueba del XBee · líneas numeradas (modo transparente)", this);
    auto *rej = new QGridLayout(g);
    m_prueba = new PruebaXbee(this);

    m_spnLineas = new QSpinBox(g);
    m_spnLineas->setObjectName("spnLineas");
    m_spnLineas->setRange(10, 100000);
    m_spnLongitud = new QSpinBox(g);
    m_spnLongitud->setObjectName("spnLongitud");
    m_spnLongitud->setRange(8, 200);
    m_spnLongitud->setSuffix(" letras");
    m_cmbModoPrueba = new QComboBox(g);
    m_cmbModoPrueba->setObjectName("cmbModoPrueba");
    m_cmbModoPrueba->addItem("Eco: el otro lado devuelve todo (DIN unido a DOUT o la Zynq)");
    m_cmbModoPrueba->addItem("Solo envío: revisar en RealTerm o en la Zynq");
    m_btnPrueba = new QPushButton("▶ Iniciar prueba", g);
    m_btnPrueba->setObjectName("btnPruebaXbee");
    m_btnPrueba->setMinimumWidth(m_btnPrueba->fontMetrics().horizontalAdvance("▶ Iniciar prueba") + 30);
    m_barra = new QProgressBar(g);
    m_barra->setTextVisible(true);
    m_barra->setMaximumHeight(16);
    m_lblResultado = new QLabel(g);
    m_lblResultado->setObjectName("lblResultadoXbee");
    m_lblResultado->setWordWrap(true);
    m_lblResultado->setTextInteractionFlags(Qt::TextSelectableByMouse);
    auto *copiar = new QPushButton("Copiar", g);
    copiar->setToolTip("Copia el resultado (para pegarlo en tu bitácora)");

    rej->addWidget(new QLabel("Líneas", g), 0, 0);
    rej->addWidget(m_spnLineas, 0, 1);
    rej->addWidget(new QLabel("Largo de cada línea", g), 0, 2);
    rej->addWidget(m_spnLongitud, 0, 3);
    rej->addWidget(new QLabel("Modo", g), 1, 0);
    rej->addWidget(m_cmbModoPrueba, 1, 1, 1, 3);
    auto *filaBotones = new QHBoxLayout;
    filaBotones->addWidget(m_btnPrueba);
    filaBotones->addWidget(m_barra, 1);
    filaBotones->addWidget(copiar);
    rej->addLayout(filaBotones, 2, 0, 1, 4);
    rej->addWidget(m_lblResultado, 3, 0, 1, 4);
    rej->setColumnStretch(1, 1);
    rej->setColumnStretch(3, 1);

    if (!PruebaXbee::disponible()) {
        m_btnPrueba->setEnabled(false);
        m_lblResultado->setText("Instala Qt Serial Port para usar la prueba.");
    } else {
        m_lblResultado->setText("Usa el puerto y la velocidad del enlace de datos. Formato: «000123 ABCD… 5A». "
                                "Desconecta el enlace de datos antes (el puerto no se puede compartir).");
        m_lblResultado->setStyleSheet("color: " + Tema::hex(Tema::TextoSec) + "; font-size: 11px;");
    }

    connect(m_btnPrueba, &QPushButton::clicked, this, [this] {
        if (m_prueba->enCurso()) {
            m_prueba->detener();
            return;
        }
        const QString puerto = m_cmbPuerto->currentText().trimmed();
        if (puerto.isEmpty()) {
            m_lblResultado->setText("Elige primero el puerto serie en el recuadro Enlace de datos.");
            return;
        }
        m_lblResultado->setStyleSheet(QString());
        m_lblResultado->setText("Prueba en curso…");
        m_barra->setRange(0, m_spnLineas->value());
        m_barra->setValue(0);
        if (m_prueba->iniciar(puerto, m_cmbBaudios->currentData().toInt(), m_spnLineas->value(),
                              m_spnLongitud->value(), m_cmbModoPrueba->currentIndex() == 0))
            m_btnPrueba->setText("■ Detener");
    });
    connect(m_prueba, &PruebaXbee::progreso, this, [this](int enviadas, int recibidas, int total) {
        m_barra->setMaximum(total);
        m_barra->setValue(m_cmbModoPrueba->currentIndex() == 0 ? recibidas : enviadas);
        m_barra->setFormat(QString("enviadas %1 · recibidas %2").arg(enviadas).arg(recibidas));
    });
    connect(m_prueba, &PruebaXbee::terminada, this, [this](const PruebaXbee::Resultado &r, const QString &error) {
        m_btnPrueba->setText("▶ Iniciar prueba");
        QString texto = r.resumen().toHtmlEscaped().replace('\n', "<br>");
        if (!error.isEmpty())
            texto = "<span style='color:" + Tema::hex(Tema::Error) + "'>" + error.toHtmlEscaped() + "</span>"
                    + (r.enviadas ? "<br>" + texto : QString());
        else if (r.eco)
            texto = QString("<b style='color:%1'>%2</b> · ").arg(r.perdidaPct() < 1 && r.corruptas == 0 ? Tema::hex(Tema::Ok) : Tema::hex(Tema::Error))
                        .arg(r.perdidaPct() < 1 && r.corruptas == 0 ? "Enlace OK" : "Pérdidas")
                    + texto;
        m_lblResultado->setText(texto);
    });
    connect(copiar, &QPushButton::clicked, this, [this] {
        QApplication::clipboard()->setText(QTextDocumentFragment::fromHtml(m_lblResultado->text()).toPlainText());
    });
    return g;
}

// ------------------------------------------------------------------ Puertos y ajustes

void ComunicacionesWidget::refrescarPuertos()
{
    // Las dos listas (datalink y base RTK) muestran los mismos puertos del sistema
    QStringList puertos;
#ifdef GRIFO_SERIAL
    for (const QSerialPortInfo &info : QSerialPortInfo::availablePorts()) {
#ifdef Q_OS_MACOS
        // En Mac cada puerto aparece dos veces (tty.* y cu.*); para enviar se usa cu.*
        if (!info.portName().startsWith("cu."))
            continue;
#endif
        puertos << info.systemLocation();   // /dev/cu.usbserial-… en Mac, COM3 en Windows
    }
    const QString vacio = "No se encontraron puertos serie";
#else
    const QString vacio = "Instala Qt Serial Port para listar los puertos";
#endif
    for (QComboBox *lista : {m_cmbPuerto, m_cmbPuertoRtk}) {
        if (!lista)
            continue;
        const QString actual = lista->currentText();
        const QSignalBlocker bloqueo(lista);   // no guardar ajustes mientras se rellena
        lista->clear();
        lista->addItems(puertos);
        if (puertos.isEmpty())
            lista->lineEdit()->setPlaceholderText(vacio);
        lista->setCurrentText(actual);
    }
}

void ComunicacionesWidget::guardar() const
{
    if (m_cargando)
        return;
    QSettings s;
    s.setValue("datalink/puerto", m_cmbPuerto->currentText());
    s.setValue("datalink/baudios", m_cmbBaudios->currentData().toInt());
    s.setValue("datalink/perfil", m_cmbPerfil->currentIndex());
    s.setValue("datalink/sysidGcs", m_spnSysGcs->value());
    s.setValue("datalink/sysidVehiculo", m_spnSysVehiculo->value());
    s.setValue("rtk/habilitado", m_grpRtk->isChecked());
    s.setValue("rtk/puerto", m_cmbPuertoRtk->currentText());
    s.setValue("rtk/baudios", m_cmbBaudiosRtk->currentIndex());
    s.setValue("rtk/modo", m_cmbModoRtk->currentIndex());
    s.setValue("rtk/surveyTiempo", m_spnSurveyTiempo->value());
    s.setValue("rtk/surveyPrecision", m_spnSurveyPrecision->value());
    s.setValue("camara/url", m_ledUrlCamara->text().trimmed());
    s.setValue("xbee/lineas", m_spnLineas->value());
    s.setValue("xbee/longitud", m_spnLongitud->value());
    s.setValue("xbee/modo", m_cmbModoPrueba->currentIndex());
}
