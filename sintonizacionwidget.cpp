#include "sintonizacionwidget.h"
#include "tema.h"

#include "graficarespuesta.h"
#include "semaforowidget.h"

#include <QAbstractSpinBox>
#include <QBoxLayout>
#include <QCheckBox>
#include <QComboBox>
#include <QDateTime>
#include <QDoubleSpinBox>
#include <QFileDialog>
#include <QFormLayout>
#include <QGridLayout>
#include <QLabel>
#include <QMessageBox>
#include <QPushButton>
#include <QSaveFile>
#include <QSettings>
#include <QShortcut>
#include <QSlider>
#include <QStackedWidget>
#include <QTextStream>
#include <QTimer>
#include <algorithm>
#include <cmath>

namespace {
constexpr double kLatenciaEnlace = 0.04;   // s: lo que tarda una consigna en llegar por el XBee

QDoubleSpinBox *casilla(double min, double max, double valor, int decimales, QWidget *padre)
{
    auto *c = new QDoubleSpinBox(padre);
    c->setRange(min, max);
    c->setDecimals(decimales);
    c->setValue(valor);
    c->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
    c->setMinimumWidth(72);
    return c;
}

double valorDe(const QGroupBox *g, const QString &nombre, double defecto = 0.0)
{
    if (!g)
        return defecto;
    const auto *c = g->findChild<QDoubleSpinBox *>(nombre);
    return c ? c->value() : defecto;
}

bool esLazoUav(LazoSintonia l) { return int(l) >= int(LazoSintonia::UavRateRoll); }
bool esAnguloUav(LazoSintonia l)
{
    return l == LazoSintonia::UavAnguloRoll || l == LazoSintonia::UavAnguloPitch || l == LazoSintonia::UavAnguloYaw;
}
}

// =============================================================================================
//  BloquePrueba
// =============================================================================================

