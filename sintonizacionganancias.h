#ifndef SINTONIZACIONGANANCIAS_H
#define SINTONIZACIONGANANCIAS_H

#include <QByteArray>
#include <QJsonObject>
#include <QObject>
#include <QList>
#include <QStringList>
#include <functional>

class QGroupBox;
class QLabel;
class QPushButton;
class SemaforoWidget;

// Protege las ganancias de los controladores (PID) de un vehículo.
//
// Dos estados:
//   · MODO SINTONIZACIÓN: las ganancias se pueden editar (y enviar) para ajustarlas.
//   · BLOQUEADAS: el operador las VALIDÓ para una plataforma concreta. Las casillas quedan
//     de solo lectura y cualquier cambio (cargar un archivo, "valores por defecto"...) se
//     deshace. Para volver a sintonizar hay que confirmar con la contraseña del usuario.
//
// Además se guarda la huella de la PLATAFORMA (masa, hélices, geometría...) en el momento
// de validar: si después cambia, las ganancias ya no se consideran válidas.
//
// Las ganancias validadas se guardan en QSettings y se restauran al abrir GRIFO.
class SintonizacionGanancias : public QObject
{
    Q_OBJECT

public:
    // pestana: la pestaña de plataforma (de ella se vigilan los gruposPlataforma).
    // gruposGanancias: los grupos de PID (pueden estar en otra pestaña, p. ej. Sintonización).
    SintonizacionGanancias(const QString &vehiculo, QWidget *pestana, const QList<QGroupBox *> &gruposGanancias,
                           const QStringList &gruposPlataforma, std::function<QString()> usuario,
                           QObject *parent = nullptr);

    // Panel con el semáforo, el estado y el botón (Validar y bloquear / Modo sintonización).
    // Quien crea este objeto decide dónde ponerlo.
    QWidget *panel() const { return m_panel; }

    bool bloqueadas() const { return m_bloqueadas; }
    // ¿Se puede volar en automático con estas ganancias? (bloqueadas y plataforma sin cambios)
    bool validas(QString *detalle = nullptr) const;
    QStringList historial() const;
    // Revisa el identificador guardado: si es una contraseña (o no tiene formato de nombre),
    // lo borra de los ajustes y del historial. Devuelve true si tuvo que borrar algo.
    bool sanearIdentificador();
    // Identificador válido: letras, números, - y _, de 1 a 16 caracteres (cabe en platform_id de MAVLink)
    static bool identificadorValido(const QString &id);

public slots:
    void entrarModoSintonizacion();   // pide confirmación y contraseña
    void validarYBloquear();          // pide el identificador de la plataforma

signals:
    void cambiado();
    void evento(const QString &texto);

private:
    QWidget *crearPanel();
    void aplicarBloqueo();          // casillas de solo lectura o editables
    void refrescarPanel();
    void revisarCambio();           // deshace cambios si están bloqueadas
    void plataformaCambiada();      // cambió masa, hélices, geometría...: revisar si las ganancias siguen valiendo
    QJsonObject leerGanancias() const;
    void escribirGanancias(const QJsonObject &valores);
    QByteArray huellaPlataforma() const;   // con caché: solo se recalcula si la plataforma cambió
    void guardar() const;
    void anotar(const QString &texto);   // historial persistente

    QString m_vehiculo;
    QWidget *m_pestana;
    QList<QGroupBox *> m_grupos;
    QStringList m_gruposPlataforma;
    std::function<QString()> m_usuario;

    bool m_bloqueadas = false;
    QJsonObject m_validadas;          // valores de las ganancias validadas
    QByteArray m_huellaPlataforma;    // plataforma en el momento de validar
    QString m_plataformaId, m_validadoPor, m_fecha;
    bool m_revisionPendiente = false;
    mutable QByteArray m_huellaPlataformaActual;   // caché de huellaPlataforma()
    mutable bool m_huellaPlataformaSucia = true;

    QWidget *m_panel = nullptr;
    SemaforoWidget *m_led = nullptr;
    QLabel *m_lblEstado = nullptr, *m_lblDetalle = nullptr;
    QPushButton *m_btnAccion = nullptr;
};

#endif // SINTONIZACIONGANANCIAS_H
