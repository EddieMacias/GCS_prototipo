#include "logwidget.h"
#include "graficarespuesta.h"
#include "reportelog.h"
#include "tema.h"

#include <QApplication>
#include <QComboBox>
#include <QDesktopServices>
#include <QTabWidget>
#include <QUrl>
#include <QDoubleSpinBox>
#include <QFile>
#include <QFileDialog>
#include <QFileInfo>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QListWidget>
#include <QMessageBox>
#include <QPushButton>
#include <QSaveFile>
#include <QSettings>
#include <QSplitter>
#include <QTableWidget>
#include <QTextStream>
#include <QVBoxLayout>
#include <QtMath>
#include <algorithm>
#include <cmath>
#include <limits>

namespace {
// Colores de las series (distintos entre sí; el cian queda para la primera, la referencia)
const QColor kColores[] = {QColor("#36B8C4"), QColor("#E9B44C"), QColor("#48B881"), QColor("#E56B6F"),
                           QColor("#6FA8DC"), QColor("#C792EA"), QColor("#F78C6C"), QColor("#B0BEC5")};

// Accesos rápidos: referencia y medida de cada lazo. Cada nombre vale tal cual o como final de
// «TRAMA.campo» (p. ej. "v_ref" encuentra GUCTL.v_ref); "a|b" son alternativas.
struct Preset { const char *nombre; QStringList columnas; };
const QVector<Preset> &presets()
{
    static const QVector<Preset> p = {
        {"Velocidad · v_ref vs v", {"v_ref", "v"}},
        {"Rumbo · psi_ref vs psi", {"psi_ref", "psi"}},
        {"Guiñada · r_ref vs r", {"r_ref", "r"}},
        {"Rueda izquierda · wl_ref vs wl", {"wl_ref", "wl"}},
        {"Rueda derecha · wr_ref vs wr", {"wr_ref", "wr"}},
        {"Salidas de los PID · u_l, u_r", {"u_l", "u_r"}},
        {"Dirección · delta_ref y PWM del servo", {"delta_ref", "pwm_servo"}},
        {"Guiado · error transversal", {"xte"}},
        {"Batería · voltaje y corriente", {"bat_mv|mv", "bat_ma|ma"}},
        {"IMU · actitud (yaw, pitch, roll)", {"yaw", "pitch", "roll"}},
        {"Fusión del rumbo · psi_fus, yaw y cog", {"psi_fus", "yaw", "cog"}},
    };
    return p;
}

double envolver180(double a)
{
    a = std::fmod(a + 180.0, 360.0);
    if (a < 0)
        a += 360.0;
    return a - 180.0;
}

QString duracionTexto(double s)
{
    return s >= 120 ? QString("%1 min").arg(s / 60, 0, 'f', 1) : QString("%1 s").arg(s, 0, 'f', 1);
}

QString num(double v, int dec = 3) { return std::isfinite(v) ? QString::number(v, 'f', dec) : QString("—"); }
} // namespace