BloquePrueba::BloquePrueba(const QString &titulo, QGroupBox *grupoGanancias, const QList<LazoPrueba> &lazos,
                           const ContextoPrueba &ctx, bool conVelocidadAvance, QWidget *parent)
    : QGroupBox(titulo, parent), m_lazos(lazos), m_ctx(ctx)
{
    setObjectName("bloque_" + titulo.section(' ', 0, 2).simplified().replace(' ', '_'));
    auto *capa = new QVBoxLayout(this);
    auto *normal = new QWidget(this);
    auto *capaNormal = new QVBoxLayout(normal);
    capaNormal->setContentsMargins(0, 0, 0, 0);
    capa->addWidget(normal);

    // 1) Las ganancias (el grupo de la pestaña de plataforma, mostrado aquí)
    if (grupoGanancias) {
        grupoGanancias->setParent(normal);
        capaNormal->addWidget(grupoGanancias);
        // En la pestaña de plataforma las casillas eran anchas (120 px); aquí hay dos bloques lado a lado
        for (QAbstractSpinBox *c : grupoGanancias->findChildren<QAbstractSpinBox *>())
            c->setMinimumWidth(70);
        for (QComboBox *c : grupoGanancias->findChildren<QComboBox *>()) {
            c->setSizeAdjustPolicy(QComboBox::AdjustToMinimumContentsLengthWithIcon);
            c->setMinimumContentsLength(16);
        }
        // El título del bloque ya dice qué controlador es: el recuadro de ganancias va sin título
        grupoGanancias->setToolTip(grupoGanancias->title());
        grupoGanancias->setTitle(QString());
        // "Usar los mismos valores…" pasa a la esquina vacía de la rejilla (ahorra una fila)
        auto *rejillaPid = qobject_cast<QGridLayout *>(grupoGanancias->layout());
        for (QCheckBox *chk : grupoGanancias->findChildren<QCheckBox *>()) {
            const QString corto = chk->objectName() == "chkPidIguales"       ? QStringLiteral("Ambos iguales")
                                  : chk->objectName() == "chkPitchIgualRoll" ? QStringLiteral("Pitch = Roll")
                                                                             : QString();
            QLayoutItem *esquina = rejillaPid ? rejillaPid->itemAtPosition(0, 0) : nullptr;
            if (corto.isEmpty() || !esquina || !qobject_cast<QLabel *>(esquina->widget()))
                continue;
            esquina->widget()->hide();
            rejillaPid->removeWidget(chk);
            chk->setToolTip(chk->text());
            chk->setText(corto);
            rejillaPid->addWidget(chk, 0, 0);
        }
    }

    // 2) Consigna de prueba
    auto *grpConsigna = new QGroupBox("Consigna de prueba (bypass del guiado)", normal);
    auto *rejilla = new QGridLayout(grpConsigna);
    m_cmbLazo = new QComboBox(grpConsigna);
    m_cmbLazo->setObjectName("cmbLazo");
    for (const LazoPrueba &l : m_lazos)
        m_cmbLazo->addItem(l.nombre, int(l.lazo));
    m_cmbSenal = new QComboBox(grpConsigna);
    m_cmbSenal->setObjectName("cmbSenal");
    m_cmbSenal->addItem("Escalón", int(TipoSenal::Escalon));
    m_cmbSenal->addItem("Rampa", int(TipoSenal::Rampa));
    m_cmbSenal->addItem("Seno", int(TipoSenal::Seno));
    m_cmbSenal->addItem("Cuadrada", int(TipoSenal::Cuadrada));
    m_cmbSenal->addItem("Manual (deslizador)", int(TipoSenal::Manual));
    m_spnOffset = casilla(-1000, 1000, 0.0, 2, grpConsigna);
    m_spnOffset->setObjectName("spnOffset");
    m_spnOffset->setToolTip("Valor de la consigna al empezar (y centro del seno / la cuadrada)");
    m_spnAmplitud = casilla(-1000, 1000, 1.0, 2, grpConsigna);
    m_spnAmplitud->setObjectName("spnAmplitud");
    m_spnPeriodo = casilla(0.2, 60, 2.0, 1, grpConsigna);
    m_spnPeriodo->setSuffix(" s");
    m_spnDuracion = casilla(1, 120, 5.0, 1, grpConsigna);
    m_spnDuracion->setSuffix(" s");
    m_spnDuracion->setObjectName("spnDuracion");
    m_lblPeriodo = new QLabel("Periodo", grpConsigna);
    for (QComboBox *c : {m_cmbLazo, m_cmbSenal}) {   // compactos: el texto completo, si hay sitio
        c->setSizeAdjustPolicy(QComboBox::AdjustToMinimumContentsLengthWithIcon);
        c->setMinimumContentsLength(12);
    }

    // Dos filas: qué se prueba (lazo, señal) y cómo es la señal (inicial, amplitud, periodo, duración)
    rejilla->addWidget(new QLabel("Lazo", grpConsigna), 0, 0);
    rejilla->addWidget(m_cmbLazo, 0, 1, 1, 3);
    rejilla->addWidget(new QLabel("Señal", grpConsigna), 0, 4);
    rejilla->addWidget(m_cmbSenal, 0, 5, 1, 3);
    rejilla->addWidget(new QLabel("Inicial", grpConsigna), 1, 0);
    rejilla->addWidget(m_spnOffset, 1, 1);
    rejilla->addWidget(new QLabel("Amplitud", grpConsigna), 1, 2);
    rejilla->addWidget(m_spnAmplitud, 1, 3);
    rejilla->addWidget(m_lblPeriodo, 1, 4);
    rejilla->addWidget(m_spnPeriodo, 1, 5);
    rejilla->addWidget(new QLabel("Duración", grpConsigna), 1, 6);
    rejilla->addWidget(m_spnDuracion, 1, 7);
    for (int col : {1, 3, 5, 7})
        rejilla->setColumnStretch(col, 1);
    int fila = 2;
    if (conVelocidadAvance) {
        m_spnVelAvance = casilla(0.1, 5.0, 1.0, 2, grpConsigna);
        m_spnVelAvance->setSuffix(" m/s");
        m_spnVelAvance->setObjectName("spnVelAvance");
        m_spnVelAvance->setToolTip("Las pruebas de rumbo y de guiñada necesitan que el UGV avance: durante la prueba\n"
                                   "también se hace bypass de la consigna de velocidad (los PID de los motores la mantienen)");
        // En la fila de "Lazo": el lazo de dirección tiene una sola opción, así que el combo se acorta
        rejilla->removeWidget(m_cmbLazo);
        rejilla->addWidget(m_cmbLazo, 0, 1);
        rejilla->addWidget(new QLabel("Avance", grpConsigna), 0, 2);
        rejilla->addWidget(m_spnVelAvance, 0, 3);
    }
    m_filaManual = new QWidget(grpConsigna);
    auto *capaManual = new QHBoxLayout(m_filaManual);
    capaManual->setContentsMargins(0, 0, 0, 0);
    m_sldManual = new QSlider(Qt::Horizontal, m_filaManual);
    m_sldManual->setObjectName("sldManual");
    m_sldManual->setRange(-100, 100);
    m_sldManual->setToolTip("Consigna manual. Al soltar, vuelve a 0 (hombre muerto)");
    m_lblManual = new QLabel(m_filaManual);
    m_lblManual->setMinimumWidth(110);
    capaManual->addWidget(new QLabel("Manual", m_filaManual));
    capaManual->addWidget(m_sldManual, 1);
    capaManual->addWidget(m_lblManual);
    rejilla->addWidget(m_filaManual, fila, 0, 1, 8);
    capaNormal->addWidget(grpConsigna);
    // Hombre muerto: al soltar el deslizador la consigna vuelve a cero
    connect(m_sldManual, &QSlider::sliderReleased, m_sldManual, [this] { m_sldManual->setValue(0); });
    connect(m_sldManual, &QSlider::valueChanged, this, [this] { actualizarUnidades(); });

    // 3) Botones
    auto *botones = new QHBoxLayout;
    m_btnEnviar = new QPushButton("Enviar ganancias", normal);
    m_btnEnviar->setToolTip("PARAM_SET de las ganancias con eco (lo mismo que la Lista de comprobación)");
    m_btnIniciar = new QPushButton("▶ Iniciar prueba", normal);
    m_btnIniciar->setObjectName("btnIniciar");
    m_btnDetener = new QPushButton("■ Detener", normal);
    m_btnDetener->setEnabled(false);
    m_btnCsv = new QPushButton("Exportar CSV…", normal);
    m_btnCsv->setEnabled(false);
    m_lblEstado = new QLabel(normal);
    m_lblEstado->setStyleSheet("color: " + Tema::hex(Tema::TextoSec));
    botones->addWidget(m_btnEnviar);
    botones->addWidget(m_btnIniciar);
    botones->addWidget(m_btnDetener);
    botones->addWidget(m_btnCsv);
    botones->addStretch(1);
    botones->addWidget(m_lblEstado);
    capaNormal->addLayout(botones);

    // 4) Gráficas: consigna y medida arriba, salida del controlador abajo
    m_grafica = new GraficaRespuesta(normal);
    m_grafica->setMinimumHeight(110);
    m_sRef = m_grafica->agregarSerie("consigna en la Zynq", QColor(255, 200, 0), GraficaRespuesta::Discontinua);
    m_sMedida = m_grafica->agregarSerie("medida (log SD, 100 Hz)", QColor(88, 166, 255));
    m_sMedida2 = m_grafica->agregarSerie("rueda derecha", QColor(63, 185, 80));
    m_sAnterior = m_grafica->agregarSerie("prueba anterior", QColor(139, 148, 158), GraficaRespuesta::Discontinua);
    m_sTelemetria = m_grafica->agregarSerie("telemetría (XBee)", QColor(255, 123, 114), GraficaRespuesta::Puntos);
    m_graficaSalida = new GraficaRespuesta(normal);
    m_graficaSalida->setMinimumHeight(75);
    m_sSalida = m_graficaSalida->agregarSerie("salida del PID", QColor(210, 168, 255));
    m_sSalida2 = m_graficaSalida->agregarSerie("PID derecho", QColor(63, 185, 80));
    capaNormal->addWidget(m_grafica, 3);
    capaNormal->addWidget(m_graficaSalida, 2);
    m_lblMetricas = new QLabel("Sin pruebas todavía.", normal);
    m_lblMetricas->setObjectName("lblMetricas");
    m_lblMetricas->setTextFormat(Qt::RichText);
    // Una sola línea, sin ajuste de texto: si no cabe se recorta y el texto completo queda en la ayuda.
    // (Un texto con ajuste obligaría a la pestaña a pedir su alto "preferido" y aparecería el scroll.)
    m_lblMetricas->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Preferred);
    capaNormal->addWidget(m_lblMetricas);

    m_temporizador = new QTimer(this);
    m_temporizador->setInterval(20);
    connect(m_temporizador, &QTimer::timeout, this, &BloquePrueba::avanzar);
    connect(m_btnIniciar, &QPushButton::clicked, this, &BloquePrueba::iniciar);
    connect(m_btnDetener, &QPushButton::clicked, this, [this] { detener("detenida por el operador"); });
    connect(m_btnEnviar, &QPushButton::clicked, this, &BloquePrueba::enviarGananciasSolicitado);
    connect(m_btnCsv, &QPushButton::clicked, this, &BloquePrueba::exportarCsv);
    connect(m_cmbLazo, &QComboBox::currentIndexChanged, this, &BloquePrueba::actualizarUnidades);
    connect(m_cmbSenal, &QComboBox::currentIndexChanged, this, &BloquePrueba::actualizarControles);
    connect(m_spnDuracion, &QDoubleSpinBox::valueChanged, this, [this](double d) {
        if (!enCurso()) {
            m_grafica->setDuracion(d);
            m_graficaSalida->setDuracion(d);
        }
    });
    m_grafica->setDuracion(m_spnDuracion->value());
    m_graficaSalida->setDuracion(m_spnDuracion->value());
    actualizarControles();
    actualizarUnidades();
}

