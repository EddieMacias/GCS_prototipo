#include "saludsistemawidget.h"
#include "tema.h"

#include "checklistmision.h"
#include "saludsistema.h"
#include "semaforowidget.h"
#include "telemetriavehiculo.h"

#include <QCheckBox>
#include <QComboBox>
#include <QDateTime>
#include <QDoubleSpinBox>
#include <QGridLayout>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QLabel>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QRandomGenerator>
#include <QtMath>
#include <cmath>
#include <QSettings>
#include <QTimer>
#include <QVBoxLayout>
#include <algorithm>

namespace {
// La Zynq envía GRIFO_SENSOR_HEALTH a 5 Hz (cada 20 ticks del contador de 100 Hz);
// en el perfil MÍNIMO, a 1 Hz
constexpr int kPeriodoSaludMs = 200;
QString textoBits(quint32 v, int n)
{
    QString bits;
    for (int s = n - 1; s >= 0; --s)
        bits += (v >> s) & 1u ? '1' : '0';
    return bits;
}

// Funciones (no constantes globales): el tema se lee de los ajustes, ya creada la aplicación
QString estiloVerde() { return "color:" + Tema::hex(Tema::Ok) + "; font-weight:bold"; }
QString estiloRojo() { return "color:" + Tema::hex(Tema::Error) + "; font-weight:bold"; }
}

