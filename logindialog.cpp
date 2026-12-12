#include "logindialog.h"

#include <QCryptographicHash>
#include <QGuiApplication>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPainter>
#include <QPasswordDigestor>
#include <QDialogButtonBox>
#include <QFormLayout>
#include <QPushButton>
#include <QRandomGenerator>
#include <QScreen>
#include <QSettings>
#include <QVBoxLayout>

namespace {
constexpr int kIteraciones = 100000;   // PBKDF2: cuantas más, más lento de atacar por fuerza bruta
constexpr int kMaxIntentos = 5;
constexpr int kSegundosBloqueo = 30;
constexpr int kAncho = 960;

QByteArray derivar(const QString &contrasena, const QByteArray &sal, int iteraciones)
{
    return QPasswordDigestor::deriveKeyPbkdf2(QCryptographicHash::Sha256, contrasena.toUtf8(), sal, iteraciones, 32);
}

// La imagen de presentación con el nombre de GRIFO encima
QPixmap crearPresentacion()
{
    const QPixmap foto(":/imagenes/presentacion.png");
    const qreal dpr = QGuiApplication::primaryScreen()->devicePixelRatio();   // pantallas Retina
    QPixmap lienzo = foto.scaledToWidth(int(kAncho * dpr), Qt::SmoothTransformation);
    lienzo.setDevicePixelRatio(dpr);
    const QSizeF tam = lienzo.deviceIndependentSize();

    QPainter p(&lienzo);
    p.setRenderHint(QPainter::Antialiasing);
    QFont fuente("Helvetica", 1);
    fuente.setPixelSize(int(tam.height() * 0.13));
    fuente.setBold(true);
    fuente.setLetterSpacing(QFont::PercentageSpacing, 112);
    p.setFont(fuente);
    p.setPen(Qt::white);
    p.drawText(QPointF(tam.width() * 0.045, tam.height() * 0.17), "GRIFO");
    p.fillRect(QRectF(tam.width() * 0.048, tam.height() * 0.205, tam.width() * 0.17, 3), QColor(255, 110, 30));
    fuente.setPixelSize(int(tam.height() * 0.032));
    fuente.setBold(false);
    fuente.setLetterSpacing(QFont::PercentageSpacing, 100);
    p.setFont(fuente);
    p.setPen(QColor(200, 210, 220));
    p.drawText(QPointF(tam.width() * 0.048, tam.height() * 0.26), "Gestión Robótica Integrada de");
    p.drawText(QPointF(tam.width() * 0.048, tam.height() * 0.30), "Flotas Operativas tierra-aire");
    fuente.setPixelSize(int(tam.height() * 0.025));
    p.setFont(fuente);
    p.setPen(QColor(140, 150, 160));
    p.drawText(QRectF(0, tam.height() * 0.03, tam.width() * 0.97, 30), Qt::AlignRight, "Estación de control · v0.13.0");
    return lienzo;
}
}

// ---------- Usuarios ----------

bool LoginDialog::hayUsuarios()
{
    QSettings ajustes;
    ajustes.beginGroup("usuarios");
    return !ajustes.childKeys().isEmpty();
}

bool LoginDialog::crearUsuario(const QString &nombre, const QString &contrasena)
{
    if (nombre.trimmed().isEmpty() || contrasena.isEmpty())
        return false;
    QByteArray sal(16, Qt::Uninitialized);
    for (char &c : sal)
        c = char(QRandomGenerator::system()->bounded(256));   // sal aleatoria y segura
    const QString registro = QString("pbkdf2-sha256$%1$%2$%3")
                                 .arg(kIteraciones)
                                 .arg(QString::fromLatin1(sal.toBase64()))
                                 .arg(QString::fromLatin1(derivar(contrasena, sal, kIteraciones).toBase64()));
    QSettings ajustes;
    ajustes.setValue("usuarios/" + nombre.trimmed().toLower(), registro);
    // Una contraseña nueva podría coincidir con un nombre de plataforma ya revisado:
    // se olvidan esas revisiones para que GRIFO lo vuelva a comprobar
    ajustes.beginGroup("ganancias");
    for (const QString &vehiculo : ajustes.childGroups())
        ajustes.remove(vehiculo + "/idRevisado");
    ajustes.endGroup();
    return true;
}