LazoSintonia BloquePrueba::lazoActual() const
{
    return LazoSintonia(m_cmbLazo->currentData().toInt());
}

bool BloquePrueba::enCurso() const
{
    return m_temporizador->isActive();
}

void BloquePrueba::actualizarControles()
{
    const auto tipo = TipoSenal(m_cmbSenal->currentData().toInt());
    const bool manual = tipo == TipoSenal::Manual;
    m_filaManual->setVisible(manual);
    m_spnAmplitud->setEnabled(!manual);
    m_spnOffset->setEnabled(!manual);
    m_spnPeriodo->setEnabled(tipo != TipoSenal::Escalon && !manual);
    m_lblPeriodo->setText(tipo == TipoSenal::Rampa ? "Tiempo de subida" : "Periodo");
}

void BloquePrueba::actualizarUnidades()
{
    const LazoSintonia l = lazoActual();
    const QString u = m_ctx.unidad ? m_ctx.unidad(l) : QString();
    const QString uSal = m_ctx.unidadSalida ? m_ctx.unidadSalida(l) : QString();
    for (QDoubleSpinBox *c : {m_spnOffset, m_spnAmplitud})
        c->setSuffix(" " + u);
    const double lim = m_ctx.limite ? m_ctx.limite(l) : 1.0;
    m_lblManual->setText(QString("%1 %2").arg(lim * m_sldManual->value() / 100.0, 0, 'f', 2).arg(u));
    m_spnOffset->setToolTip(QString("Valor de la consigna al empezar. Límite: ±%1 %2").arg(lim, 0, 'g', 4).arg(u));
    const QString titulo = m_ctx.titulo ? m_ctx.titulo(l) : QString();
    m_grafica->setTitulo(titulo.isEmpty() ? m_cmbLazo->currentText() : titulo, u);
    m_graficaSalida->setTitulo("Salida del controlador", uSal);
    const bool dosRuedas = l == LazoSintonia::UgvVelocidad;
    m_grafica->setSerieVisible(m_sMedida2, dosRuedas);
    m_graficaSalida->setSerieVisible(m_sSalida2, dosRuedas);
    m_grafica->setSerieVisible(m_sTelemetria, m_ctx.simularEnlace ? m_ctx.simularEnlace() : true);
}

void BloquePrueba::setInicioPermitido(bool permitido)
{
    m_inicioPermitido = permitido;
    m_btnIniciar->setEnabled(permitido && !enCurso());
}

GeneradorConsigna BloquePrueba::generador() const
{
    GeneradorConsigna g;
    g.tipo = TipoSenal(m_cmbSenal->currentData().toInt());
    g.offset = m_spnOffset->value();
    g.amplitud = m_spnAmplitud->value();
    g.periodo = m_spnPeriodo->value();
    g.duracion = m_spnDuracion->value();
    g.limite = m_ctx.limite ? m_ctx.limite(lazoActual()) : 1e9;
    g.manual = g.limite * m_sldManual->value() / 100.0;
    return g;
}

void BloquePrueba::iniciar()
{
    if (enCurso() || !m_inicioPermitido)
        return;
    const int modo = m_ctx.modo ? m_ctx.modo() : 0;
    QString motivo;
    if (modo != SintonizacionWidget::Simulacion) {
        // Vehículo real (Banco) o Zynq con planta simulada (HIL): todas las barreras de seguridad
        if (m_ctx.puedeIniciarEnVehiculo && !m_ctx.puedeIniciarEnVehiculo(&motivo)) {
            QMessageBox::warning(this, "No se puede iniciar la prueba", motivo);
            emit evento("Sintonización: prueba no iniciada — " + QString(motivo).replace('\n', ' '));
            return;
        }
    }

    // Consigna fuera de los límites de la plataforma: avisar (la Zynq también la recorta)
    m_gen = generador();
    const double pedido = (std::max)({std::abs(m_gen.offset), std::abs(m_gen.offset + m_gen.amplitud),
                                    std::abs(m_gen.offset - (m_gen.tipo == TipoSenal::Escalon || m_gen.tipo == TipoSenal::Rampa
                                                                 ? 0.0 : m_gen.amplitud))});
    if (m_gen.tipo != TipoSenal::Manual && pedido > m_gen.limite + 1e-9)
        emit evento(QString("Sintonización: la consigna se recorta a ±%1 (límite de la plataforma)").arg(m_gen.limite, 0, 'g', 4));

    const bool mismoLazo = !m_muestras.isEmpty() && m_lazoEnCurso == lazoActual();
    m_idPrueba = m_ctx.nuevoIdPrueba ? m_ctx.nuevoIdPrueba() : 0;
    m_lazoEnCurso = lazoActual();
    GananciasPid g1, g2;
    if (m_ctx.ganancias)
        m_ctx.ganancias(m_lazoEnCurso, g1, g2);
    ParametrosPlanta p = m_ctx.planta ? m_ctx.planta() : ParametrosPlanta();
    if (m_spnVelAvance)
        p.velAvance = m_spnVelAvance->value();
    m_sim.iniciar(m_lazoEnCurso, g1, g2, p);

    // La prueba anterior se conserva para comparar, si era del mismo lazo
    m_anterior = mismoLazo ? m_grafica->datos(m_sMedida) : QVector<QPointF>();
    m_grafica->limpiar();
    m_graficaSalida->limpiar();
    m_grafica->setDatos(m_sAnterior, m_anterior);
    m_grafica->setSerieVisible(m_sAnterior, !m_anterior.isEmpty());
    m_grafica->setDuracion(m_gen.duracion);
    m_graficaSalida->setDuracion(m_gen.duracion);
    m_muestras.clear();
    m_metricas = {};
    m_refAplicada = m_gen.valor(0);
    m_proximoEnvio = 0;
    m_proximaTelemetria = 0;
    actualizarUnidades();

    m_btnIniciar->setEnabled(false);
    m_btnDetener->setEnabled(true);
    m_btnCsv->setEnabled(false);
    for (QWidget *w : {static_cast<QWidget *>(m_cmbLazo), static_cast<QWidget *>(m_cmbSenal)})
        w->setEnabled(false);
    m_lblEstado->setText(QString("Prueba #%1 en curso…").arg(m_idPrueba));
    m_lblMetricas->setText("Prueba en curso…");
    emit evento(QString("Sintonización: prueba #%1 — %2, %3 (simulación)").arg(m_idPrueba)
                    .arg(m_cmbLazo->currentText(), m_cmbSenal->currentText()));
    emit pruebaIniciada();
    m_reloj.start();
    m_temporizador->start();
}