SaludSistemaWidget::SaludSistemaWidget(SaludSistema *salud, ChecklistMision *checklist, QWidget *parent)
    : QWidget(parent), m_salud(salud), m_checklist(checklist)
{
    auto *raiz = new QVBoxLayout(this);

    // --- 1) Vehículo y semáforo general --------------------------------------------------
    auto *cabecera = new QHBoxLayout;
    m_ledGeneral = new SemaforoWidget(44, this);
    m_lblGeneral = new QLabel(this);
    m_lblVariable = new QLabel(this);
    m_lblVariable->setTextInteractionFlags(Qt::TextSelectableByMouse);
    auto *textos = new QVBoxLayout;
    textos->addWidget(m_lblGeneral);
    textos->addWidget(m_lblVariable);
    cabecera->addWidget(m_ledGeneral);
    cabecera->addLayout(textos, 1);
    cabecera->addSpacing(20);
    cabecera->addWidget(new QLabel("<b>Vehículo:</b>", this));
    m_cmbVehiculo = new QComboBox(this);
    m_cmbVehiculo->addItems({"UGV (terrestre)", "Cuadricóptero (aéreo)"});   // mismo orden que la pestaña Misión
    m_cmbVehiculo->setCurrentIndex(salud->vehiculo());
    cabecera->addWidget(m_cmbVehiculo, 0, Qt::AlignTop);
    raiz->addLayout(cabecera);

    // --- 2) Posicionamiento GNSS: modo (GPS / DGPS / RTK float / RTK fixed) ---------------
    auto *grupoGnss = new QGroupBox("Posicionamiento GNSS", this);
    auto *capaGnss = new QHBoxLayout(grupoGnss);
    m_lblModoGnss = new QLabel(grupoGnss);
    m_lblModoGnss->setStyleSheet("font-size:14px");
    m_lblBaseRtk = new QLabel(grupoGnss);
    m_lblBaseRtk->setStyleSheet("color: " + Tema::hex(Tema::TextoSec));
    // Tres líneas cortas (el mismo alto que el bloque de la izquierda) alineadas a la derecha;
    // la explicación completa queda en la ayuda (ⓘ)
    m_lblBaseRtk->setAlignment(Qt::AlignRight | Qt::AlignTop);
    capaGnss->addWidget(m_lblModoGnss);
    capaGnss->addStretch(1);
    capaGnss->addWidget(m_lblBaseRtk, 0, Qt::AlignTop);
    raiz->addWidget(grupoGnss);

    // --- 3) Tabla de sensores ------------------------------------------------------------
    m_grupoSensores = new QGroupBox("Sensores conectados (rojo = sin datos durante su timeout)  ⓘ", this);
    m_grupoSensores->setToolTip("La Zynq cuenta las tramas válidas de cada sensor y las envía en GRIFO_SENSOR_HEALTH "
                                "(5 Hz; 1 Hz en el perfil MÍNIMO).<br>Si el contador de un sensor no cambia durante su "
                                "timeout, su semáforo pasa a rojo.<br>El timeout debe ser mayor que dos mensajes "
                                "(0,4 s a 5 Hz; 2 s a 1 Hz).");
    new QVBoxLayout(m_grupoSensores);
    raiz->addWidget(m_grupoSensores);

    // --- Abajo, en dos columnas: eventos (crecen con la ventana) | simulador ----------------
    auto *filaAbajo = new QHBoxLayout;
    raiz->addLayout(filaAbajo, 1);

    // --- 3) Eventos de los sensores ------------------------------------------------------
    auto *grupoReg = new QGroupBox("Eventos de los sensores", this);
    auto *capaReg = new QVBoxLayout(grupoReg);
    m_registro = new QPlainTextEdit(grupoReg);
    m_registro->setReadOnly(true);
    m_registro->setMaximumBlockCount(500);
    m_registro->setMinimumHeight(60);   // crece con la ventana
    capaReg->addWidget(m_registro);
    filaAbajo->addWidget(grupoReg, 1);

    // --- 4) Simulador: hace de vehículo para las dos pestañas (System Health y Checklist) ---
    auto *grupoSim = new QGroupBox("Simulador (prueba sin vehículo)", this);
    auto *capaSim = new QVBoxLayout(grupoSim);
    // Columna compacta: una idea por fila
    auto *filaSim = new QHBoxLayout;
    auto *filaFallas = new QHBoxLayout;
    auto *filaFix = new QHBoxLayout;
    auto *filaEnlace = new QHBoxLayout;
    m_chkSimular = new QCheckBox("Simular el vehículo", grupoSim);
    m_chkSimular->setStyleSheet("font-weight: bold");
    capaSim->addWidget(m_chkSimular);
    capaSim->addLayout(filaFallas);
    capaSim->addLayout(filaFix);
    capaSim->addLayout(filaSim);
    capaSim->addLayout(filaEnlace);
    filaFallas->addWidget(new QLabel("Fallar:", grupoSim));
    m_cajaFallas = new QWidget(grupoSim);
    new QHBoxLayout(m_cajaFallas);
    m_cajaFallas->layout()->setContentsMargins(0, 0, 0, 0);
    filaFallas->addWidget(m_cajaFallas);
    filaFallas->addStretch();
    m_cmbFixSim = new QComboBox(grupoSim);
    m_cmbFixSim->addItems({"Sin fix", "GPS 3D", "DGPS (SBAS)"});
    m_cmbFixSim->setCurrentIndex(1);
    m_cmbFix2Sim = new QComboBox(grupoSim);
    m_cmbFix2Sim->addItems({"No instalado", "Sin fix", "GPS 3D", "RTK float", "RTK fixed"});
    m_chkBateriaBaja = new QCheckBox("Batería baja", grupoSim);
    m_chkCortarEnlace = new QCheckBox("Cortar enlace", grupoSim);
    m_chkEcoCorrupto = new QCheckBox("Eco corrupto", grupoSim);
    m_chkEcoCorrupto->setToolTip("Un dato vuelve distinto en el eco de un envío");
    m_chkPerderEco = new QCheckBox("Perder un eco", grupoSim);
    filaFix->addWidget(new QLabel("M9N:", grupoSim));
    filaFix->addWidget(m_cmbFixSim);
    filaFix->addWidget(new QLabel("F9P:", grupoSim));
    filaFix->addWidget(m_cmbFix2Sim);
    filaFix->addStretch();
    filaSim->addWidget(m_chkBateriaBaja);
    filaSim->addStretch();
    filaEnlace->addWidget(new QLabel("Enlace:", grupoSim));
    filaEnlace->addWidget(m_chkCortarEnlace);
    filaEnlace->addWidget(m_chkEcoCorrupto);
    filaEnlace->addWidget(m_chkPerderEco);
    filaEnlace->addStretch();

    // UGV simulado: velocidad y arranque automático (solo simulación: con el vehículo real,
    // la misión siempre se inicia desde el Checklist completo)
    auto *filaUgv = new QHBoxLayout;
    capaSim->addLayout(filaUgv);
    QSettings ajustesSim;
    m_spnVelSim = new QDoubleSpinBox(grupoSim);
    m_spnVelSim->setObjectName("velocidadSimulada");
    m_spnVelSim->setRange(0.1, 10.0);
    m_spnVelSim->setSingleStep(0.1);
    m_spnVelSim->setDecimals(1);
    m_spnVelSim->setSuffix(" m/s");
    m_spnVelSim->setValue(std::clamp(ajustesSim.value("simulador/velocidad", 1.0).toDouble(), 0.1, 10.0));
    m_spnVelSim->setToolTip("Velocidad de crucero del UGV simulado; se puede cambiar mientras se mueve");
    m_chkArranqueSim = new QCheckBox("Recorrer la misión (sin lista de comprobación)", grupoSim);
    m_chkArranqueSim->setObjectName("arranqueAutomaticoSimulado");
    m_chkArranqueSim->setChecked(ajustesSim.value("simulador/arranqueAutomatico", true).toBool());
    m_chkArranqueSim->setToolTip("Solo en simulación: al marcar «Simular el vehículo», el UGV empieza a recorrer la misión cargada.\n"
                                 "Sin marcar, arranca con «Iniciar misión automática» de la Lista de comprobación, como el vehículo real.");
    filaUgv->addWidget(new QLabel("UGV simulado:", grupoSim));
    filaUgv->addWidget(m_spnVelSim);
    filaUgv->addStretch();
    capaSim->addWidget(m_chkArranqueSim);
    capaSim->addStretch();
    connect(m_spnVelSim, &QDoubleSpinBox::valueChanged, this, [this](double v) {
        QSettings().setValue("simulador/velocidad", v);
        emit velocidadSimuladaCambiada(v);
    });
    connect(m_chkArranqueSim, &QCheckBox::toggled, this, [](bool marcado) {
        QSettings().setValue("simulador/arranqueAutomatico", marcado);
    });
    filaAbajo->addWidget(grupoSim, 0);

    // --- Conexiones ------------------------------------------------------------------------
    m_simReloj = new QTimer(this);
    connect(m_simReloj, &QTimer::timeout, this, &SaludSistemaWidget::pasoSimulador);
    connect(m_chkSimular, &QCheckBox::toggled, this, [this](bool activo) {
        if (activo) {
            m_simReloj->start(kPeriodoSaludMs);   // GRIFO_SENSOR_HEALTH a 5 Hz, como la Zynq real
            m_simOrigen = SimOrigen();            // el vehículo "arranca": aún no tiene origen
            m_checklist->olvidarOrigen();
        }
        else        m_simReloj->stop();
        registrar(activo ? "Simulador activado" : "Simulador detenido");
        emit simulacionCambiada(activo);
    });

    // El simulador hace de vehículo: devuelve cada elemento (eco) tal como lo "guardó".
    // (Cuando exista la capa MAVLink, será ella quien llame a ecoRecibido con lo que conteste el vehículo.)
    connect(checklist, &ChecklistMision::envioSolicitado, this,
            [this](int envio, const QVector<ChecklistMision::Elemento> &elementos) {
        if (!m_chkSimular->isChecked() || m_chkCortarEnlace->isChecked())
            return;   // nadie contesta
        const int medio = elementos.size() / 2;
        for (int i = 0; i < elementos.size(); ++i) {
            if (m_chkPerderEco->isChecked() && i == elementos.size() - 1)
                continue;   // el último eco se pierde en el aire
            ChecklistMision::Elemento eco = elementos[i];
            if (m_chkEcoCorrupto->isChecked() && i == medio && !eco.valores.isEmpty())
                eco.valores[0] += 37;   // un bit cambiado en el camino: ≈ 4 m en latitud, o un parámetro distinto
            // Los ecos llegan uno tras otro, como por el XBee (≈ 15 ms cada uno)
            QTimer::singleShot(200 + 15 * i + 60 * envio, m_checklist,
                               [c = m_checklist, envio, eco] { c->ecoRecibido(envio, eco); });
        }
    });

    connect(m_cmbVehiculo, &QComboBox::currentIndexChanged, salud, &SaludSistema::setVehiculo);
    connect(salud, &SaludSistema::sensoresCambiados, this, [this] {
        m_cmbVehiculo->setCurrentIndex(m_salud->vehiculo());
        construirSensores();
        registrar("Vehículo: " + SaludSistema::nombreVehiculo(m_salud->vehiculo())
                  + " · " + QString::number(m_salud->numSensores()) + " sensores");
    });
    connect(salud, &SaludSistema::actualizado, this, &SaludSistemaWidget::refrescar);
    connect(salud, &SaludSistema::estadoCambiado, this, [this](int s, bool sano) {
        registrar(QString("%1  %2 → %3").arg(sano ? "[VERDE]" : "[ROJO] ", m_salud->info(s).nombre, m_salud->textoEstado(s)));
    });
    connect(salud, &SaludSistema::sistemaCambiado, this, [this](bool sano) {
        registrar(sano ? "SISTEMA OK" : "SISTEMA CON FALLAS");
    });

    setBaseRtkHabilitada(QSettings().value("rtk/habilitado", false).toBool());
    construirSensores();
    registrar("Esperando datos del vehículo (todo en rojo hasta que lleguen)");
    refrescar();
}