LogWidget::LogWidget(QWidget *parent)
    : QWidget(parent)
{
    auto *raiz = new QVBoxLayout(this);
    raiz->setContentsMargins(4, 4, 4, 4);
    raiz->setSpacing(6);

    // 1) Barra: abrir, archivo e información
    auto *barra = new QHBoxLayout;
    auto *btnAbrir = new QPushButton("Abrir log de la SD…", this);
    btnAbrir->setToolTip("Log copiado de la micro SD del vehículo al terminar la misión: tramas $GU…*hh "
                         "(ICD 4.12), tramas con etiqueta de otros proyectos o CSV con encabezado");
    Tema::marcarPrimario(btnAbrir);
    m_lblArchivo = new QLabel("Ningún log abierto", this);
    m_lblArchivo->setStyleSheet(QString("color:%1").arg(Tema::hex(Tema::TextoSec)));
    m_lblInfo = new QLabel(this);
    m_btnExportar = new QPushButton("Exportar tramo (CSV)…", this);
    m_btnExportar->setToolTip("Guarda solo el tramo y las variables elegidas, para MATLAB o Excel");
    m_btnExportar->setEnabled(false);
    auto *btnFormato = new QPushButton("Formato de tramas…", this);
    btnFormato->setToolTip("Archivo JSON con el nombre y la unidad de cada campo de las tramas de otro proyecto "
                           "(SSTM:…, CGM1:…). Las tramas $GU de GRIFO no lo necesitan: su formato va incluido.");
    m_btnReporte = new QPushButton("Reporte por sistemas (PDF)…", this);
    m_btnReporte->setToolTip("Una figura por sistema con renglones para comentarios, del tramo elegido");
    m_btnKml = new QPushButton("Exportar KML…", this);
    m_btnKml->setToolTip("Trayectoria del tramo elegido para Google Earth");
    for (QPushButton *b : {m_btnReporte, m_btnKml})
        b->setEnabled(false);
    barra->addWidget(btnAbrir);
    barra->addWidget(btnFormato);
    barra->addWidget(m_lblArchivo, 1);
    barra->addWidget(m_lblInfo);
    barra->addWidget(m_btnReporte);
    barra->addWidget(m_btnKml);
    barra->addWidget(m_btnExportar);
    raiz->addLayout(barra);

    // 2) Cuerpo: [variables y tramo] | [gráfica + análisis]
    auto *divisor = new QSplitter(Qt::Horizontal, this);
    raiz->addWidget(divisor, 1);

    auto *izq = new QWidget(divisor);
    auto *colIzq = new QVBoxLayout(izq);
    colIzq->setContentsMargins(0, 0, 0, 0);
    auto *grpTramo = new QGroupBox("Tramo", izq);
    auto *filaTramo = new QGridLayout(grpTramo);
    m_cmbPrueba = new QComboBox(grpTramo);
    m_cmbPrueba->setObjectName("cmbPrueba");
    m_cmbPrueba->setToolTip("Cada prueba de Sintonización tiene su test_id: elige una para ver solo esa respuesta");
    m_spnDesde = new QDoubleSpinBox(grpTramo);
    m_spnHasta = new QDoubleSpinBox(grpTramo);
    for (QDoubleSpinBox *s : {m_spnDesde, m_spnHasta}) {
        s->setDecimals(2);
        s->setSuffix(" s");
        s->setRange(0, 1e7);
        s->setKeyboardTracking(false);
    }
    filaTramo->addWidget(new QLabel("Prueba:", grpTramo), 0, 0);
    filaTramo->addWidget(m_cmbPrueba, 0, 1, 1, 3);
    filaTramo->addWidget(new QLabel("Desde:", grpTramo), 1, 0);
    filaTramo->addWidget(m_spnDesde, 1, 1);
    filaTramo->addWidget(new QLabel("hasta:", grpTramo), 1, 2);
    filaTramo->addWidget(m_spnHasta, 1, 3);
    m_lblFormato = new QLabel(grpTramo);
    m_lblFormato->setWordWrap(true);
    m_lblFormato->setStyleSheet(QString("color:%1; font-size:11px").arg(Tema::hex(Tema::TextoSec)));
    filaTramo->addWidget(m_lblFormato, 2, 0, 1, 4);
    colIzq->addWidget(grpTramo);

    auto *grpVars = new QGroupBox("Variables", izq);
    auto *colVars = new QVBoxLayout(grpVars);
    m_cmbPreset = new QComboBox(grpVars);
    m_cmbPreset->setObjectName("cmbPreset");
    m_cmbPreset->addItem("Acceso rápido…");
    for (const Preset &p : presets())
        m_cmbPreset->addItem(p.nombre);
    m_lista = new QListWidget(grpVars);
    m_lista->setToolTip("Marca las variables que quieres ver en la gráfica");
    colVars->addWidget(m_cmbPreset);
    colVars->addWidget(m_lista, 1);
    colIzq->addWidget(grpVars, 1);
    izq->setMinimumWidth(230);
    izq->setMaximumWidth(320);

    auto *der = new QWidget(divisor);
    auto *colDer = new QVBoxLayout(der);
    colDer->setContentsMargins(0, 0, 0, 0);
    m_grafica = new GraficaRespuesta(der);
    m_grafica->setTitulo("Abre un log para ver sus variables", QString());
    m_tray = new VistaTrayectoria(der);
    m_vistas = new QTabWidget(der);
    m_vistas->setObjectName("vistasLog");
    m_vistas->addTab(m_grafica, "Gráfica");
    m_vistas->addTab(m_tray, "Trayectoria");
    m_tblEventos = new QTableWidget(0, 3, der);
    m_tblEventos->setHorizontalHeaderLabels({"t (s)", "Trama", "Detalle"});
    m_tblEventos->verticalHeader()->hide();
    m_tblEventos->horizontalHeader()->setSectionResizeMode(0, QHeaderView::ResizeToContents);
    m_tblEventos->horizontalHeader()->setSectionResizeMode(1, QHeaderView::ResizeToContents);
    m_tblEventos->horizontalHeader()->setSectionResizeMode(2, QHeaderView::Stretch);
    m_tblEventos->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_tblEventos->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_tblEventos->setToolTip("Doble clic: ver ese momento en la gráfica");
    m_vistas->addTab(m_tblEventos, "Eventos");
    connect(m_tblEventos, &QTableWidget::cellDoubleClicked, this, [this](int fila, int) { irAEvento(fila); });
    colDer->addWidget(m_vistas, 3);

    auto *abajo = new QHBoxLayout;
    auto *grpAnalisis = new QGroupBox("Respuesta del lazo (referencia vs medida)", der);
    auto *colAn = new QGridLayout(grpAnalisis);
    m_cmbRef = new QComboBox(grpAnalisis);
    m_cmbMedida = new QComboBox(grpAnalisis);
    auto *btnAnalizar = new QPushButton("Analizar tramo", grpAnalisis);
    m_lblAnalisis = new QLabel("Elige una referencia y su medida, y un tramo con un escalón.", grpAnalisis);
    m_lblAnalisis->setWordWrap(true);
    m_lblAnalisis->setTextFormat(Qt::RichText);
    m_lblAnalisis->setAlignment(Qt::AlignTop | Qt::AlignLeft);
    colAn->addWidget(new QLabel("Referencia:", grpAnalisis), 0, 0);
    colAn->addWidget(m_cmbRef, 0, 1);
    colAn->addWidget(new QLabel("Medida:", grpAnalisis), 0, 2);
    colAn->addWidget(m_cmbMedida, 0, 3);
    colAn->addWidget(btnAnalizar, 0, 4);
    colAn->addWidget(m_lblAnalisis, 1, 0, 1, 5);
    colAn->setRowStretch(1, 1);
    abajo->addWidget(grpAnalisis, 3);

    auto *grpStats = new QGroupBox("Estadísticas del tramo", der);
    auto *colSt = new QVBoxLayout(grpStats);
    m_tblStats = new QTableWidget(0, 4, grpStats);
    m_tblStats->setHorizontalHeaderLabels({"Variable", "Mín", "Máx", "Media"});
    m_tblStats->verticalHeader()->hide();
    m_tblStats->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    m_tblStats->setEditTriggers(QAbstractItemView::NoEditTriggers);
    colSt->addWidget(m_tblStats);
    abajo->addWidget(grpStats, 2);
    colDer->addLayout(abajo, 2);
    divisor->addWidget(izq);
    divisor->addWidget(der);
    divisor->setStretchFactor(1, 1);

    connect(btnAbrir, &QPushButton::clicked, this, &LogWidget::abrir);
    connect(btnFormato, &QPushButton::clicked, this, &LogWidget::elegirFormato);
    connect(m_btnReporte, &QPushButton::clicked, this, &LogWidget::generarReporte);
    connect(m_btnKml, &QPushButton::clicked, this, &LogWidget::exportarKml);
    cargarFormatoGuardado();
    connect(m_btnExportar, &QPushButton::clicked, this, &LogWidget::exportarTramo);
    connect(m_cmbPreset, &QComboBox::activated, this, &LogWidget::aplicarPreset);
    connect(m_cmbPrueba, &QComboBox::activated, this, &LogWidget::elegirPrueba);
    connect(m_spnDesde, &QDoubleSpinBox::valueChanged, this, &LogWidget::redibujar);
    connect(m_spnHasta, &QDoubleSpinBox::valueChanged, this, &LogWidget::redibujar);
    connect(m_lista, &QListWidget::itemChanged, this, [this] {
        if (!m_cambiandoLista)
            redibujar();
    });
    connect(btnAnalizar, &QPushButton::clicked, this, &LogWidget::analizar);
}