void BloquePrueba::pasoSimulacion()
{
    const double t = m_sim.tiempo();
    const double periodo = m_ctx.periodoEnlace ? m_ctx.periodoEnlace() : 0.2;
    const bool enlace = m_ctx.simularEnlace ? m_ctx.simularEnlace() : true;
    if (enlace) {
        // GRIFO calcula la consigna al enviarla; la Zynq la aplica al llegar y la retiene
        if (t + 1e-9 >= m_proximoEnvio + kLatenciaEnlace) {
            m_refAplicada = m_gen.valor(m_proximoEnvio);
            m_proximoEnvio += periodo;
        }
    } else {
        m_refAplicada = m_gen.valor(t);
    }
    const MuestraSintonia s = m_sim.paso(m_refAplicada);
    m_muestras.append(s);
    m_grafica->agregarMuestra(m_sRef, s.t, s.referencia);
    m_grafica->agregarMuestra(m_sMedida, s.t, s.medida);
    if (m_lazoEnCurso == LazoSintonia::UgvVelocidad)
        m_grafica->agregarMuestra(m_sMedida2, s.t, s.medida2);
    m_graficaSalida->agregarMuestra(m_sSalida, s.t, s.salida);
    if (t + 1e-9 >= m_proximaTelemetria) {   // lo que llegaría a GRIFO por el XBee
        m_grafica->agregarMuestra(m_sTelemetria, s.t, s.medida);
        m_proximaTelemetria += periodo;
    }
}

void BloquePrueba::avanzar()
{
    // Modo manual: la consigna es la posición actual del deslizador
    m_gen.manual = m_gen.limite * m_sldManual->value() / 100.0;
    const double objetivo = (std::min)(m_reloj.elapsed() / 1000.0, m_gen.duracion);
    while (m_sim.tiempo() + SimuladorSintonizacion::kDt / 2 < objetivo)
        pasoSimulacion();
    if (m_sim.tiempo() + SimuladorSintonizacion::kDt / 2 >= m_gen.duracion)
        terminar();
}

void BloquePrueba::ejecutarSimulacionCompleta()
{
    if (!enCurso())
        return;
    while (m_sim.tiempo() + SimuladorSintonizacion::kDt / 2 < m_gen.duracion)
        pasoSimulacion();
    terminar();
}

void BloquePrueba::terminar()
{
    m_temporizador->stop();
    m_btnIniciar->setEnabled(m_inicioPermitido);
    m_btnDetener->setEnabled(false);
    m_btnCsv->setEnabled(!m_muestras.isEmpty());
    m_cmbLazo->setEnabled(true);
    m_cmbSenal->setEnabled(true);
    m_lblEstado->setText(QString("Prueba #%1 terminada").arg(m_idPrueba));
    mostrarMetricas();
    emit pruebaTerminada();
}

void BloquePrueba::detener(const QString &motivo)
{
    if (!enCurso())
        return;
    terminar();
    m_lblEstado->setText(QString("Prueba #%1 %2").arg(m_idPrueba).arg(motivo));
    emit evento(QString("Sintonización: prueba #%1 %2").arg(m_idPrueba).arg(motivo));
}