void SaludSistemaWidget::construirSensores()
{
    // Sensores en DOS columnas, agrupados por función (cada vehículo tiene su lista: se rehace)
    delete m_tablaSensores;
    m_filas = QVector<Fila>(m_salud->numSensores());
    m_tablaSensores = new QWidget(m_grupoSensores);
    m_grupoSensores->layout()->addWidget(m_tablaSensores);
    auto *columnas = new QHBoxLayout(m_tablaSensores);
    columnas->setContentsMargins(0, 0, 0, 0);
    columnas->setSpacing(24);

    auto crearColumna = [&](const QString &titulo) {
        auto *rejilla = new QGridLayout;
        rejilla->setVerticalSpacing(2);
        rejilla->addWidget(new QLabel("<b>" + titulo + "</b>", m_tablaSensores), 0, 0, 1, 2);
        const QStringList cabeceras = {"Último", "Hz", "Timeout", "Estado"};
        for (int c = 0; c < cabeceras.size(); ++c) {
            auto *cab = new QLabel(cabeceras[c], m_tablaSensores);
            cab->setStyleSheet("color: " + Tema::hex(Tema::TextoSec));
            rejilla->addWidget(cab, 0, 2 + c);
        }
        rejilla->setColumnStretch(1, 1);
        columnas->addLayout(rejilla, 1);
        return rejilla;
    };
    QGridLayout *navegacion = crearColumna("Navegación");
    QGridLayout *resto = crearColumna("Enlace, radio, cómputo y energía");
    int filaNav = 1, filaResto = 1;

    for (int s = 0; s < m_salud->numSensores(); ++s) {
        const auto &info = m_salud->info(s);
        const bool esNavegacion = info.clave == "gps" || info.clave == "gps2" || info.clave == "imu" || info.clave == "baro"
                                  || info.clave == "encr" || info.clave == "encl";
        QGridLayout *rejilla = esNavegacion ? navegacion : resto;
        const int fila = esNavegacion ? filaNav++ : filaResto++;

        Fila &f = m_filas[s];
        f.led = new SemaforoWidget(16, m_tablaSensores);
        f.ultimo = new QLabel("—", m_tablaSensores);
        f.frecuencia = new QLabel("—", m_tablaSensores);
        f.estado = new QLabel(m_tablaSensores);
        auto *timeout = new QDoubleSpinBox(m_tablaSensores);
        timeout->setRange(0.5, 30.0);
        timeout->setSingleStep(0.5);
        timeout->setDecimals(1);
        timeout->setSuffix(" s");
        timeout->setValue(info.timeoutMs / 1000.0);
        connect(timeout, &QDoubleSpinBox::valueChanged, this, [this, s](double seg) {
            m_salud->setTimeoutMs(s, qRound(seg * 1000));
        });
        // Nombre y, debajo, el bus en gris pequeño; el número de bit queda en la ayuda emergente
        auto *nombre = new QLabel(QString("%1<br><span style='color:" + Tema::hex(Tema::TextoSec) + "; font-size:small'>%2</span>")
                                      .arg(info.nombre.toHtmlEscaped(), info.bus.toHtmlEscaped()), m_tablaSensores);
        nombre->setToolTip(QString("Bit %1 de systemHealth · %2").arg(s).arg(info.bus));

        rejilla->addWidget(f.led, fila, 0, Qt::AlignTop);
        rejilla->addWidget(nombre, fila, 1);
        rejilla->addWidget(f.ultimo, fila, 2);
        rejilla->addWidget(f.frecuencia, fila, 3);
        rejilla->addWidget(timeout, fila, 4);
        rejilla->addWidget(f.estado, fila, 5);
    }
    // Las dos columnas alineadas arriba aunque tengan distinto número de filas
    navegacion->setRowStretch(filaNav, 1);
    resto->setRowStretch(filaResto, 1);

    // Casillas "Fallar" del simulador: una por sensor (menos el enlace, que tiene la suya)
    qDeleteAll(m_cajaFallas->findChildren<QCheckBox *>(Qt::FindDirectChildrenOnly));
    m_chkFalla = QVector<QCheckBox *>(m_salud->numSensores(), nullptr);
    m_simContador = QVector<double>(m_salud->numSensores(), 0.0);
    for (int s = 1; s < m_salud->numSensores(); ++s) {
        m_chkFalla[s] = new QCheckBox(m_salud->info(s).clave.toUpper(), m_cajaFallas);
        m_cajaFallas->layout()->addWidget(m_chkFalla[s]);
    }
    refrescar();
}

