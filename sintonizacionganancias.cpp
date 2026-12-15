#include "sintonizacionganancias.h"
#include "tema.h"

#include "checklistmision.h"
#include "logindialog.h"
#include "semaforowidget.h"

#include <QAbstractSpinBox>
#include <QBoxLayout>
#include <QCheckBox>
#include <QCryptographicHash>
#include <QComboBox>
#include <QDateTime>
#include <QDoubleSpinBox>
#include <QFrame>
#include <QGroupBox>
#include <QInputDialog>
#include <QJsonDocument>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QRegularExpression>
#include <QRegularExpressionValidator>
#include <QSettings>
#include <QSpinBox>
#include <QTimer>
#include <utility>

SintonizacionGanancias::SintonizacionGanancias(const QString &vehiculo, QWidget *pestana,
                                               const QList<QGroupBox *> &gruposGanancias,
                                               const QStringList &gruposPlataforma, std::function<QString()> usuario,
                                               QObject *parent)
    : QObject(parent), m_vehiculo(vehiculo), m_pestana(pestana),
      m_gruposPlataforma(gruposPlataforma), m_usuario(std::move(usuario))
{
    // Si un grupo de ganancias no se encontró (p. ej. se renombró en Designer), GRIFO no debe
    // cerrarse: se ignora y se avisa.
    for (QGroupBox *g : gruposGanancias) {
        Q_ASSERT_X(g, "SintonizacionGanancias", "no se encontró un grupo de ganancias");
        if (g)
            m_grupos.append(g);
        else
            qWarning("SintonizacionGanancias (%s): no se encontró un grupo de ganancias", qPrintable(m_vehiculo));
    }

    // Recuperar lo guardado (la primera vez no hay nada validado → modo sintonización)
    QSettings s;
    s.beginGroup("ganancias/" + m_vehiculo);
    m_bloqueadas = s.value("bloqueadas", false).toBool();
    const QJsonDocument guardadas = QJsonDocument::fromJson(s.value("valores").toByteArray());
    m_validadas = guardadas.isObject() ? guardadas.object() : QJsonObject();   // corrupto = nunca validadas
    m_huellaPlataforma = QByteArray::fromHex(s.value("huellaPlataforma").toByteArray());
    m_plataformaId = s.value("plataformaId").toString();
    m_validadoPor = s.value("validadoPor").toString();
    m_fecha = s.value("fecha").toString();
    s.endGroup();
    if (m_validadas.isEmpty())
        m_bloqueadas = false;
    // Una versión nueva de GRIFO puede traer ganancias nuevas (p. ej. el PID de dirección del UGV):
    // las validadas ya no cubren todos los controladores → hay que volver a sintonizar y validar.
    bool faltanGanancias = false;
    if (m_bloqueadas) {
        const QJsonObject actuales = leerGanancias();
        for (auto it = actuales.begin(); it != actuales.end(); ++it)
            if (!m_validadas.contains(it.key()))
                faltanGanancias = true;
        if (faltanGanancias)
            m_bloqueadas = false;
        else
            escribirGanancias(m_validadas);   // al abrir GRIFO, las ganancias son las validadas
    }

    // Vigilar TODAS las casillas de los grupos: si están bloqueadas, cualquier cambio se deshace
    for (QGroupBox *g : m_grupos) {
        for (QDoubleSpinBox *c : g->findChildren<QDoubleSpinBox *>())
            connect(c, &QDoubleSpinBox::valueChanged, this, &SintonizacionGanancias::revisarCambio);
        for (QSpinBox *c : g->findChildren<QSpinBox *>())
            connect(c, &QSpinBox::valueChanged, this, &SintonizacionGanancias::revisarCambio);
        for (QCheckBox *c : g->findChildren<QCheckBox *>())
            connect(c, &QCheckBox::toggled, this, &SintonizacionGanancias::revisarCambio);
        for (QComboBox *c : g->findChildren<QComboBox *>())
            connect(c, &QComboBox::currentIndexChanged, this, &SintonizacionGanancias::revisarCambio);
    }

    // Vigilar también la PLATAFORMA (masa, hélices, geometría...): si cambia, las ganancias validadas
    // dejan de valer y el panel tiene que decirlo enseguida (no solo el Checklist)
    for (const QString &nombre : m_gruposPlataforma) {
        QGroupBox *g = m_pestana->findChild<QGroupBox *>(nombre);
        if (!g) {
            qWarning("SintonizacionGanancias: no se encontró el grupo de plataforma %s", qPrintable(nombre));
            continue;
        }
        for (QDoubleSpinBox *c : g->findChildren<QDoubleSpinBox *>())
            connect(c, &QDoubleSpinBox::valueChanged, this, &SintonizacionGanancias::plataformaCambiada);
        for (QSpinBox *c : g->findChildren<QSpinBox *>())
            connect(c, &QSpinBox::valueChanged, this, &SintonizacionGanancias::plataformaCambiada);
        for (QCheckBox *c : g->findChildren<QCheckBox *>())
            connect(c, &QCheckBox::toggled, this, &SintonizacionGanancias::plataformaCambiada);
        for (QComboBox *c : g->findChildren<QComboBox *>())
            connect(c, &QComboBox::currentIndexChanged, this, &SintonizacionGanancias::plataformaCambiada);
    }

    m_panel = crearPanel();
    if (faltanGanancias) {
        guardar();
        anotar("Se desbloquearon las ganancias: esta versión de GRIFO añade controladores que no estaban validados");
    }

    aplicarBloqueo();
    refrescarPanel();
}