void BloquePrueba::mostrarMetricas()
{
    const QString u = m_ctx.unidad ? m_ctx.unidad(m_lazoEnCurso) : QString();
    const QString uSal = m_ctx.unidadSalida ? m_ctx.unidadSalida(m_lazoEnCurso) : QString();
    if (m_muestras.size() < 20) {
        m_lblMetricas->setText("Prueba demasiado corta para calcular métricas.");
        return;
    }
    double salidaPico = 0;
    for (const MuestraSintonia &s : m_muestras)
        salidaPico = (std::max)(salidaPico, std::abs(s.salida));
    GananciasPid g1, g2;
    if (m_ctx.ganancias)
        m_ctx.ganancias(m_lazoEnCurso, g1, g2);
    const double salidaMax = esAnguloUav(m_lazoEnCurso) ? g2.salidaMax : g1.salidaMax;
    const bool satura = salidaMax > 0 && salidaPico >= 0.99 * salidaMax;
    const QString pico = QString("Salida pico <b>%1 %2</b>%3").arg(salidaPico, 0, 'f', 2).arg(uSal)
                             .arg(satura ? " <span style='color:" + Tema::hex(Tema::Precaucion) + "'>⚠ satura: el PID llegó a su límite</span>" : "");

    QString texto;
    if (m_gen.tipo == TipoSenal::Escalon) {
        // El escalón cuenta desde que la Zynq APLICA la nueva consigna (llega por el enlace)
        const double r0 = m_muestras.first().referencia;
        double t0 = -1, r1 = r0;
        for (const MuestraSintonia &s : m_muestras)
            if (std::abs(s.referencia - r0) > 1e-9) {
                t0 = s.t;
                r1 = s.referencia;
                break;
            }
        if (t0 < 0) {
            m_lblMetricas->setText("La consigna no cambió (¿amplitud 0 o recortada por el límite?). " + pico);
            return;
        }
        m_metricas = MetricasEscalon::calcular(m_muestras, t0, r0, r1);
        auto tiempo = [](double t) { return t < 0 ? QString("<span style='color:" + Tema::hex(Tema::Error) + "'>no se alcanza</span>")
                                                  : QString("<b>%1 s</b>").arg(t, 0, 'f', 2); };
        texto = QString("Escalón %1 → %2 %3 · Sobrepaso <b>%4 %</b> · Subida %5 · "
                        "Establec. %6 · Error final <b>%7 %3</b> · %8")
                    .arg(r0, 0, 'g', 4).arg(r1, 0, 'g', 4).arg(u)
                    .arg(m_metricas.sobrepasoPct, 0, 'f', 1)
                    .arg(tiempo(m_metricas.tSubida), tiempo(m_metricas.tEstablecimiento))
                    .arg(m_metricas.errorPermanente, 0, 'g', 3)
                    .arg(pico);
        m_grafica->setLineaHorizontal(r1, "consigna final");
    } else {
        // Seno, rampa, cuadrada, manual: error cuadrático medio después del arranque
        double suma = 0;
        int n = 0;
        for (const MuestraSintonia &s : m_muestras)
            if (s.t >= GeneradorConsigna::kRetardo) {
                suma += (s.referencia - s.medida) * (s.referencia - s.medida);
                ++n;
            }
        texto = QString("Error RMS (consigna − medida) <b>%1 %2</b> · %3")
                    .arg(n ? std::sqrt(suma / n) : 0.0, 0, 'g', 3).arg(u, pico);
    }
    const int modo = m_ctx.modo ? m_ctx.modo() : 0;
    const QString nota = modo == SintonizacionWidget::Simulacion
                 ? QString("<span style='color:" + Tema::hex(Tema::TextoSec) + "'>Simulación en GRIFO (PID a 100 Hz, modelo simple del vehículo). "
                           "Con el vehículo real las métricas en vivo salen de la telemetría (%1 Hz) y son aproximadas: "
                           "el ajuste fino se hace con el log de la SD (prueba #%2).</span>")
                       .arg(1.0 / (m_ctx.periodoEnlace ? m_ctx.periodoEnlace() : 0.2), 0, 'g', 2).arg(m_idPrueba)
                 : QString();
    m_lblMetricas->setText(texto);
    const QString ayuda = m_gen.tipo == TipoSenal::Escalon
        ? QString("<br><br>Subida: del 10 % al 90 % del escalón · Establec.: hasta quedar en la banda ±2 % · "
                  "Error final: diferencia en régimen permanente")
        : QString();
    m_lblMetricas->setToolTip(texto + ayuda + (nota.isEmpty() ? QString() : "<br><br>" + nota));
}

void BloquePrueba::exportarCsv()
{
    if (m_muestras.isEmpty())
        return;
    const QString ruta = QFileDialog::getSaveFileName(this, "Exportar la prueba",
                                                      QString("sintonia_prueba_%1.csv").arg(m_idPrueba), "CSV (*.csv)");
    if (ruta.isEmpty())
        return;
    QSaveFile archivo(ruta);
    if (!archivo.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QMessageBox::warning(this, "Error", "No se pudo guardar:\n" + archivo.errorString());
        return;
    }
    GananciasPid g1, g2;
    if (m_ctx.ganancias)
        m_ctx.ganancias(m_lazoEnCurso, g1, g2);
    QTextStream out(&archivo);
    out << "# GRIFO - prueba de sintonizacion #" << m_idPrueba << " - " << QDateTime::currentDateTime().toString(Qt::ISODate) << "\n";
    out << "# lazo=" << m_cmbLazo->itemText(m_cmbLazo->findData(int(m_lazoEnCurso)))
        << " senal=" << m_cmbSenal->currentText() << " unidad=" << (m_ctx.unidad ? m_ctx.unidad(m_lazoEnCurso) : "") << "\n";
    out << "# kp=" << g1.kp << " ki=" << g1.ki << " kd=" << g1.kd << " limiteI=" << g1.limiteI << " salidaMax=" << g1.salidaMax << "\n";
    out << "t_s,referencia,medida,medida2,salida\n";
    for (const MuestraSintonia &s : m_muestras)
        out << QString::number(s.t, 'f', 3) << ',' << s.referencia << ',' << s.medida << ',' << s.medida2 << ',' << s.salida << '\n';
    out.flush();
    if (!archivo.commit())
        QMessageBox::warning(this, "Error", "No se pudo guardar:\n" + archivo.errorString());
}

// =============================================================================================
//  SintonizacionWidget
// =============================================================================================

SintonizacionWidget::SintonizacionWidget(QWidget *parent)
    : QWidget(parent)
{
    auto *capa = new QVBoxLayout(this);
    capa->addWidget(crearBarraSuperior());
    m_paginas = new QStackedWidget(this);
    m_paginaUgv = new QWidget(m_paginas);
    m_paginaUav = new QWidget(m_paginas);
    new QVBoxLayout(m_paginaUgv);
    new QVBoxLayout(m_paginaUav);
    m_paginas->addWidget(m_paginaUgv);
    m_paginas->addWidget(m_paginaUav);
    capa->addWidget(m_paginas, 1);

    // Esc = PARADA (cuando el foco está en esta pestaña)
    auto *esc = new QShortcut(QKeySequence(Qt::Key_Escape), this);
    esc->setContext(Qt::WidgetWithChildrenShortcut);
    connect(esc, &QShortcut::activated, this, &SintonizacionWidget::parada);
}

