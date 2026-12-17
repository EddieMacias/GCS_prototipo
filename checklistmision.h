#ifndef CHECKLISTMISION_H
#define CHECKLISTMISION_H

#include <QByteArray>
#include <QDateTime>
#include <QElapsedTimer>
#include <QObject>
#include <QStringList>
#include <QVector>
#include <QtNumeric>
#include <functional>
#include <algorithm>

class QWidget;
class SaludSistema;

// Checklist ANTES de iniciar una misión en automático: verificaciones que hace el sistema.
//
// "¿Llegaron los datos al vehículo?" — verificación por ECO:
//   1) Cada bloque (waypoints, plataforma, ganancias, límites) se convierte en una lista de
//      ELEMENTOS con sus valores tal como viajan por el enlace (lat/lon en 1e-7°, resto float32).
//   2) GRIFO envía cada elemento y el vehículo lo devuelve tal como lo guardó (eco).
//   3) GRIFO compara cada eco con lo que envió, campo por campo. Si TODOS son iguales, el
//      bloque queda confirmado; si uno difiere, el bloque se rechaza y se dice qué campo falló.
// Además, del bloque confirmado se guarda una HUELLA (SHA-1): si después cambias algo en
// pantalla, la huella actual ya no coincide y el punto vuelve a rojo.
class ChecklistMision : public QObject
{
    Q_OBJECT

public:
    // Bloques que se envían al vehículo (cada uno se confirma por separado)
    enum Envio { EnvWaypoints, EnvPlataforma, EnvGanancias, EnvSeguridad, NumEnvios };

    // Puntos del checklist. Waypoints..Seguridad coinciden con los envíos.
    enum Punto { Sensores, Home, Waypoints, Plataforma, Ganancias, Seguridad, GananciasBloqueadas, Gps, Origen, Bateria, NumPuntos };

    // Un dato enviado al vehículo (y su eco). Los valores ya van CUANTIZADOS como en el enlace,
    // así la comparación puede ser exacta: lo que vuelve debe ser idéntico a lo que se fue.
    struct Elemento {
        QString id;               // "WP0" (Home), "WP1"... o el nombre del parámetro (≤16 letras, param_id)
        QVector<double> valores;  // waypoint: lat·1e7, lon·1e7, altura; parámetro: un solo valor float32
    };
    static QString nombreCampo(int envio, int campo);   // "lat", "lon", "alt" o "valor"
    // Cuantización igual que en MAVLink
    static double comoEntero1e7(double grados) { return double(qRound64(grados * 1e7)); }
    static double comoFloat32(double x) { return double(float(x)); }
    // Elementos de todas las casillas de unos grupos de una pestaña (un parámetro por casilla)
    static QVector<Elemento> elementosDeGrupos(const QWidget *pestana, const QStringList &grupos);
    static QString idParametro(const QString &objectName);   // spnRateRollKp → RATEROLLKP

    struct Estado {
        QString titulo;
        bool ok = false;
        QString detalle;   // por qué está en rojo, o el resumen si está en verde
    };

    // Lo que el checklist necesita saber del resto del programa (lo da MainWindow)
    struct Proveedores {
        std::function<QVector<Elemento>()> elementosMision;      // Home (WP0) + waypoints
        std::function<int()> numWaypoints;
        std::function<bool()> hayHome;
        std::function<QVector<Elemento>()> elementosPlataforma;  // geometría, motores, servo...
        std::function<QVector<Elemento>()> elementosGanancias;   // PID
        std::function<QVector<Elemento>()> elementosSeguridad;   // navegación, límites, failsafe
        std::function<bool(QString *detalle)> gananciasBloqueadas;   // modo sintonización cerrado
    };

    ChecklistMision(SaludSistema *salud, QObject *parent = nullptr);
    void setProveedores(const Proveedores &p) { m_prov = p; evaluar(); }

    const Estado &estado(int punto) const { return m_estados[std::clamp(punto, 0, NumPuntos - 1)]; }
    bool todoOk() const;
    bool enviando(int envio) const { return envio >= 0 && envio < NumEnvios && m_envios[envio].espera.isValid(); }
    static QString nombreEnvio(int envio);

    // --- Posicionamiento GNSS: DOS receptores en el vehículo -------------------------------
    //   GPS1 = u-blox M9N        → GPS_RAW_INT   (siempre)
    //   GPS2 = u-blox ZED-F9P    → GPS2_RAW      (opcional, RTK con la base)
    // fix_type: 0-1 sin fix · 2 = 2D · 3 = GPS 3D · 4 = DGPS (SBAS) · 5 = RTK float · 6 = RTK fixed
    enum Receptor { Gps1 = 0, Gps2 = 1 };
    int tipoFix(int receptor) const { return m_gnss[receptor == Gps2 ? Gps2 : Gps1].fix; }
    int satelites(int receptor) const { return m_gnss[receptor == Gps2 ? Gps2 : Gps1].satelites; }
    bool gpsReciente(int receptor) const;
    bool gps2Instalado() const;                   // según System Health (campo present)
    bool receptorEnFalla(int receptor) const;     // System Health lo marca en rojo (sin tramas)
    static QString nombreModoGnss(int tipoFix);   // "GPS 3D", "RTK fixed"...
    static QString colorModoGnss(int tipoFix);    // color para mostrarlo
    QString resumenGnssHtml(int receptor) const;  // "GPS1 · M9N ● GPS 3D · 14 sat · ±2.0 m"
    QString resumenFuenteHtml() const;            // "En uso: GPS2 (F9P) · diferencia 0.42 m"
    QString resumenGnssCompletoHtml(const QString &separador = "<br>") const;   // las tres líneas
    bool exigirRtkFixed() const { return m_exigirRtk; }
    void setExigirRtkFixed(bool exigir);          // reservado: cuando haya base RTK