bool LoginDialog::verificar(const QString &nombre, const QString &contrasena)
{
    QSettings ajustes;
    const QStringList partes = ajustes.value("usuarios/" + nombre.trimmed().toLower()).toString().split('$');
    if (partes.size() != 4 || partes[0] != "pbkdf2-sha256")
        return false;
    const QByteArray sal = QByteArray::fromBase64(partes[2].toLatin1());
    const QByteArray esperado = QByteArray::fromBase64(partes[3].toLatin1());
    // Un registro alterado no puede pedir 0 iteraciones (inseguro) ni 2000 millones (congela GRIFO)
    bool ok = false;
    const int iteraciones = partes[1].toInt(&ok);
    if (!ok || iteraciones < kIteraciones / 10 || iteraciones > kIteraciones * 10 || sal.isEmpty() || esperado.isEmpty())
        return false;
    return derivar(contrasena, sal, iteraciones) == esperado;
}

bool LoginDialog::esContrasenaDeAlgunUsuario(const QString &texto)
{
    if (texto.isEmpty())
        return false;
    QSettings ajustes;
    ajustes.beginGroup("usuarios");
    const QStringList nombres = ajustes.childKeys();
    ajustes.endGroup();
    for (const QString &n : nombres)
        if (verificar(n, texto))
            return true;
    return false;
}

bool LoginDialog::cambiarContrasena(QWidget *parent, const QString &usuario)
{
    QDialog d(parent);
    d.setWindowTitle("Cambiar contraseña");
    auto *forma = new QFormLayout(&d);
    auto *actual = new QLineEdit(&d);
    auto *nueva = new QLineEdit(&d);
    auto *repetir = new QLineEdit(&d);
    for (QLineEdit *e : {actual, nueva, repetir})
        e->setEchoMode(QLineEdit::Password);   // nunca se ven las letras
    auto *mensaje = new QLabel(&d);
    mensaje->setStyleSheet("color:#c62828");
    auto *botones = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, &d);
    forma->addRow(new QLabel("Usuario: <b>" + usuario.toHtmlEscaped() + "</b>", &d));
    forma->addRow("Contraseña actual:", actual);
    forma->addRow("Contraseña nueva:", nueva);
    forma->addRow("Repetir la nueva:", repetir);
    forma->addRow(mensaje);
    forma->addRow(botones);
    QObject::connect(botones, &QDialogButtonBox::rejected, &d, &QDialog::reject);
    QObject::connect(botones, &QDialogButtonBox::accepted, &d, [&] {
        if (!verificar(usuario, actual->text()))
            mensaje->setText("La contraseña actual no es correcta.");
        else if (nueva->text().length() < 6)
            mensaje->setText("La nueva contraseña debe tener al menos 6 caracteres.");
        else if (nueva->text() != repetir->text())
            mensaje->setText("Las contraseñas nuevas no coinciden.");
        else if (nueva->text() == actual->text())
            mensaje->setText("La nueva contraseña debe ser distinta de la actual.");
        else {
            crearUsuario(usuario, nueva->text());   // guarda el nuevo hash (con sal nueva)
            d.accept();
            return;
        }
        actual->clear();
    });
    return d.exec() == QDialog::Accepted;
}

// ---------- Ventana ----------

