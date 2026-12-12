#ifndef LOGINDIALOG_H
#define LOGINDIALOG_H

#include <QDialog>
#include <QPixmap>
#include <QTimer>

class QLabel;
class QLineEdit;
class QPushButton;

// Pantalla de inicio de GRIFO con inicio de sesión sobre la imagen de presentación.
// La primera vez (sin usuarios guardados) pide crear el usuario administrador.
// Las contraseñas se guardan como PBKDF2-SHA256 con sal aleatoria, nunca en texto plano.
class LoginDialog : public QDialog
{
    Q_OBJECT
public:
    explicit LoginDialog(QWidget *parent = nullptr);

    QString usuario() const { return m_usuario; }

    // Gestión de usuarios (guardados con QSettings)
    static bool hayUsuarios();
    static bool crearUsuario(const QString &nombre, const QString &contrasena);
    static bool verificar(const QString &nombre, const QString &contrasena);
    // ¿Es este texto la contraseña de ALGÚN usuario? (para no mostrar contraseñas por error)
    static bool esContrasenaDeAlgunUsuario(const QString &texto);
    // Diálogo para cambiar la contraseña del usuario (pide la actual). true si se cambió
    static bool cambiarContrasena(QWidget *parent, const QString &usuario);

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    void ingresar();
    void bloquearPorIntentos();

    QPixmap m_fondo;
    QRect m_caja;                     // recuadro del formulario
    QWidget *m_tituloPanel = nullptr;
    bool m_modoCrear = false;
    QString m_usuario;
    int m_intentosFallidos = 0;
    int m_segundosBloqueo = 0;
    QTimer m_timerBloqueo;

    QLabel *m_titulo;
    QLineEdit *m_editUsuario;
    QLineEdit *m_editContrasena;
    QLineEdit *m_editConfirmar;
    QLabel *m_mensaje;
    QPushButton *m_btnIngresar;
};

#endif // LOGINDIALOG_H