double SaludSistemaWidget::velocidadSimulada() const
{
    return m_spnVelSim->value();
}

bool SaludSistemaWidget::arranqueAutomatico() const
{
    return m_chkArranqueSim->isChecked();
}

void SaludSistemaWidget::setBaseRtkHabilitada(bool baseUsada)
{
    // Texto fijo: se escribe solo cuando cambia la opción (no 5 veces por segundo)
    const QString estado = baseUsada ? "habilitada, pendiente de conectar" : "sin usar";
    m_lblBaseRtk->setText(QString("<b>Base RTK:</b> %1 &nbsp;ⓘ<br>"
                                  "M9N (GPS1): metros · respaldo<br>"
                                  "F9P (GPS2) con la base: float ≈ dm · fixed ≈ 1–2 cm").arg(estado));
    m_lblBaseRtk->setToolTip(QString("Base RTK (ZED-F9P junto a GRIFO): %1 (uso futuro).\n"
                                     "El M9N (GPS1) da precisión de metros y es el respaldo.\n"
                                     "El ZED-F9P del vehículo (GPS2) usa las correcciones de la base:\n"
                                     "RTK float ≈ decímetros · RTK fixed ≈ 1–2 cm.").arg(estado));
}

// Cambia el estilo solo si es distinto: setStyleSheet recalcula fuentes y colores del widget
static void ponerEstilo(QWidget *w, const QString &estilo)
{
    if (w->styleSheet() != estilo)
        w->setStyleSheet(estilo);
}