QWidget *SintonizacionGanancias::crearPanel()
{
    auto *panel = new QFrame;   // sin padre: quien lo use lo coloca en su pestaña
    panel->setFrameShape(QFrame::StyledPanel);
    // Una sola línea: semáforo · estado · detalle (gris) · botón
    auto *capa = new QHBoxLayout(panel);
    capa->setContentsMargins(8, 3, 8, 3);
    m_led = new SemaforoWidget(16, panel);
    m_lblEstado = new QLabel(panel);
    m_lblDetalle = new QLabel(panel);
    m_lblDetalle->setStyleSheet("color: " + Tema::hex(Tema::TextoSec));
    m_lblDetalle->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Preferred);   // se recorta si no cabe
    m_btnAccion = new QPushButton(panel);
    capa->addWidget(m_led, 0, Qt::AlignVCenter);
    capa->addWidget(m_lblEstado);
    capa->addWidget(m_lblDetalle, 1);
    capa->addWidget(m_btnAccion, 0, Qt::AlignVCenter);

    connect(m_btnAccion, &QPushButton::clicked, this, [this] {
        if (m_bloqueadas) entrarModoSintonizacion();
        else              validarYBloquear();
    });
    return panel;
}

QJsonObject SintonizacionGanancias::leerGanancias() const
{
    QJsonObject v;
    for (const QGroupBox *g : m_grupos) {
        for (const QDoubleSpinBox *c : g->findChildren<QDoubleSpinBox *>())
            v[c->objectName()] = c->value();
        for (const QSpinBox *c : g->findChildren<QSpinBox *>())
            v[c->objectName()] = c->value();
        for (const QCheckBox *c : g->findChildren<QCheckBox *>())
            v[c->objectName()] = c->isChecked();
        for (const QComboBox *c : g->findChildren<QComboBox *>())
            v[c->objectName()] = c->currentIndex();
    }
    return v;
}

void SintonizacionGanancias::escribirGanancias(const QJsonObject &valores)
{
    for (QGroupBox *g : m_grupos) {
        for (QDoubleSpinBox *c : g->findChildren<QDoubleSpinBox *>())
            if (valores.contains(c->objectName())) c->setValue(valores[c->objectName()].toDouble());
        for (QSpinBox *c : g->findChildren<QSpinBox *>())
            if (valores.contains(c->objectName())) c->setValue(valores[c->objectName()].toInt());
        for (QCheckBox *c : g->findChildren<QCheckBox *>())
            if (valores.contains(c->objectName())) c->setChecked(valores[c->objectName()].toBool());
        for (QComboBox *c : g->findChildren<QComboBox *>())
            if (valores.contains(c->objectName())) c->setCurrentIndex(valores[c->objectName()].toInt());
    }
}