int LogWidget::columna(const QString &nombre) const
{
    // Nombre exacto; si no, «TRAMA.nombre» (la primera trama que lo tenga); "a|b" prueba cada alternativa
    for (const QString &alt : nombre.split('|')) {
        const int k = m_nombres.indexOf(alt);
        if (k >= 0)
            return k;
    }
    for (const QString &alt : nombre.split('|'))
        for (int k = 0; k < m_nombres.size(); ++k)
            if (m_nombres[k].endsWith('.' + alt))
                return k;
    return -1;
}

void LogWidget::irAEvento(int fila)
{
    bool ok = false;
    const double t = m_tblEventos->item(fila, 0) ? m_tblEventos->item(fila, 0)->text().toDouble(&ok) : 0;
    if (!ok || m_t.isEmpty())
        return;
    m_spnDesde->blockSignals(true);
    m_spnDesde->setValue(std::max(0.0, t - 2.0));
    m_spnDesde->blockSignals(false);
    m_spnHasta->setValue(std::min(m_t.last(), t + 8.0));
    redibujar();
    m_vistas->setCurrentWidget(m_grafica);
}

void LogWidget::abrir()
{
    QSettings s;
    const QString ruta = QFileDialog::getOpenFileName(this, "Abrir log de la SD", s.value("log/carpeta").toString(),
                                                      "Log de la SD (*.txt *.log *.csv);;Todos los archivos (*)");
    if (ruta.isEmpty())
        return;
    s.setValue("log/carpeta", QFileInfo(ruta).absolutePath());
    QString error;
    if (!cargar(ruta, &error))
        QMessageBox::warning(this, "Log", "No se pudo abrir el log:\n" + error);
}