void SaludSistemaWidget::refrescar()
{
    const int n = m_salud->numSensores();
    const bool ok = m_salud->sistemaSano();
    m_ledGeneral->setVerde(ok);
    m_lblGeneral->setText(QString("<span style='font-size:18px; font-weight:bold; color:%1'>SISTEMA %2</span>")
                              .arg(ok ? Tema::hex(Tema::Ok) : Tema::hex(Tema::Error), ok ? "OK" : "CON FALLAS"));
    const quint32 v = m_salud->variable();
    m_lblVariable->setText(QString("systemHealth = 0b%1 (0x%2)   ·   bit n = 1 → sensor n OK")
                               .arg(textoBits(v, n))
                               .arg(QString("%1").arg(v, n > 8 ? 4 : 2, 16, QChar('0')).toUpper()));

    // Posicionamiento GNSS
    m_lblModoGnss->setText(m_checklist->resumenGnssCompletoHtml());

    for (int s = 0; s < m_filas.size() && s < n; ++s) {
        Fila &f = m_filas[s];
        const bool sano = m_salud->sano(s);
        f.led->setVerde(sano);
        f.led->setApagado(!m_salud->presente(s));
        const double edad = m_salud->edadSegundos(s);
        f.ultimo->setText(edad < 0 ? "nunca" : QString("%1 s").arg(edad, 0, 'f', 1));
        f.frecuencia->setText(QString::number(m_salud->frecuenciaHz(s), 'f', 1));
        f.estado->setText(m_salud->textoEstado(s));
        ponerEstilo(f.estado, !m_salud->presente(s) ? "color:" + Tema::hex(Tema::TextoSec) : sano ? estiloVerde() : estiloRojo());
    }
}

void SaludSistemaWidget::registrar(const QString &texto)
{
    m_registro->appendPlainText(QDateTime::currentDateTime().toString("HH:mm:ss  ") + texto);
}