QByteArray SintonizacionGanancias::huellaPlataforma() const
{
    if (m_huellaPlataformaSucia) {
        m_huellaPlataformaActual = ChecklistMision::huellaDeGrupos(m_pestana, m_gruposPlataforma);
        m_huellaPlataformaSucia = false;
    }
    return m_huellaPlataformaActual;
}

void SintonizacionGanancias::plataformaCambiada()
{
    m_huellaPlataformaSucia = true;
    refrescarPanel();   // actualiza el semáforo del panel y avisa al Checklist (cambiado)
}

bool SintonizacionGanancias::validas(QString *detalle) const
{
    QString d;
    bool ok = false;
    if (m_validadas.isEmpty())
        d = "Nunca validadas: termina la sintonización y pulsa «Validar y bloquear»";
    else if (!m_bloqueadas)
        d = "Modo sintonización activo: las ganancias se pueden modificar";
    else if (huellaPlataforma() != m_huellaPlataforma)
        d = "La plataforma cambió desde la validación (masa, hélices, geometría…): vuelve a sintonizar";
    else {
        ok = true;
        d = QString("Bloqueadas · %1 · validadas por %2 el %3").arg(m_plataformaId, m_validadoPor, m_fecha);
    }
    if (detalle)
        *detalle = d;
    return ok;
}

void SintonizacionGanancias::aplicarBloqueo()
{
    // Solo lectura (se ven bien y se pueden copiar) en vez de deshabilitadas (grises)
    for (QGroupBox *g : m_grupos) {
        for (QAbstractSpinBox *c : g->findChildren<QAbstractSpinBox *>()) {
            c->setReadOnly(m_bloqueadas);
            c->setButtonSymbols(m_bloqueadas ? QAbstractSpinBox::NoButtons : QAbstractSpinBox::UpDownArrows);
        }
        for (QCheckBox *c : g->findChildren<QCheckBox *>())
            c->setEnabled(!m_bloqueadas);
        for (QComboBox *c : g->findChildren<QComboBox *>())
            c->setEnabled(!m_bloqueadas);
        // Bloqueadas: solo un borde verde (estado validado), sin cambiar el fondo, para que los
        // valores se lean igual de bien en el tema oscuro y en el claro.
        g->setStyleSheet(m_bloqueadas ? QString("QGroupBox { border: 1px solid %1; } QComboBox:disabled, QCheckBox:disabled { color: %2; }").arg(Tema::hex(Tema::Ok), Tema::hex(Tema::Texto)) : QString());
    }
}

void SintonizacionGanancias::refrescarPanel()
{
    QString detalle;
    const bool ok = validas(&detalle);
    m_led->setVerde(ok);
    if (m_bloqueadas) {
        m_lblEstado->setText(QString("<b>🔒 Ganancias bloqueadas</b> · plataforma <b>%1</b>").arg(m_plataformaId));
        m_btnAccion->setText("Modo sintonización…");
    } else {
        m_lblEstado->setText("<b style='color:" + Tema::hex(Tema::Error) + "'>🔓 MODO SINTONIZACIÓN</b> · las ganancias se pueden modificar");
        m_btnAccion->setText("Validar y bloquear…");
    }
    m_lblDetalle->setText("· " + detalle);
    m_lblDetalle->setToolTip(detalle);
    emit cambiado();
}

void SintonizacionGanancias::revisarCambio()
{
    if (!m_bloqueadas) {
        refrescarPanel();
        return;
    }
    // Se espera a que termine lo que esté cambiando (p. ej. cargar un archivo entero)
    // y luego se deshace todo de una vez, con un solo aviso.
    if (m_revisionPendiente)
        return;
    m_revisionPendiente = true;
    QTimer::singleShot(0, this, [this] {
        m_revisionPendiente = false;
        if (leerGanancias() != m_validadas) {
            escribirGanancias(m_validadas);
            emit evento("Ganancias bloqueadas: se descartó un cambio y se conservan las validadas");
            if (m_panel->isVisible())
                QMessageBox::information(m_panel, "Ganancias bloqueadas",
                                         "Las ganancias de " + m_vehiculo + " están validadas y bloqueadas.\n"
                                         "Se conservan los valores validados.\n\n"
                                         "Para cambiarlas, entra en «Modo sintonización».");
        }
    });
}