bool LogWidget::cargar(const QString &ruta, QString *error)
{
    // CSV con encabezado (ICD 4.12) o tramas con etiqueta (ETIQUETA:t,valor,…) según su contenido
    TablaLog tabla;
    const bool tramas = LogTramas::esDeTramas(ruta);
    const FormatoTramas formato = tramas ? LogTramas::formatoPara(ruta, m_formato) : FormatoTramas();
    if (!(tramas ? LogTramas::cargar(ruta, formato, tabla, error) : LogTramas::cargarCsv(ruta, tabla, error)))
        return false;
    m_formatoUsado = formato;
    m_tabla = tabla;
    m_nombres = m_tabla.nombres;
    m_cols = m_tabla.cols;
    m_t = m_tabla.t;
    m_origenTiempo = m_tabla.origenTiempo;
    m_ruta = ruta;
    const int n = m_t.size();
    int ct = columna(m_origenTiempo);
    if (ct < 0)
        ct = columna("t_s");

    // Frecuencia de muestreo (mediana de los intervalos)
    QVector<double> dts;
    for (int i = 1; i < std::min(n, 2001); ++i)
        if (m_t[i] > m_t[i - 1])
            dts << m_t[i] - m_t[i - 1];
    std::sort(dts.begin(), dts.end());
    const double hz = dts.isEmpty() ? 0.0 : 1.0 / dts[dts.size() / 2];

    m_lblArchivo->setText(QFileInfo(ruta).fileName());
    m_lblArchivo->setToolTip(ruta);
    m_lblInfo->setText(QString("%1 muestras · %2 · %3 Hz").arg(n).arg(duracionTexto(m_t.last())).arg(hz, 0, 'f', 0));
    m_lblInfo->setToolTip(m_tabla.descripcion + "\nTiempo: " + m_origenTiempo);
    m_lblFormato->setText(QString("%1 · %2 tramas descartadas%3")
                              .arg(m_formatoUsado.nombre.isEmpty() ? QString(tramas ? "sin formato (campos c2, c3…)" : "CSV")
                                                                   : m_formatoUsado.nombre)
                              .arg(m_tabla.descartadas)
                              .arg(m_tabla.eventos.isEmpty() ? QString() : QString(" · %1 eventos").arg(m_tabla.eventos.size())));
    m_lblFormato->setToolTip(m_tabla.descripcion);

    // Lista de variables (todas menos las de tiempo)
    m_cambiandoLista = true;
    m_lista->clear();
    m_cmbRef->clear();
    m_cmbMedida->clear();
    for (int i = 0; i < m_nombres.size(); ++i) {
        if (i == ct)
            continue;
        auto *it = new QListWidgetItem(m_nombres[i], m_lista);
        if (!m_tabla.unidades.value(i).isEmpty())
            it->setToolTip("Unidad: " + m_tabla.unidades.value(i));
        it->setFlags(it->flags() | Qt::ItemIsUserCheckable);
        it->setCheckState(Qt::Unchecked);
        m_cmbRef->addItem(m_nombres[i]);
        m_cmbMedida->addItem(m_nombres[i]);
    }
    m_cambiandoLista = false;

    // Eventos, comandos, parámetros y pruebas recibidas
    m_tblEventos->setRowCount(0);
    for (const EventoLog &ev : m_tabla.eventos) {
        const int f = m_tblEventos->rowCount();
        m_tblEventos->insertRow(f);
        m_tblEventos->setItem(f, 0, new QTableWidgetItem(QString::number(ev.t, 'f', 2)));
        m_tblEventos->setItem(f, 1, new QTableWidgetItem(ev.etiqueta));
        m_tblEventos->setItem(f, 2, new QTableWidgetItem(ev.texto));
    }
    m_vistas->setTabText(2, m_tabla.eventos.isEmpty() ? QString("Eventos") : QString("Eventos (%1)").arg(m_tabla.eventos.size()));

    // Pruebas de Sintonización (test_id distinto de 0)
    m_cmbPrueba->clear();
    m_cmbPrueba->addItem("Todo el log", -1);
    const int cid = columna("test_id");
    if (cid >= 0) {
        QVector<int> vistos;
        for (int i = 0; i < n; ++i) {
            const int id = int(m_cols[cid][i]);
            if (id != 0 && !vistos.contains(id))
                vistos << id;
        }
        for (int id : vistos) {
            double a = 1e18, b = -1e18;
            for (int i = 0; i < n; ++i)
                if (int(m_cols[cid][i]) == id) {
                    a = std::min(a, m_t[i]);
                    b = std::max(b, m_t[i]);
                }
            m_cmbPrueba->addItem(QString("Prueba %1 · %2 s (desde %3 s)").arg(id).arg(b - a, 0, 'f', 1).arg(a, 0, 'f', 1), id);
        }
    }
    m_spnDesde->blockSignals(true);
    m_spnHasta->blockSignals(true);
    m_spnDesde->setValue(0);
    m_spnHasta->setValue(m_t.last());
    m_spnDesde->blockSignals(false);
    m_spnHasta->blockSignals(false);
    for (QPushButton *b : {m_btnExportar, m_btnReporte, m_btnKml})
        b->setEnabled(true);

    // Empezar con el lazo de velocidad si existe; si no, con las dos primeras variables
    int preset = -1;
    for (int p = 0; p < presets().size() && preset < 0; ++p) {
        bool todas = true;
        for (const QString &c : presets()[p].columnas)
            todas = todas && columna(c) >= 0;
        if (todas)
            preset = p;
    }
    if (preset >= 0) {
        aplicarPreset(preset + 1);
    } else {
        m_cambiandoLista = true;
        for (int i = 0; i < std::min(2, m_lista->count()); ++i)
            m_lista->item(i)->setCheckState(Qt::Checked);
        m_cambiandoLista = false;
        redibujar();
    }
    return true;
}