void SaludSistemaWidget::pasoSimulador()
{
    if (m_chkCortarEnlace->isChecked())
        return;   // con el enlace cortado no llega nada a la GCS

    // ¿Qué sensores "tiene" el vehículo simulado? (campo present: bit n = sensor n; el 0 es el XBee)
    int indiceGps1 = -1, indiceGps2 = -1;
    int presentes = 1;
    const bool f9pInstalado = m_cmbFix2Sim->currentIndex() > 0;
    for (int s = 1; s < m_salud->numSensores(); ++s) {
        const QString clave = m_salud->info(s).clave;
        if (clave == "gps") indiceGps1 = s;
        if (clave == "gps2") indiceGps2 = s;
        if (clave != "gps2" || f9pInstalado)
            presentes |= 1 << s;
    }

    // Cada 0,5 s: los sensores instalados que no fallan suben su contador según su frecuencia
    QVector<quint16> contadores{0};   // [0] = XBee: la subida, que GRIFO no simula
    for (int s = 1; s < m_salud->numSensores(); ++s) {
        const bool instalado = (presentes >> s) & 1;
        if (instalado && !m_chkFalla[s]->isChecked())
            m_simContador[s] += m_salud->info(s).hzEsperados * kPeriodoSaludMs / 1000.0;
        contadores.append(quint16(qint64(m_simContador[s]) & 0xFFFF));
    }
    m_salud->contadoresRecibidos(contadores, presentes);

    // Posición "verdadera" del vehículo (Madrid, Cundinamarca) + error típico de cada receptor
    // Si el UGV simulado se está moviendo, los GNSS dan posiciones alrededor de él
    double lat0 = 4.7305556, lon0 = -74.2638889;
    if (m_telemetria && m_telemetria->hayDatos() && !m_telemetria->viejo()) {
        lat0 = m_telemetria->estado().lat;
        lon0 = m_telemetria->estado().lon;
    }
    auto ruido = [](double sigmaM) {   // aproximación de una gaussiana: suma de 4 uniformes
        double u = 0;
        for (int i = 0; i < 4; ++i) u += QRandomGenerator::global()->generateDouble() - 0.5;
        return u * sigmaM * 1.73;
    };
    auto mover = [&](double sigmaM, double &lat, double &lon) {
        lat = lat0 + ruido(sigmaM) / 111320.0;
        lon = lon0 + ruido(sigmaM) / (111320.0 * std::cos(lat0 * M_PI / 180));
    };

    // GPS1 = M9N → GPS_RAW_INT. Si su sensor "falla", no llega nada de él.
    static const int kFix1[] = {1, 3, 4};
    static const double kSigma1[] = {0, 1.5, 0.8};
    double lat1 = qQNaN(), lon1 = qQNaN();
    const int fix1 = kFix1[m_cmbFixSim->currentIndex()];
    if (indiceGps1 > 0 && !m_chkFalla[indiceGps1]->isChecked()) {
        if (fix1 >= 3) mover(kSigma1[m_cmbFixSim->currentIndex()], lat1, lon1);
        m_checklist->gpsRecibido(ChecklistMision::Gps1, fix1, fix1 >= 3 ? 14 : 3, lat1, lon1,
                                 fix1 >= 3 ? kSigma1[m_cmbFixSim->currentIndex()] * 1.3 : qQNaN());
    }

    // Origen WP0 (ICD 4.2b): media de 10 épocas seguidas con fix 3D (2 s a 5 Hz); luego
    // GPS_GLOBAL_ORIGIN cada 5 s. No cambia hasta que el vehículo se reinicia.
    SimOrigen &o = m_simOrigen;
    if (!o.fijado) {
        if (fix1 >= 3 && !qIsNaN(lat1)) {
            o.sumaLat += lat1;
            o.sumaLon += lon1;
            if (++o.n >= 10) {
                o.fijado = true;
                o.lat = o.sumaLat / o.n;
                o.lon = o.sumaLon / o.n;
                o.ticksDesdeEnvio = 0;
                m_checklist->origenRecibido(o.lat, o.lon, 2600.0);
                registrar(QString("E21 Origen WP0 %1 %2").arg(o.lat, 0, 'f', 7).arg(o.lon, 0, 'f', 7));
            }
        } else {
            o = SimOrigen();   // una época mala reinicia la cuenta
        }
    } else if (++o.ticksDesdeEnvio >= 5000 / kPeriodoSaludMs) {
        o.ticksDesdeEnvio = 0;
        m_checklist->origenRecibido(o.lat, o.lon, 2600.0);
    }

    // GPS2 = ZED-F9P → GPS2_RAW (con la edad de la corrección RTK)
    static const int kFix2[] = {0, 1, 3, 5, 6};
    static const double kSigma2[] = {0, 0, 1.5, 0.3, 0.012};
    double lat2 = qQNaN(), lon2 = qQNaN();
    const int i2 = m_cmbFix2Sim->currentIndex();
    const int fix2 = kFix2[i2];
    const bool gps2Vivo = f9pInstalado && indiceGps2 > 0 && !m_chkFalla[indiceGps2]->isChecked();
    if (gps2Vivo) {
        if (fix2 >= 3) mover(kSigma2[i2], lat2, lon2);
        m_checklist->gpsRecibido(ChecklistMision::Gps2, fix2, fix2 >= 3 ? 22 : 4, lat2, lon2,
                                 fix2 >= 3 ? kSigma2[i2] * 1.2 : qQNaN(),
                                 fix2 >= 5 ? 0.4 + QRandomGenerator::global()->generateDouble() * 0.6 : qQNaN());
    }

    // GRIFO_GNSS_SELECT: lo que decidiría la Zynq. Prefiere el F9P si tiene RTK; si no, el M9N.
    const bool ok1 = !qIsNaN(lat1), ok2 = gps2Vivo && !qIsNaN(lat2);
    const int fuente = (ok2 && fix2 >= 5) ? 2 : ok1 ? 1 : ok2 ? 2 : 0;
    double diferencia = qQNaN();
    if (ok1 && ok2) {
        const double dn = (lat1 - lat2) * 111320.0;
        const double de = (lon1 - lon2) * 111320.0 * std::cos(lat0 * M_PI / 180);
        diferencia = std::hypot(dn, de);
    }
    m_checklist->gnssSelectRecibido(fuente, diferencia);

    // SYS_STATUS: batería
    m_checklist->bateriaRecibida(m_chkBateriaBaja->isChecked() ? 10.4 : 12.5);
}