    // Origen WP0 de la tierra plana (GPS_GLOBAL_ORIGIN, ICD 4.2b): lo fija el vehículo con su
    // primera posición GPS válida y lo repite cada 5 s. Vale si llegó en los últimos 15 s.
    bool hayOrigen() const;
    double origenLat() const { return m_origenLat; }
    double origenLon() const { return m_origenLon; }
    double origenAlt() const { return m_origenAlt; }

    // Batería del vehículo (SYS_STATUS): último voltaje y si es reciente
    double voltios() const { return m_voltios; }
    bool bateriaReciente() const;

    int minSatelites() const { return m_minSatelites; }
    double minVoltaje() const { return m_minVoltaje; }
    void setMinSatelites(int n);
    void setMinVoltaje(double v);

    // Huella de todas las casillas (spin, check, combo) dentro de un widget, por objectName
    static QByteArray huellaDeFormulario(const QWidget *formulario);
    // Huella de varios grupos de una pestaña (por el objectName de cada QGroupBox)
    static QByteArray huellaDeGrupos(const QWidget *pestana, const QStringList &grupos);

public slots:
    void solicitarEnvio(int envio);
    void solicitarEnvioMision() { solicitarEnvio(EnvWaypoints); }
    void solicitarEnvioParametros();   // plataforma + ganancias + seguridad
    // Eco del vehículo (lo llamará la capa MAVLink; ahora el simulador):
    //   parámetros → PARAM_VALUE que responde a cada PARAM_SET;  waypoints → el MISSION_ITEM_INT devuelto
    void ecoRecibido(int envio, const Elemento &eco);
    // GPS_RAW_INT (receptor Gps1) o GPS2_RAW (Gps2): fix_type, satellites_visible, lat/lon,
    // h_acc (incertidumbre, en m) y, para el F9P, dgps_age (edad de la corrección RTK, en s)
    void gpsRecibido(int receptor, int tipoFix, int satelites, double lat = qQNaN(), double lon = qQNaN(),
                     double incertidumbreM = qQNaN(), double edadCorreccionS = qQNaN());
    // GRIFO_GNSS_SELECT: qué receptor usa la navegación (GRIFO_GNSS_SOURCE: 0 ninguno, 1 GPS1, 2 GPS2)
    // y la diferencia entre las dos posiciones (en m; NaN = no disponible)
    void gnssSelectRecibido(int fuente, double diferenciaM);
    void bateriaRecibida(double voltios);           // SYS_STATUS (voltage_battery)
    void origenRecibido(double lat, double lon, double altM);   // GPS_GLOBAL_ORIGIN (WP0)
    void olvidarOrigen();                           // p. ej. el vehículo se reinició
    void olvidarEnvios();                           // p. ej. al cambiar de vehículo
    void evaluar();
    // Algo que se envía al vehículo cambió (misión, plataforma, ganancias, límites): la próxima
    // evaluación recalcula las huellas. Así no se recalculan 5 veces por segundo sin motivo.
    void marcarDatosCambiados() { m_huellasSucias = true; }

signals:
    void envioSolicitado(int envio, const QVector<ChecklistMision::Elemento> &elementos);
    void evento(const QString &texto);   // para el registro de la pestaña
    void cambiado();

private:
    struct EstadoEnvio {
        QVector<Elemento> enviados;       // lo que se envió (para comparar los ecos)
        QVector<bool> ecoOk;              // ecos ya recibidos e iguales
        QByteArray confirmada;            // huella del bloque confirmado
        QElapsedTimer espera;             // válido mientras esperamos ecos
        bool fallo = false;               // el último envío no se confirmó
        QString motivoFallo;
        QDateTime hora;
    };
    QVector<Elemento> elementosActuales(int envio) const;
    static QByteArray huellaDe(const QVector<Elemento> &elementos);
    void fallar(int envio, const QString &motivo);

    SaludSistema *m_salud;
    Proveedores m_prov;
    QVector<Estado> m_estados;
    QVector<EstadoEnvio> m_envios;

    struct Gnss {
        int fix = 0, satelites = 0;
        double lat = qQNaN(), lon = qQNaN(), incertidumbreM = qQNaN(), edadCorreccionS = qQNaN();
        QElapsedTimer ultimo;
    };
    Gnss m_gnss[2];
    int m_fuenteGnss = -1;            // -1 = aún no llega GRIFO_GNSS_SELECT
    double m_diferenciaGnssM = qQNaN();
    QElapsedTimer m_ultimoSelect;
    double m_origenLat = qQNaN(), m_origenLon = qQNaN(), m_origenAlt = qQNaN();
    QElapsedTimer m_ultimoOrigen;
    double m_voltios = 0.0;
    QElapsedTimer m_ultimaBateria;   // la telemetría también caduca

    QByteArray m_huellaActual[NumEnvios];   // caché de las huellas de lo que hay en pantalla
    bool m_huellasSucias = true;
    int m_minSatelites = 6;
    bool m_exigirRtk = false;
    double m_minVoltaje = 11.1;
};

#endif // CHECKLISTMISION_H