void LogWidget::aplicarPreset(int indice)
{
    if (indice <= 0 || indice > presets().size() || m_nombres.isEmpty())
        return;
    const QStringList &cols = presets()[indice - 1].columnas;
    QStringList faltan;
    m_cambiandoLista = true;
    QStringList reales;   // nombres tal como están en el log (p. ej. GUCTL.v_ref)
    for (const QString &c : cols) {
        const int k = columna(c);
        if (k < 0)
            faltan << c.section('|', 0, 0);
        else
            reales << m_nombres[k];
    }
    for (int i = 0; i < m_lista->count(); ++i)
        m_lista->item(i)->setCheckState(reales.contains(m_lista->item(i)->text()) ? Qt::Checked : Qt::Unchecked);
    m_cambiandoLista = false;
    if (cols.size() == 2 && faltan.isEmpty()) {
        m_cmbRef->setCurrentText(reales[0]);
        m_cmbMedida->setCurrentText(reales[1]);
    }
    m_cmbPreset->setCurrentIndex(0);
    redibujar();
    if (!faltan.isEmpty())
        m_lblAnalisis->setText(Tema::span(Tema::Precaucion, "El log no tiene: " + faltan.join(", ")));
    else if (cols.size() == 2)
        analizar();
}

void LogWidget::elegirPrueba(int indice)
{
    const int id = m_cmbPrueba->itemData(indice).toInt();
    const int cid = columna("test_id");
    double a = 0, b = m_t.isEmpty() ? 0 : m_t.last();
    if (id > 0 && cid >= 0) {
        a = 1e18;
        b = -1e18;
        for (int i = 0; i < m_t.size(); ++i)
            if (int(m_cols[cid][i]) == id) {
                a = std::min(a, m_t[i]);
                b = std::max(b, m_t[i]);
            }
    }
    m_spnDesde->blockSignals(true);
    m_spnDesde->setValue(a);
    m_spnDesde->blockSignals(false);
    m_spnHasta->setValue(b);   // redibuja
    redibujar();
    analizar();
}

void LogWidget::rangoFilas(int &desde, int &hasta) const
{
    const double a = m_spnDesde->value(), b = m_spnHasta->value();
    desde = int(std::lower_bound(m_t.begin(), m_t.end(), a) - m_t.begin());
    hasta = int(std::upper_bound(m_t.begin(), m_t.end(), b) - m_t.begin()) - 1;
}