// ===================================================================================

BarraSaludWidget::BarraSaludWidget(SaludSistema *salud, QWidget *parent)
    : QWidget(parent), m_salud(salud)
{
    auto *capa = new QHBoxLayout(this);
    capa->setContentsMargins(0, 0, 0, 0);
    setCursor(Qt::PointingHandCursor);
    setToolTip("Estado del sistema · clic para ver el detalle y la lista de comprobación");

    connect(salud, &SaludSistema::sensoresCambiados, this, &BarraSaludWidget::construir);
    connect(salud, &SaludSistema::actualizado, this, [this] {
        for (int s = 0; s < m_leds.size() && s < m_salud->numSensores(); ++s) {
            m_leds[s]->setVerde(m_salud->sano(s));
            m_leds[s]->setApagado(!m_salud->presente(s));
        }
    });
    connect(salud, &SaludSistema::sistemaCambiado, this, [this](bool sano) {
        if (m_ledGeneral) m_ledGeneral->setVerde(sano);
    });
    construir();
}

void BarraSaludWidget::construir()
{
    delete m_contenido;
    m_leds.clear();
    m_contenido = new QWidget(this);
    layout()->addWidget(m_contenido);

    auto *capa = new QHBoxLayout(m_contenido);
    capa->setContentsMargins(4, 0, 4, 0);
    capa->setSpacing(4);
    capa->addWidget(new QLabel("<b>Salud</b>", m_contenido));
    m_ledGeneral = new SemaforoWidget(14, m_contenido);
    m_ledGeneral->setVerde(m_salud->sistemaSano());
    capa->addWidget(m_ledGeneral);
    capa->addSpacing(8);
    for (int s = 0; s < m_salud->numSensores(); ++s) {
        capa->addWidget(new QLabel(m_salud->info(s).clave.toUpper(), m_contenido));
        auto *led = new SemaforoWidget(12, m_contenido);
        led->setVerde(m_salud->sano(s));
        led->setApagado(!m_salud->presente(s));
        capa->addWidget(led);
        m_leds.append(led);
    }
}

void BarraSaludWidget::mousePressEvent(QMouseEvent *)
{
    emit pulsada();
}

// ===================================================================================

MiniSaludWidget::MiniSaludWidget(SaludSistema *salud, ChecklistMision *checklist, QWidget *parent)
    : QWidget(parent), m_salud(salud), m_checklist(checklist)
{
    auto *capa = new QVBoxLayout(this);
    capa->setContentsMargins(0, 0, 0, 0);
    auto *grupo = new QGroupBox("Estado del sistema", this);
    capa->addWidget(grupo);
    auto *interior = new QVBoxLayout(grupo);

    auto *cabecera = new QHBoxLayout;
    m_ledGeneral = new SemaforoWidget(26, grupo);
    m_lblGeneral = new QLabel(grupo);
    cabecera->addWidget(m_ledGeneral);
    cabecera->addWidget(m_lblGeneral, 1);
    interior->addLayout(cabecera);

    m_cajaSensores = new QWidget(grupo);
    new QGridLayout(m_cajaSensores);
    m_cajaSensores->layout()->setContentsMargins(0, 0, 0, 0);
    interior->addWidget(m_cajaSensores);

    m_lblGps = new QLabel(grupo);
    m_lblBateria = new QLabel(grupo);
    m_lblEnlace = new QLabel(grupo);
    for (QLabel *l : {m_lblGps, m_lblBateria, m_lblEnlace}) {
        l->setWordWrap(true);
        interior->addWidget(l);
    }

    setCursor(Qt::PointingHandCursor);
    setToolTip("Clic para abrir Estado del sistema · Lista de comprobación");

    connect(salud, &SaludSistema::sensoresCambiados, this, &MiniSaludWidget::construir);
    connect(salud, &SaludSistema::actualizado, this, &MiniSaludWidget::refrescar);
    construir();
}