void SintonizacionGanancias::entrarModoSintonizacion()
{
    const bool aereo = m_vehiculo == "Quadcopter";
    const QString aviso = aereo
        ? "Vas a DESBLOQUEAR las ganancias del cuadricóptero.\n\n"
          "Unas ganancias mal ajustadas pueden hacer que el dron oscile o se estrelle.\n"
          "Sintoniza solo con el dron sujeto en un banco de pruebas o con un piloto de seguridad "
          "listo para tomar el control.\n\nMientras estés en modo sintonización NO se podrá iniciar una misión automática."
        : "Vas a DESBLOQUEAR las ganancias del UGV.\n\n"
          "Sintoniza con el vehículo en una zona despejada o con las ruedas en el aire, y con el piloto de seguridad "
          "listo.\n\nMientras estés en modo sintonización NO se podrá iniciar una misión automática.";
    if (QMessageBox::warning(m_panel, "Modo sintonización", aviso, QMessageBox::Ok | QMessageBox::Cancel,
                             QMessageBox::Cancel) != QMessageBox::Ok)
        return;

    // Segunda barrera: la contraseña del usuario que tiene la sesión abierta
    const QString usuario = m_usuario ? m_usuario() : QString();
    bool aceptado = false;
    const QString clave = QInputDialog::getText(m_panel, "Confirmar identidad",
                                                "Contraseña de " + usuario + ":", QLineEdit::Password, {}, &aceptado);
    if (!aceptado)
        return;
    if (!LoginDialog::verificar(usuario, clave)) {
        QMessageBox::critical(m_panel, "Modo sintonización", "Contraseña incorrecta. Las ganancias siguen bloqueadas.");
        anotar("Intento fallido de desbloqueo por " + usuario);
        return;
    }

    m_bloqueadas = false;
    guardar();
    aplicarBloqueo();
    anotar("Modo sintonización abierto por " + usuario);
    emit evento("🔓 " + m_vehiculo + ": modo sintonización abierto por " + usuario);
    refrescarPanel();
}

bool SintonizacionGanancias::identificadorValido(const QString &id)
{
    static const QRegularExpression formato("^[A-Za-z0-9_-]{1,16}$");
    return formato.match(id).hasMatch();
}

bool SintonizacionGanancias::sanearIdentificador()
{
    if (m_plataformaId.isEmpty())
        return false;
    // Comprobar si es una contraseña cuesta (PBKDF2 por cada usuario): se hace UNA vez por
    // identificador y se recuerda la huella del identificador ya revisado (nunca el texto en claro).
    const QString claveRevisado = "ganancias/" + m_vehiculo + "/idRevisado";
    const QByteArray huellaId = QCryptographicHash::hash(m_plataformaId.toUtf8(), QCryptographicHash::Sha256).toHex();
    if (identificadorValido(m_plataformaId) && QSettings().value(claveRevisado).toByteArray() == huellaId)
        return false;   // ya se revisó antes y era un nombre normal
    if (identificadorValido(m_plataformaId) && !LoginDialog::esContrasenaDeAlgunUsuario(m_plataformaId)) {
        QSettings().setValue(claveRevisado, huellaId);
        return false;   // es un nombre normal
    }

    // Borrarlo de los ajustes y de cada línea del historial donde aparezca
    const QString viejo = m_plataformaId;
    QSettings s;
    const QString clave = "ganancias/" + m_vehiculo + "/historial";
    QStringList h = s.value(clave).toStringList();
    for (QString &linea : h)
        linea.replace(viejo, "[identificador borrado]");
    s.setValue(clave, h);
    m_plataformaId = "SIN-NOMBRE";
    guardar();
    anotar("Se borró un identificador de plataforma no válido (podía ser una contraseña)");
    emit evento(m_vehiculo + ": se borró un identificador de plataforma no válido. Vuelve a validar con un nombre como GRIFO-Q1");
    refrescarPanel();
    return true;
}