void LogWidget::redibujar()
{
    // Colorear la lista dispara itemChanged: sin esta marca se volvería a redibujar dentro de sí misma
    const bool antes = m_cambiandoLista;
    m_cambiandoLista = true;
    struct Restaurar { bool &m; bool v; ~Restaurar() { m = v; } } restaurar{m_cambiandoLista, antes};
    m_grafica->quitarSeries();
    m_tblStats->setRowCount(0);
    if (m_t.isEmpty())
        return;
    int i0, i1;
    rangoFilas(i0, i1);
    if (i1 <= i0)
        return;
    const double t0 = m_t[i0];
    m_grafica->setDuracion(std::max(0.1, m_t[i1] - t0));

    QStringList elegidas, unidades;
    int serie = 0;
    for (int k = 0; k < m_lista->count(); ++k) {
        if (m_lista->item(k)->checkState() != Qt::Checked)
            continue;
        const QString nombre = m_lista->item(k)->text();
        const int c = columna(nombre);
        const QColor color = kColores[serie % 8];
        m_lista->item(k)->setForeground(color);
        // La referencia (…_ref) se dibuja discontinua, como en Sintonización
        const int s = m_grafica->agregarSerie(nombre, color,
                                              nombre.endsWith("_ref") ? GraficaRespuesta::Discontinua : GraficaRespuesta::Linea);
        // Con muchos puntos: por cada grupo, el mínimo y el máximo (no se pierden los picos)
        const int n = i1 - i0 + 1, grupo = std::max(1, n / 2000);
        QVector<QPointF> pts;
        double mn = 1e300, mx = -1e300, suma = 0;
        int cuenta = 0;
        for (int i = i0; i <= i1; i += grupo) {
            int jmin = -1, jmax = -1;
            for (int j = i; j < std::min(i + grupo, i1 + 1); ++j) {
                const double v = m_cols[c][j];
                if (!std::isfinite(v))
                    continue;
                if (jmin < 0 || v < m_cols[c][jmin]) jmin = j;
                if (jmax < 0 || v > m_cols[c][jmax]) jmax = j;
                mn = std::min(mn, v);
                mx = std::max(mx, v);
                suma += v;
                ++cuenta;
            }
            if (jmin < 0)
                continue;
            const int a = std::min(jmin, jmax), b = std::max(jmin, jmax);
            pts << QPointF(m_t[a] - t0, m_cols[c][a]);
            if (b != a)
                pts << QPointF(m_t[b] - t0, m_cols[c][b]);
        }
        m_grafica->setDatos(s, pts);
        const int fila = m_tblStats->rowCount();
        m_tblStats->insertRow(fila);
        auto *celda = new QTableWidgetItem(nombre);
        celda->setForeground(color);
        m_tblStats->setItem(fila, 0, celda);
        m_tblStats->setItem(fila, 1, new QTableWidgetItem(cuenta ? num(mn) : "—"));
        m_tblStats->setItem(fila, 2, new QTableWidgetItem(cuenta ? num(mx) : "—"));
        m_tblStats->setItem(fila, 3, new QTableWidgetItem(cuenta ? num(suma / cuenta) : "—"));
        elegidas << nombre;
        ++serie;
    }
    for (int k = 0; k < m_lista->count(); ++k)
        if (m_lista->item(k)->checkState() != Qt::Checked)
            m_lista->item(k)->setData(Qt::ForegroundRole, QVariant());
    // Trayectoria del tramo (vista superior)
    const ReporteLog::Trayectoria tr = ReporteLog::trayectoria(m_tabla, m_formatoUsado, i0, i1);
    m_tray->setWaypoints(m_tabla.waypoints);
    m_grafica->setMarcas(ReporteLog::marcas(m_tabla, i0, i1));
    m_tray->setDatos(tr.lat, tr.lon, tr.colLat.isEmpty() ? QString()
                                                         : QString("Trayectoria del tramo · %1 / %2").arg(tr.colLat, tr.colLon));
    m_grafica->setTitulo(elegidas.isEmpty() ? QString("Marca variables a la izquierda") : elegidas.join(" · "),
                         QString("t desde %1 s").arg(t0, 0, 'f', 2));
}