QWidget *SintonizacionWidget::crearBarraSuperior()
{
    auto *barra = new QGroupBox(this);   // sin título: la pestaña ya se llama Sintonización
    auto *capa = new QVBoxLayout(barra);

    auto *fila = new QHBoxLayout;
    m_cmbVehiculo = new QComboBox(barra);
    m_cmbVehiculo->setObjectName("cmbVehiculoSintonia");
    m_cmbVehiculo->addItems({"UGV", "Cuadricóptero"});
    m_cmbModo = new QComboBox(barra);
    m_cmbModo->setObjectName("cmbModoSintonia");
    m_cmbModo->addItem("Simulación en GRIFO", Simulacion);
    m_cmbModo->addItem("Banco: vehículo real", Banco);
    m_cmbModo->addItem("HIL: Zynq + planta simulada", Hil);
    m_cmbTasa = new QComboBox(barra);
    m_cmbTasa->addItem("5 Hz", 0.2);
    m_cmbTasa->addItem("1 Hz", 1.0);
    m_cmbTasa->setToolTip("Tasa a la que GRIFO envía la consigna y recibe la telemetría (la misma del resto de mensajes)");
    m_chkSimularEnlace = new QCheckBox("Simular el enlace", barra);
    m_chkSimularEnlace->setChecked(true);
    m_chkSimularEnlace->setToolTip("La consigna llega a la Zynq a la tasa del enlace (y con ~40 ms de retardo), "
                                   "como pasará con el XBee. Desmárcalo para ver la respuesta ideal");
    m_btnParada = new QPushButton("■ PARADA", barra);
    m_btnParada->setObjectName("btnParada");
    m_btnParada->setMinimumSize(150, 44);
    m_btnParada->setStyleSheet("QPushButton { background: " + Tema::hex(Tema::Error) + "; color: white; font-weight: bold; font-size: 16px;"
                               " border-radius: 6px; } QPushButton:pressed { background: " + Tema::hex(Tema::Error) + "; }");
    m_btnParada->setToolTip("Detiene la prueba: fin del bypass y vehículo en HOLD (tecla Esc)");

    fila->addWidget(new QLabel("Vehículo", barra));
    fila->addWidget(m_cmbVehiculo);
    fila->addSpacing(12);
    fila->addWidget(new QLabel("Modo", barra));
    fila->addWidget(m_cmbModo);
    fila->addSpacing(12);
    fila->addWidget(new QLabel("Consigna / telemetría", barra));
    fila->addWidget(m_cmbTasa);
    fila->addWidget(m_chkSimularEnlace);
    fila->addSpacing(12);
    m_ledGanancias = new SemaforoWidget(16, barra);
    m_lblGanancias = new QLabel("Ganancias en el vehículo: sin confirmar", barra);
    fila->addWidget(m_ledGanancias);
    fila->addWidget(m_lblGanancias);
    fila->addStretch(1);
    // La fila de controles y, a la derecha, el botón de PARADA ocupando dos filas
    auto *arriba = new QHBoxLayout;
    auto *izquierda = new QVBoxLayout;
    izquierda->addLayout(fila);
    arriba->addLayout(izquierda, 1);
    arriba->addWidget(m_btnParada, 0, Qt::AlignTop);
    capa->addLayout(arriba);

    // Barreras de seguridad (solo con el vehículo real o la Zynq)
    m_filaSeguridad = new QWidget(barra);
    auto *capaSeg = new QHBoxLayout(m_filaSeguridad);
    capaSeg->setContentsMargins(0, 0, 0, 0);
    capaSeg->addWidget(new QLabel("<b>Antes de cada prueba:</b>", m_filaSeguridad));
    for (const char *texto : {"Vehículo sujeto (ruedas en el aire / dron en banco) o zona despejada",
                              "Piloto de seguridad con la radio Futaba listo",
                              "Revisé la consigna y los límites"}) {
        auto *c = new QCheckBox(texto, m_filaSeguridad);
        m_chkSeguridad.append(c);
        capaSeg->addWidget(c);
    }
    capaSeg->addStretch(1);
    izquierda->addWidget(m_filaSeguridad);

    // La explicación del modo va en la ayuda del icono ⓘ junto al combo (ahorra una fila)
    m_lblAvisoModo = new QLabel("ⓘ", barra);
    m_lblAvisoModo->setStyleSheet("color: " + Tema::hex(Tema::TextoSec) + "; font-size: 15px");
    fila->insertWidget(fila->indexOf(m_cmbModo) + 1, m_lblAvisoModo);

    connect(m_cmbVehiculo, &QComboBox::currentIndexChanged, this, [this](int i) {
        parada();
        m_paginas->setCurrentIndex(i);
    });
    connect(m_cmbModo, &QComboBox::currentIndexChanged, this, [this] {
        parada();
        for (QCheckBox *c : m_chkSeguridad)   // otro modo: volver a confirmar
            c->setChecked(false);
        actualizarSeguridad();
    });
    connect(m_chkSimularEnlace, &QCheckBox::toggled, this, [this] {
        for (BloquePrueba *b : m_bloques)
            b->actualizarUnidades();
    });
    connect(m_btnParada, &QPushButton::clicked, this, &SintonizacionWidget::parada);
    actualizarSeguridad();
    return barra;
}

void SintonizacionWidget::actualizarSeguridad()
{
    const int m = modo();
    m_filaSeguridad->setVisible(m != Simulacion);
    m_chkSimularEnlace->setVisible(m == Simulacion);
    // Una línea corta a la vista; la explicación completa, al pasar el ratón
    QString corto, completo;
    switch (m) {
    case Simulacion:
        corto = "Simulación: PID a 100 Hz contra un modelo del vehículo, para practicar y hacer un primer ajuste.";
        completo = "Simulación en GRIFO: PID discreto a 100 Hz contra un modelo simple del vehículo. "
                   "Sirve para practicar el procedimiento y para un primer ajuste; los valores finales "
                   "salen de las pruebas con el vehículo real.";
        break;
    case Banco:
        corto = "Banco: bypass del guiado con GRIFO_TUNING_SETPOINT; la Zynq para si faltan 3 consignas. "
                "Respuesta completa en el log de la SD.";
        completo = "Banco: GRIFO pone el vehículo en modo TUNING y envía la consigna en GRIFO_TUNING_SETPOINT "
                   "a la tasa elegida (bypass del guiado hacia los controladores). La Zynq la retiene hasta "
                   "la siguiente y para si deja de llegar 3 periodos seguidos. La telemetría llega a la misma "
                   "tasa: las métricas en vivo son aproximadas; la respuesta completa queda en el log de la SD.";
        break;
    case Hil:
        corto = "HIL: controladores reales de la Zynq contra una planta simulada en la PL; el vehículo no se mueve.";
        completo = "HIL: la Zynq ejecuta sus controladores reales contra una planta simulada en la PL "
                   "(el vehículo no se mueve). Mismo protocolo que el modo Banco.";
        break;
    }
    m_lblAvisoModo->setToolTip("<b>" + corto + "</b><br><br>" + completo);
    m_cmbModo->setToolTip(completo);
}