void SintonizacionGanancias::validarYBloquear()
{
    const QString ejemplo = m_vehiculo == "Quadcopter" ? "GRIFO-Q1" : "GRIFO-UGV1";
    QInputDialog d(m_panel);
    d.setWindowTitle("Validar y bloquear ganancias");
    d.setLabelText("Las ganancias actuales quedarán BLOQUEADAS para esta plataforma.\n\n"
                   "Escribe el NOMBRE de la plataforma (no es una contraseña: se muestra en pantalla).\n"
                   "Solo letras, números, - y _ (máximo 16), por ejemplo " + ejemplo + ".");
    d.setInputMode(QInputDialog::TextInput);
    d.setTextEchoMode(QLineEdit::Normal);
    // Solo se ofrece el nombre anterior si tiene formato de nombre
    d.setTextValue(identificadorValido(m_plataformaId) && m_plataformaId != "SIN-NOMBRE" ? m_plataformaId : QString());
    if (auto *campo = d.findChild<QLineEdit *>()) {
        campo->setPlaceholderText(ejemplo);
        campo->setMaxLength(16);
        campo->setValidator(new QRegularExpressionValidator(QRegularExpression("[A-Za-z0-9_-]{0,16}"), campo));
    }
    if (d.exec() != QDialog::Accepted)
        return;
    const QString id = d.textValue().trimmed();
    if (!identificadorValido(id)) {
        QMessageBox::warning(m_panel, "Validar ganancias", "Escribe un nombre de plataforma, por ejemplo " + ejemplo + ".");
        return;
    }
    // Última barrera: nunca guardar (ni mostrar) una contraseña como nombre
    if (LoginDialog::esContrasenaDeAlgunUsuario(id)) {
        QMessageBox::critical(m_panel, "Validar ganancias",
                              "Eso es una contraseña de GRIFO, no el nombre de la plataforma.\n"
                              "No se guardó nada. Escribe un nombre como " + ejemplo + ".");
        return;
    }

    m_validadas = leerGanancias();
    m_huellaPlataforma = huellaPlataforma();
    m_plataformaId = id;
    QSettings().setValue("ganancias/" + m_vehiculo + "/idRevisado",
                         QCryptographicHash::hash(id.toUtf8(), QCryptographicHash::Sha256).toHex());
    m_validadoPor = m_usuario ? m_usuario() : QString();
    m_fecha = QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm");
    m_bloqueadas = true;
    guardar();
    aplicarBloqueo();
    anotar(QString("Ganancias validadas y bloqueadas para %1 por %2").arg(id, m_validadoPor));
    emit evento(QString("🔒 %1: ganancias validadas y bloqueadas para %2").arg(m_vehiculo, id));
    refrescarPanel();
}

void SintonizacionGanancias::guardar() const
{
    QSettings s;
    s.beginGroup("ganancias/" + m_vehiculo);
    s.setValue("bloqueadas", m_bloqueadas);
    s.setValue("valores", QJsonDocument(m_validadas).toJson(QJsonDocument::Compact));
    s.setValue("huellaPlataforma", m_huellaPlataforma.toHex());
    s.setValue("plataformaId", m_plataformaId);
    s.setValue("validadoPor", m_validadoPor);
    s.setValue("fecha", m_fecha);
    s.endGroup();
}

void SintonizacionGanancias::anotar(const QString &texto)
{
    QSettings s;
    const QString clave = "ganancias/" + m_vehiculo + "/historial";
    QStringList h = s.value(clave).toStringList();
    h.prepend(QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss  ") + texto);
    while (h.size() > 100)
        h.removeLast();
    s.setValue(clave, h);
}

QStringList SintonizacionGanancias::historial() const
{
    return QSettings().value("ganancias/" + m_vehiculo + "/historial").toStringList();
}