void LogWidget::analizar()
{
    const int cr = columna(m_cmbRef->currentText()), cy = columna(m_cmbMedida->currentText());
    if (cr < 0 || cy < 0 || cr == cy) {
        m_lblAnalisis->setText("Elige una referencia y su medida (dos variables distintas).");
        return;
    }
    int i0, i1;
    rangoFilas(i0, i1);
    if (i1 - i0 < 5) {
        m_lblAnalisis->setText("El tramo tiene muy pocas muestras.");
        return;
    }
    const bool angulo = m_nombres[cr].startsWith("psi");   // rumbo: error envuelto a ±180°
    auto error = [&](int i) {
        const double e = m_cols[cr][i] - m_cols[cy][i];
        return angulo ? envolver180(e) : e;
    };

    // Índices de error en todo el tramo
    double iae = 0, sumaE2 = 0, maxE = 0;
    int cuenta = 0;
    for (int i = i0 + 1; i <= i1; ++i) {
        const double e = error(i), dt = m_t[i] - m_t[i - 1];
        if (!std::isfinite(e))
            continue;
        iae += std::fabs(e) * dt;
        sumaE2 += e * e;
        maxE = std::max(maxE, std::fabs(e));
        ++cuenta;
    }
    const double rms = cuenta ? std::sqrt(sumaE2 / cuenta) : NAN;

    // Escalón: el mayor salto de la referencia entre dos muestras
    int k = -1;
    double salto = 0;
    for (int i = i0 + 1; i <= i1; ++i) {
        double d = m_cols[cr][i] - m_cols[cr][i - 1];
        if (angulo)
            d = envolver180(d);
        if (std::isfinite(d) && std::fabs(d) > std::fabs(salto)) {
            salto = d;
            k = i;
        }
    }
    QString html = QString("<b>Error en el tramo</b> · IAE %1 · RMS %2 · máximo %3")
                       .arg(num(iae)).arg(num(rms)).arg(num(maxE));
    double rangoRef = 0;
    {
        double a = 1e300, b = -1e300;
        for (int i = i0; i <= i1; ++i)
            if (std::isfinite(m_cols[cr][i])) {
                a = std::min(a, m_cols[cr][i]);
                b = std::max(b, m_cols[cr][i]);
            }
        rangoRef = b - a;
    }
    if (k < 0 || std::fabs(salto) < 1e-9 || std::fabs(salto) < 0.3 * rangoRef) {
        html += "<br>" + Tema::span(Tema::TextoSec,
                                    "Sin escalón claro en la referencia: elige un tramo (o una prueba) que empiece justo "
                                    "antes de un escalón para medir sobreimpulso y tiempos.");
        m_lblAnalisis->setText(html);
        return;
    }

    // Ventana de la respuesta: desde el escalón hasta el siguiente cambio de la referencia
    const double r1 = m_cols[cr][k], y0 = m_cols[cy][k - 1], tk = m_t[k];
    int fin = i1;
    for (int i = k + 1; i <= i1; ++i) {
        double d = m_cols[cr][i] - r1;
        if (angulo)
            d = envolver180(d);
        if (std::fabs(d) > 0.05 * std::fabs(salto)) {
            fin = i - 1;
            break;
        }
    }
    const double delta = angulo ? envolver180(r1 - y0) : r1 - y0;   // lo que debe recorrer la medida
    const double signo = delta >= 0 ? 1.0 : -1.0;
    // Medida suavizada (media de 5 muestras): el ruido del sensor no debe contar como sobreimpulso
    auto medida = [&](int i) {
        double s = 0;
        int n = 0;
        for (int j = std::max(i0, i - 2); j <= std::min(i1, i + 2); ++j)
            if (std::isfinite(m_cols[cy][j])) {
                s += m_cols[cy][j];
                ++n;
            }
        return n ? s / n : NAN;
    };
    auto avance = [&](int i) {   // cuánto ha recorrido la medida desde y0, en el sentido del escalón
        const double d = medida(i) - y0;
        return (angulo ? envolver180(d) : d) * signo;
    };
    const double total = std::fabs(delta);
    double t10 = NAN, t90 = NAN, pico = -1e300;
    for (int i = k; i <= fin; ++i) {
        const double a = avance(i);
        if (!std::isfinite(a))
            continue;
        if (std::isnan(t10) && a >= 0.1 * total) t10 = m_t[i];
        if (std::isnan(t90) && a >= 0.9 * total) t90 = m_t[i];
        pico = std::max(pico, a);
    }
    const double sobre = total > 0 ? std::max(0.0, (pico - total) / total * 100.0) : NAN;
    // Establecimiento: la medida queda dentro de ±2 % del escalón alrededor de su valor final
    const int desdeFinal = fin - std::max(1, (fin - k) / 10);
    double sumaFinal = 0;
    int nFinal = 0;
    for (int i = desdeFinal; i <= fin; ++i)
        if (std::isfinite(avance(i))) {
            sumaFinal += avance(i);
            ++nFinal;
        }
    const double final_ = nFinal ? sumaFinal / nFinal : total;
    double tEst = NAN;
    for (int i = fin; i >= k; --i)
        if (std::fabs(final_ - avance(i)) > 0.02 * total) {
            tEst = (i < fin) ? m_t[i + 1] - tk : NAN;   // NAN: no llegó a quedarse en la banda del 2 %
            break;
        }
    // Régimen permanente: media del último 10 % de la ventana
    const int desdeRp = fin - std::max(1, (fin - k) / 10);
    double sumaRp = 0;
    int nRp = 0;
    for (int i = desdeRp; i <= fin; ++i)
        if (std::isfinite(error(i))) {
            sumaRp += error(i);
            ++nRp;
        }
    const double ess = nRp ? sumaRp / nRp : NAN;
    const bool establecio = std::isfinite(tEst);

    html += QString("<br><b>Escalón</b> en t = %1 s: %2 → %3 (Δ %4)")
                .arg(tk, 0, 'f', 2).arg(num(m_cols[cr][k - 1])).arg(num(r1)).arg(num(salto));
    html += QString("<br>Tiempo de subida (10–90 %): <b>%1 s</b> · Sobreimpulso: <b>%2 %</b> · "
                    "Establecimiento (2 %): <b>%3</b> · Error permanente: <b>%4</b>")
                .arg(std::isfinite(t90) && std::isfinite(t10) ? num(t90 - t10, 2) : QString("no llegó al 90 %"))
                .arg(num(sobre, 1))
                .arg(establecio ? num(tEst, 2) + " s" : Tema::span(Tema::Precaucion, "no se estableció en el tramo"))
                .arg(num(ess));
    // Pistas para el ajuste fino (orientativas)
    QStringList pistas;
    if (std::isfinite(sobre) && sobre > 20)
        pistas << "sobreimpulso alto: bajar Kp o subir Kd";
    if (std::isfinite(ess) && std::fabs(ess) > 0.05 * total)
        pistas << "error permanente: subir Ki";
    if (!std::isfinite(t90))
        pistas << "la medida no alcanza la referencia: revisar saturación del PWM o subir Kp";
    else if (std::isfinite(sobre) && sobre < 2 && std::isfinite(t90 - t10) && (t90 - t10) > 0.5 * (m_t[fin] - tk))
        pistas << "respuesta lenta: subir Kp";
    if (!pistas.isEmpty())
        html += "<br>" + Tema::span(Tema::Info, "Pista: " + pistas.join(" · "));
    m_lblAnalisis->setText(html);
}