LoginDialog::LoginDialog(QWidget *parent)
    : QDialog(parent, Qt::Dialog | Qt::FramelessWindowHint)
    , m_fondo(crearPresentacion())
    , m_modoCrear(!hayUsuarios())
{
    setFixedSize(m_fondo.deviceIndependentSize().toSize());
    setStyleSheet("QLabel { color: #e6edf3; }"
                  "QLineEdit { background: rgba(255,255,255,230); color: #111; border-radius: 4px; padding: 6px; }"
                  "QPushButton { background: #ff6e1e; color: white; border: none; border-radius: 4px; padding: 7px 14px; font-weight: bold; }"
                  "QPushButton:disabled { background: #7a5a48; }"
                  "QPushButton#btnSalir { background: rgba(255,255,255,40); }");

    // Panel a la derecha, sobre la parte oscura de la imagen
    auto *panel = new QWidget(this);
    panel->setGeometry(width() - 330, height() - 300, 300, 270);
    auto *col = new QVBoxLayout(panel);
    m_titulo = new QLabel(m_modoCrear ? "<b>Primer inicio: crea el usuario administrador</b>" : "<b>Iniciar sesión</b>", panel);
    m_titulo->setWordWrap(true);
    m_editUsuario = new QLineEdit(panel);
    m_editUsuario->setPlaceholderText("Usuario");
    m_editContrasena = new QLineEdit(panel);
    m_editContrasena->setPlaceholderText("Contraseña");
    m_editContrasena->setEchoMode(QLineEdit::Password);   // mostrar puntos en vez de letras
    m_editConfirmar = new QLineEdit(panel);
    m_editConfirmar->setPlaceholderText("Repite la contraseña");
    m_editConfirmar->setEchoMode(QLineEdit::Password);
    m_editConfirmar->setVisible(m_modoCrear);
    m_mensaje = new QLabel(panel);
    m_mensaje->setWordWrap(true);
    m_mensaje->setStyleSheet("color: #ff8a80;");
    m_btnIngresar = new QPushButton(m_modoCrear ? "Crear y entrar" : "Ingresar", panel);
    m_btnIngresar->setDefault(true);   // Enter = Ingresar
    auto *btnSalir = new QPushButton("Salir", panel);
    btnSalir->setObjectName("btnSalir");

    col->addWidget(m_titulo);
    col->addWidget(m_editUsuario);
    col->addWidget(m_editContrasena);
    col->addWidget(m_editConfirmar);
    col->addWidget(m_mensaje);
    auto *fila = new QHBoxLayout;
    fila->addWidget(btnSalir);
    fila->addStretch();
    fila->addWidget(m_btnIngresar);
    col->addLayout(fila);

    connect(m_btnIngresar, &QPushButton::clicked, this, &LoginDialog::ingresar);
    connect(btnSalir, &QPushButton::clicked, this, &QDialog::reject);
    connect(&m_timerBloqueo, &QTimer::timeout, this, [this] {
        if (--m_segundosBloqueo > 0) {
            m_mensaje->setText(QString("Demasiados intentos. Espera %1 s.").arg(m_segundosBloqueo));
        } else {
            m_timerBloqueo.stop();
            m_intentosFallidos = 0;
            m_btnIngresar->setEnabled(true);
            m_mensaje->clear();
        }
    });
    m_editUsuario->setFocus();
}

void LoginDialog::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.drawPixmap(0, 0, m_fondo);
    // Fondo semitransparente detrás del formulario, para que se lea bien
    p.setRenderHint(QPainter::Antialiasing);
    p.setPen(Qt::NoPen);
    p.setBrush(QColor(0, 0, 0, 170));
    p.drawRoundedRect(QRectF(width() - 340, height() - 310, 320, 290), 10, 10);
}

void LoginDialog::ingresar()
{
    const QString nombre = m_editUsuario->text().trimmed();
    const QString contrasena = m_editContrasena->text();

    if (m_modoCrear) {
        if (nombre.isEmpty() || contrasena.length() < 6) {
            m_mensaje->setText("Escribe un usuario y una contraseña de al menos 6 caracteres.");
            return;
        }
        if (contrasena != m_editConfirmar->text()) {
            m_mensaje->setText("Las contraseñas no coinciden.");
            return;
        }
        crearUsuario(nombre, contrasena);
        m_usuario = nombre;
        accept();
        return;
    }

    if (verificar(nombre, contrasena)) {
        m_usuario = nombre;
        accept();
        return;
    }
    m_editContrasena->clear();
    if (++m_intentosFallidos >= kMaxIntentos)
        bloquearPorIntentos();
    else
        m_mensaje->setText("Usuario o contraseña incorrectos.");
}

void LoginDialog::bloquearPorIntentos()
{
    m_btnIngresar->setEnabled(false);
    m_segundosBloqueo = kSegundosBloqueo;
    m_mensaje->setText(QString("Demasiados intentos. Espera %1 s.").arg(m_segundosBloqueo));
    m_timerBloqueo.start(1000);
}