void MiniSaludWidget::construir()
{
    // Una rejilla de 2 columnas: [LED] GPS   [LED] IMU ...
    qDeleteAll(m_cajaSensores->findChildren<QWidget *>(Qt::FindDirectChildrenOnly));
    m_leds.clear();
    auto *rejilla = static_cast<QGridLayout *>(m_cajaSensores->layout());
    for (int s = 0; s < m_salud->numSensores(); ++s) {
        auto *led = new SemaforoWidget(14, m_cajaSensores);
        auto *nombre = new QLabel(m_salud->info(s).clave.toUpper(), m_cajaSensores);
        rejilla->addWidget(led, s / 2, (s % 2) * 2);
        rejilla->addWidget(nombre, s / 2, (s % 2) * 2 + 1);
        m_leds.append(led);
    }
    refrescar();
}

void MiniSaludWidget::refrescar()
{
    const bool ok = m_salud->sistemaSano();
    m_ledGeneral->setVerde(ok);
    m_lblGeneral->setText(ok ? "<b style='color:" + Tema::hex(Tema::Ok) + "'>SISTEMA OK</b>"
                             : "<b style='color:" + Tema::hex(Tema::Error) + "'>FALLA: " + m_salud->sensoresEnFalla().join(", ") + "</b>");
    for (int s = 0; s < m_leds.size() && s < m_salud->numSensores(); ++s) {
        m_leds[s]->setVerde(m_salud->sano(s));
        m_leds[s]->setApagado(!m_salud->presente(s));   // gris = no instalado
    }

    // Los tres datos que más importan en vuelo (vienen del checklist, que ya los recibe)
    auto linea = [](const QString &nombre, const ChecklistMision::Estado &e) {
        return QString("<span style='color:%1'><b>%2:</b> %3</span>").arg(e.ok ? Tema::hex(Tema::Ok) : Tema::hex(Tema::Error), nombre, e.detalle);
    };
    m_lblGps->setText(m_checklist->resumenGnssCompletoHtml());
    m_lblBateria->setText(linea("Batería", m_checklist->estado(ChecklistMision::Bateria)));
    const double edad = m_salud->edadSegundos(SaludSistema::Enlace);
    const bool enlaceOk = m_salud->sano(SaludSistema::Enlace);
    m_lblEnlace->setText(QString("<span style='color:%1'><b>Enlace:</b> %2</span>")
                             .arg(enlaceOk ? Tema::hex(Tema::Ok) : Tema::hex(Tema::Error),
                                  edad < 0 ? "sin datos" : QString("último dato hace %1 s").arg(edad, 0, 'f', 1)));
}

void MiniSaludWidget::mousePressEvent(QMouseEvent *)
{
    emit pulsada();
}

// ===================================================================================

AlarmaSaludWidget::AlarmaSaludWidget(SaludSistema *salud, QWidget *parent)
    : QWidget(parent), m_salud(salud)
{
    setAttribute(Qt::WA_StyledBackground);   // para que el fondo de la hoja de estilo se pinte
    setStyleSheet("AlarmaSaludWidget { background:" + Tema::hex(Tema::Error) + "; border-radius:4px; }"
                  "QLabel { color:white; font-size:16px; font-weight:bold; }");
    auto *capa = new QHBoxLayout(this);
    m_texto = new QLabel(this);
    auto *btn = new QPushButton("Entendido", this);
    capa->addWidget(m_texto, 1);
    capa->addWidget(btn);
    hide();

    connect(btn, &QPushButton::clicked, this, &QWidget::hide);
    // Solo las CAÍDAS (verde → rojo) disparan la alarma
    connect(salud, &SaludSistema::estadoCambiado, this, [this](int, bool sano) {
        if (!sano)
            mostrar();
    });
    connect(salud, &SaludSistema::actualizado, this, [this] {
        if (!isVisible())
            return;
        if (m_salud->sistemaSano())
            hide();                 // todo volvió a verde
        else
            mostrar();              // actualiza la lista de sensores en falla
    });
    connect(salud, &SaludSistema::sensoresCambiados, this, &QWidget::hide);   // otro vehículo: empezar de cero
}

void AlarmaSaludWidget::mostrar()
{
    QStringList nombres;
    for (int s = 0; s < m_salud->numSensores(); ++s)
        if (m_salud->presente(s) && !m_salud->sano(s))
            nombres << m_salud->info(s).nombre + " (" + m_salud->textoEstado(s) + ")";
    m_texto->setText("⚠  " + nombres.join("  ·  "));
    show();
}