void LogWidget::exportarTramo()
{
    int i0, i1;
    rangoFilas(i0, i1);
    QStringList cols;
    for (int k = 0; k < m_lista->count(); ++k)
        if (m_lista->item(k)->checkState() == Qt::Checked)
            cols << m_lista->item(k)->text();
    if (i1 < i0 || cols.isEmpty()) {
        QMessageBox::information(this, "Exportar tramo", "Marca al menos una variable y elige un tramo con datos.");
        return;
    }
    const QString sugerido = QFileInfo(m_ruta).completeBaseName()
                             + QString("_%1-%2s.csv").arg(m_spnDesde->value(), 0, 'f', 0).arg(m_spnHasta->value(), 0, 'f', 0);
    const QString ruta = QFileDialog::getSaveFileName(this, "Exportar tramo",
                                                      QFileInfo(m_ruta).absolutePath() + "/" + sugerido, "CSV (*.csv)");
    if (ruta.isEmpty())
        return;
    QSaveFile f(ruta);
    if (!f.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QMessageBox::warning(this, "Exportar tramo", f.errorString());
        return;
    }
    QTextStream out(&f);
    out << "# Tramo de " << QFileInfo(m_ruta).fileName() << " exportado por GRIFO\n";
    out << "t_s," << cols.join(',') << '\n';
    for (int i = i0; i <= i1; ++i) {
        out << QString::number(m_t[i], 'f', 3);
        for (const QString &c : cols)
            out << ',' << QString::number(m_cols[columna(c)][i], 'g', 9);
        out << '\n';
    }
    if (!f.commit())
        QMessageBox::warning(this, "Exportar tramo", f.errorString());
}

void LogWidget::cargarFormatoGuardado()
{
    const QString ruta = QSettings().value("log/formatoTramas").toString();
    if (!ruta.isEmpty() && QFileInfo::exists(ruta))
        m_formato.cargar(ruta);
    m_lblFormato->setText(m_formato.nombre.isEmpty()
                              ? QString("Tramas $GU de GRIFO: formato incluido. Otras tramas: elige su formato (si no, campos c2, c3…)")
                              : "Formato de tramas elegido: " + m_formato.nombre);
}

void LogWidget::elegirFormato()
{
    QSettings s;
    const QString ruta = QFileDialog::getOpenFileName(this, "Formato de tramas", s.value("log/carpeta").toString(),
                                                      "Formato de tramas (*.json)");
    if (ruta.isEmpty())
        return;
    FormatoTramas f;
    QString error;
    if (!f.cargar(ruta, &error)) {
        QMessageBox::warning(this, "Formato de tramas", "No se pudo leer el formato:\n" + error);
        return;
    }
    m_formato = f;
    s.setValue("log/formatoTramas", ruta);
    cargarFormatoGuardado();
    if (!m_ruta.isEmpty())
        cargar(m_ruta);   // volver a leer el log con los nombres nuevos
}

void LogWidget::generarReporte()
{
    int i0, i1;
    rangoFilas(i0, i1);
    const QString sugerido = QFileInfo(m_ruta).absolutePath() + "/Reporte_" + QFileInfo(m_ruta).completeBaseName() + ".pdf";
    const QString ruta = QFileDialog::getSaveFileName(this, "Reporte por sistemas", sugerido, "PDF (*.pdf)");
    if (ruta.isEmpty())
        return;
    QString error;
    QApplication::setOverrideCursor(Qt::WaitCursor);
    const bool ok = ReporteLog::generarPdf(ruta, m_tabla, m_formatoUsado, i0, i1, m_ruta, &error);
    QApplication::restoreOverrideCursor();
    if (!ok)
        QMessageBox::warning(this, "Reporte por sistemas", error);
    else
        QDesktopServices::openUrl(QUrl::fromLocalFile(ruta));
}

void LogWidget::exportarKml()
{
    int i0, i1;
    rangoFilas(i0, i1);
    const ReporteLog::Trayectoria tr = ReporteLog::trayectoria(m_tabla, m_formatoUsado, i0, i1);
    if (tr.lat.size() < 2) {
        QMessageBox::information(this, "Exportar KML", "El tramo no tiene posiciones válidas (latitud y longitud).");
        return;
    }
    const QString sugerido = QFileInfo(m_ruta).absolutePath() + "/" + QFileInfo(m_ruta).completeBaseName() + ".kml";
    const QString ruta = QFileDialog::getSaveFileName(this, "Exportar KML", sugerido, "KML (*.kml)");
    if (ruta.isEmpty())
        return;
    QString error;
    if (!ReporteLog::exportarKml(ruta, tr, QFileInfo(m_ruta).completeBaseName(), &error, m_tabla.waypoints))
        QMessageBox::warning(this, "Exportar KML", error);
}