int SintonizacionWidget::modo() const
{
    return m_cmbModo->currentData().toInt();
}

bool SintonizacionWidget::puedeIniciarEnVehiculo(QString *motivo) const
{
    QStringList faltan;
    const bool aereo = m_cmbVehiculo->currentIndex() == 1;
    const auto &desbloqueadas = aereo ? m_desbloqueadasUav : m_desbloqueadasUgv;
    if (desbloqueadas && !desbloqueadas())
        faltan << "• Las ganancias están bloqueadas: pulsa «Modo sintonización…» (arriba de los PID).";
    for (const QCheckBox *c : m_chkSeguridad)
        if (!c->isChecked())
            faltan << "• Falta confirmar: " + c->text();
    if (!m_enlace)
        faltan << "• No hay enlace MAVLink con el vehículo (GRIFO todavía no tiene la capa MAVLink conectada). "
                  "Mientras tanto usa el modo «Simulación en GRIFO».";
    if (motivo)
        *motivo = faltan.join('\n');
    return faltan.isEmpty();
}

double SintonizacionWidget::limite(LazoSintonia lazo) const
{
    const ParametrosPlanta p = m_parametrosUgv ? m_parametrosUgv() : ParametrosPlanta();
    switch (lazo) {
    case LazoSintonia::UgvRuedaIzq:
    case LazoSintonia::UgvRuedaDer:
    case LazoSintonia::UgvVelocidad:
        return p.velMax;
    case LazoSintonia::UgvDireccion:
        switch (p.variableDir) {
        case VariableDireccion::Rumbo:        return 180.0;
        case VariableDireccion::VelGuinada:   return 120.0;
        case VariableDireccion::AnguloRuedas: return p.anguloMax;
        }
        break;
    case LazoSintonia::UavRateRoll:
    case LazoSintonia::UavRatePitch:
    case LazoSintonia::UavRateYaw:
        return 300.0;
    case LazoSintonia::UavAnguloRoll:
    case LazoSintonia::UavAnguloPitch:
        return 45.0;
    case LazoSintonia::UavAnguloYaw:
        return 180.0;
    }
    return 1.0;
}

QString SintonizacionWidget::unidad(LazoSintonia lazo) const
{
    if (lazo == LazoSintonia::UgvDireccion) {
        const ParametrosPlanta p = m_parametrosUgv ? m_parametrosUgv() : ParametrosPlanta();
        return p.variableDir == VariableDireccion::VelGuinada ? "°/s" : "°";
    }
    if (esLazoUav(lazo))
        return esAnguloUav(lazo) ? "°" : "°/s";
    return "m/s";
}

ContextoPrueba SintonizacionWidget::contexto()
{
    ContextoPrueba c;
    c.ganancias = [this](LazoSintonia l, GananciasPid &g1, GananciasPid &g2) {
        auto motor = [this](const char *lado) {
            const QString b = QString("spnPid") + lado;
            GananciasPid g;
            g.kp = valorDe(m_pidMotores, (b + "Kp"));
            g.ki = valorDe(m_pidMotores, (b + "Ki"));
            g.kd = valorDe(m_pidMotores, (b + "Kd"));
            g.limiteI = valorDe(m_pidMotores, (b + "Imax"), 100);
            g.salidaMax = valorDe(m_pidMotores, (b + "Omax"), 100);
            return g;
        };
        auto rate = [this](const QString &eje) {
            GananciasPid g;
            g.kp = valorDe(m_pidUav, ("spnRate" + eje + "Kp"));
            g.ki = valorDe(m_pidUav, ("spnRate" + eje + "Ki"));
            g.kd = valorDe(m_pidUav, ("spnRate" + eje + "Kd"));
            g.limiteI = 0.5;   // como el IMAX por defecto de ArduPilot
            g.salidaMax = 1.0;
            return g;
        };
        auto angulo = [this](const QString &eje) {
            GananciasPid g;
            g.kp = valorDe(m_pidUav, ("spnAngulo" + eje + "Kp"));
            return g;
        };
        switch (l) {
        case LazoSintonia::UgvRuedaIzq:
        case LazoSintonia::UgvRuedaDer:
        case LazoSintonia::UgvVelocidad:
            g1 = motor("L");
            g2 = motor("R");
            if (l == LazoSintonia::UgvRuedaDer)
                g1 = g2;
            break;
        case LazoSintonia::UgvDireccion:
            g1.kp = valorDe(m_pidDireccion, "spnDirKp");
            g1.ki = valorDe(m_pidDireccion, "spnDirKi");
            g1.kd = valorDe(m_pidDireccion, "spnDirKd");
            g1.limiteI = valorDe(m_pidDireccion, "spnDirImax", 10);
            g1.salidaMax = valorDe(m_pidDireccion, "spnDirOmax", 30);
            g2 = g1;
            break;
        case LazoSintonia::UavRateRoll:  g1 = g2 = rate("Roll"); break;
        case LazoSintonia::UavRatePitch: g1 = g2 = rate("Pitch"); break;
        case LazoSintonia::UavRateYaw:   g1 = g2 = rate("Yaw"); break;
        case LazoSintonia::UavAnguloRoll:  g1 = angulo("Roll");  g2 = rate("Roll"); break;
        case LazoSintonia::UavAnguloPitch: g1 = angulo("Pitch"); g2 = rate("Pitch"); break;
        case LazoSintonia::UavAnguloYaw:   g1 = angulo("Yaw");   g2 = rate("Yaw"); break;
        }
    };
    c.planta = [this] { return m_parametrosUgv ? m_parametrosUgv() : ParametrosPlanta(); };
    c.limite = [this](LazoSintonia l) { return limite(l); };
    c.unidad = [this](LazoSintonia l) { return unidad(l); };
    c.titulo = [this](LazoSintonia l) {
        if (l == LazoSintonia::UgvDireccion && m_pidDireccion)
            if (const auto *cmb = m_pidDireccion->findChild<QComboBox *>("cmbDirVariable"))
                return "Dirección: " + cmb->currentText().section(" (", 0, 0);
        return QString();
    };
    c.unidadSalida = [](LazoSintonia l) {
        if (esLazoUav(l)) return QString("u, −1…1");
        return l == LazoSintonia::UgvDireccion ? QString("° de rueda") : QString("% PWM");
    };
    c.modo = [this] { return modo(); };
    c.periodoEnlace = [this] { return m_cmbTasa->currentData().toDouble(); };
    c.simularEnlace = [this] { return modo() != Simulacion || m_chkSimularEnlace->isChecked(); };
    c.puedeIniciarEnVehiculo = [this](QString *motivo) { return puedeIniciarEnVehiculo(motivo); };
    c.nuevoIdPrueba = [] {
        // Número de prueba único y creciente: también lo recibe la Zynq (test_id) y queda en el
        // log de la SD, así cada gráfica de GRIFO se encuentra después en el log.
        QSettings s;
        const int id = s.value("sintonizacion/ultimaPrueba", 0).toInt() % 65535 + 1;
        s.setValue("sintonizacion/ultimaPrueba", id);
        return id;
    };
    return c;
}

