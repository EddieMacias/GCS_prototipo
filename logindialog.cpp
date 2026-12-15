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
constexpr int kAncho = 1100;

QByteArray derivar(const QString &contrasena, const QByteArray &sal, int iteraciones)
{
    return QPasswordDigestor::deriveKeyPbkdf2(QCryptographicHash::Sha256, contrasena.toUtf8(), sal, iteraciones, 32);
}

// Dónde va la tarjeta del formulario (en coordenadas de la imagen original): en el cielo, a la derecha,
// debajo del dron y encima de la base del fondo
const QRectF kCajaOriginal(1105, 272, 440, 480);
const QSizeF kTamOriginal(1586, 992);

// La imagen de presentación (GRIFO, el grifo, el UGV y el dron) con la versión arriba a la derecha
QPixmap crearPresentacion()
{
    const QPixmap foto(":/imagenes/login_grifo.jpg");
    const qreal dpr = QGuiApplication::primaryScreen()->devicePixelRatio();   // pantallas Retina
    QPixmap lienzo = foto.scaledToWidth(int(kAncho * dpr), Qt::SmoothTransformation);
    lienzo.setDevicePixelRatio(dpr);
    const QSizeF tam = lienzo.deviceIndependentSize();

    QPainter p(&lienzo);
    p.setRenderHint(QPainter::Antialiasing);
    QFont fuente = p.font();
    fuente.setPixelSize(12);
    p.setFont(fuente);
    p.setPen(QColor(155, 170, 181));
    p.drawText(QRectF(0, 10, tam.width() - 16, 20), Qt::AlignRight, "Estación de control · v0.20.1");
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
    // Paleta del tema oscuro: campos oscuros, foco y botón principal en cian
    setStyleSheet("QLabel { color: #E6EDF2; background: transparent; }"
                  "QLineEdit { background: #222F3A; color: #E6EDF2; border: 1px solid #34434F; border-radius: 6px;"
                  " padding: 7px 10px; selection-background-color: #176A73; }"
                  "QLineEdit:focus { border-color: #36B8C4; }"
                  "QPushButton#btnIngresar { background: #36B8C4; color: #0B1418; border: none; border-radius: 6px;"
                  " padding: 9px 14px; font-weight: bold; font-size: 15px; }"
                  "QPushButton#btnIngresar:hover { background: #4FCAD5; }"
                  "QPushButton#btnIngresar:disabled { background: #2C5458; color: #8AA3A8; }"
                  "QPushButton#btnSalir { background: transparent; color: #9BAAB5; border: none; padding: 4px; }"
                  "QPushButton#btnSalir:hover { color: #36B8C4; text-decoration: underline; }");

    // El formulario va justo encima del recuadro dibujado en la imagen de presentación
    const qreal f = width() / kTamOriginal.width();
    m_caja = QRectF(kCajaOriginal.topLeft() * f, kCajaOriginal.size() * f).toRect().adjusted(-4, -4, 4, 4);
    if (m_modoCrear)
        m_caja.setTop(m_caja.top() - 40);   // un campo más
    auto *panel = new QWidget(this);
    panel->setGeometry(m_caja.adjusted(22, 18, -22, -14));
    auto *col = new QVBoxLayout(panel);
    col->setContentsMargins(0, 0, 0, 0);
    col->setSpacing(6);
    m_titulo = new QLabel(m_modoCrear ? "Primer inicio" : "Iniciar sesión", panel);
    QFont ft = m_titulo->font();
    ft.setPixelSize(24);
    ft.setBold(true);
    m_titulo->setFont(ft);
    auto *subtitulo = new QLabel("Crea el usuario administrador", panel);
    subtitulo->setStyleSheet("color: #9BAAB5;");
    subtitulo->setVisible(m_modoCrear);
    m_editUsuario = new QLineEdit(panel);
    m_editUsuario->setPlaceholderText("Nombre de usuario");
    m_editContrasena = new QLineEdit(panel);
    m_editContrasena->setPlaceholderText("Contraseña");
    m_editContrasena->setEchoMode(QLineEdit::Password);   // mostrar puntos en vez de letras
    m_editConfirmar = new QLineEdit(panel);
    m_editConfirmar->setPlaceholderText("Repite la contraseña");
    m_editConfirmar->setEchoMode(QLineEdit::Password);
    m_editConfirmar->setVisible(m_modoCrear);
    m_mensaje = new QLabel(panel);
    m_mensaje->setWordWrap(true);
    m_mensaje->setStyleSheet("color: #E56B6F;");
    m_btnIngresar = new QPushButton(m_modoCrear ? "Crear y entrar" : "Ingresar", panel);
    m_btnIngresar->setObjectName("btnIngresar");
    m_btnIngresar->setDefault(true);   // Enter = Ingresar
    m_btnIngresar->setCursor(Qt::PointingHandCursor);
    auto *btnSalir = new QPushButton("Salir", panel);
    btnSalir->setObjectName("btnSalir");
    btnSalir->setCursor(Qt::PointingHandCursor);
    auto *pie = new QLabel("<span style='color:#48B881'>●</span>&nbsp; Estación de Control Terrestre", panel);
    pie->setAlignment(Qt::AlignCenter);

    col->addWidget(m_titulo);
    col->addSpacing(8);   // aquí va la raya cian (se dibuja en paintEvent)
    col->addWidget(subtitulo);
    col->addWidget(new QLabel("Usuario", panel));
    col->addWidget(m_editUsuario);
    col->addWidget(new QLabel("Contraseña", panel));
    col->addWidget(m_editContrasena);
    col->addWidget(m_editConfirmar);
    col->addWidget(m_mensaje);
    col->addStretch(1);
    col->addWidget(m_btnIngresar);
    col->addWidget(btnSalir, 0, Qt::AlignHCenter);
    col->addSpacing(4);
    col->addWidget(pie);
    m_tituloPanel = panel;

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
    // Tarjeta del formulario, semitransparente para que se vea el cielo de la imagen
    p.setRenderHint(QPainter::Antialiasing);
    p.setPen(QPen(QColor(52, 67, 79), 1));
    p.setBrush(QColor(17, 24, 32, 225));
    p.drawRoundedRect(QRectF(m_caja).adjusted(0.5, 0.5, -0.5, -0.5), 12, 12);
    // Raya cian bajo el título y separador sobre el pie
    const QRect t = m_titulo->geometry().translated(m_tituloPanel->pos());
    p.fillRect(QRectF(t.left(), t.bottom() + 5, 54, 3), QColor(0x36, 0xB8, 0xC4));
    p.fillRect(QRectF(m_caja.left() + 22, m_caja.bottom() - 40, m_caja.width() - 44, 1), QColor(52, 67, 79));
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