void SintonizacionWidget::conectarBloque(BloquePrueba *b)
{
    m_bloques.append(b);
    connect(b, &BloquePrueba::enviarGananciasSolicitado, this, &SintonizacionWidget::enviarGananciasSolicitado);
    connect(b, &BloquePrueba::evento, this, &SintonizacionWidget::evento);
    // Una sola prueba a la vez: mientras un bloque prueba, los otros no pueden iniciar
    connect(b, &BloquePrueba::pruebaIniciada, this, [this, b] {
        for (BloquePrueba *otro : m_bloques)
            if (otro != b)
                otro->setInicioPermitido(false);
        m_cmbVehiculo->setEnabled(false);
        m_cmbModo->setEnabled(false);
        m_cmbTasa->setEnabled(false);
    });
    connect(b, &BloquePrueba::pruebaTerminada, this, [this] {
        for (BloquePrueba *otro : m_bloques)
            otro->setInicioPermitido(true);
        m_cmbVehiculo->setEnabled(true);
        m_cmbModo->setEnabled(true);
        m_cmbTasa->setEnabled(true);
    });
}

void SintonizacionWidget::setUgv(QGroupBox *pidMotores, QGroupBox *pidDireccion, QWidget *panelBloqueo,
                                 std::function<ParametrosPlanta()> parametros, std::function<bool()> desbloqueadas)
{
    m_pidMotores = pidMotores;
    m_pidDireccion = pidDireccion;
    m_parametrosUgv = std::move(parametros);
    m_desbloqueadasUgv = std::move(desbloqueadas);
    auto *capa = static_cast<QVBoxLayout *>(m_paginaUgv->layout());
    if (panelBloqueo)
        capa->addWidget(panelBloqueo);
    auto *fila = new QHBoxLayout;
    const ContextoPrueba ctx = contexto();
    auto *propulsion = new BloquePrueba("Control propulsivo — motores", pidMotores,
                                        {{"Velocidad de las dos ruedas", LazoSintonia::UgvVelocidad},
                                         {"Rueda izquierda", LazoSintonia::UgvRuedaIzq},
                                         {"Rueda derecha", LazoSintonia::UgvRuedaDer}},
                                        ctx, false, m_paginaUgv);
    auto *direccion = new BloquePrueba("Control de dirección — steering", pidDireccion,
                                       {{"Variable del PID de dirección", LazoSintonia::UgvDireccion}},
                                       ctx, true, m_paginaUgv);
    fila->addWidget(propulsion, 1);
    fila->addWidget(direccion, 1);
    capa->addLayout(fila, 1);
    conectarBloque(propulsion);
    conectarBloque(direccion);
    // Cambiar la variable controlada del PID de dirección cambia las unidades de la consigna
    if (pidDireccion)
        if (auto *cmb = pidDireccion->findChild<QComboBox *>("cmbDirVariable"))
            connect(cmb, &QComboBox::currentIndexChanged, direccion, &BloquePrueba::actualizarUnidades);
}

void SintonizacionWidget::setUav(QGroupBox *pidUav, QWidget *panelBloqueo, std::function<bool()> desbloqueadas)
{
    m_pidUav = pidUav;
    m_desbloqueadasUav = std::move(desbloqueadas);
    auto *capa = static_cast<QVBoxLayout *>(m_paginaUav->layout());
    if (panelBloqueo)
        capa->addWidget(panelBloqueo);
    auto *bloque = new BloquePrueba("Control de actitud — Cuadricóptero", pidUav,
                                    {{"Rate roll", LazoSintonia::UavRateRoll},
                                     {"Rate pitch", LazoSintonia::UavRatePitch},
                                     {"Rate yaw", LazoSintonia::UavRateYaw},
                                     {"Ángulo roll (con su rate)", LazoSintonia::UavAnguloRoll},
                                     {"Ángulo pitch (con su rate)", LazoSintonia::UavAnguloPitch},
                                     {"Ángulo yaw (con su rate)", LazoSintonia::UavAnguloYaw}},
                                    contexto(), false, m_paginaUav);
    capa->addWidget(bloque, 1);
    conectarBloque(bloque);
}

void SintonizacionWidget::setVehiculoAereo(bool aereo)
{
    m_cmbVehiculo->setCurrentIndex(aereo ? 1 : 0);
}

void SintonizacionWidget::setEstadoGanancias(bool confirmadas, const QString &detalle)
{
    m_ledGanancias->setVerde(confirmadas);
    m_lblGanancias->setText(confirmadas ? "Ganancias en el vehículo: confirmadas" : "Ganancias en el vehículo: sin confirmar");
    m_lblGanancias->setToolTip(detalle);
}

void SintonizacionWidget::parada()
{
    bool habia = false;
    for (BloquePrueba *b : m_bloques)
        if (b->enCurso()) {
            habia = true;
            b->detener("detenida con PARADA");
        }
    // Con el vehículo real, además: GRIFO_TUNING_SETPOINT con bypass_mask = 0 y modo HOLD
    if (habia && modo() != Simulacion)
        emit evento("■ PARADA: fin del bypass y vehículo en HOLD");
}
