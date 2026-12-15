#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTimer>
#include "modeloelevacion.h"
#include "puntomision.h"
#include "checklistmision.h"

class OperacionWidget;
class MapWidget;
class SaludSistema;
class SemaforoWidget;
class SintonizacionGanancias;
class SintonizacionWidget;
class SimuladorUgv;
class TelemetriaVehiculo;
class UbicacionPc;
class QPushButton;

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

    void setUsuario(const QString &usuario);   // usuario que inició sesión

    // Guardar y abrir misiones (archivo .json). Devuelven false y explican el error si algo falla
    bool guardarMisionEn(const QString &ruta, QString *error = nullptr);
    bool abrirMisionDe(const QString &ruta, QString *error = nullptr);

protected:
    void closeEvent(QCloseEvent *event) override;   // preguntar antes de perder cambios

private slots:
    void moverArriba();
    void moverAbajo();
    void moverIzquierda();
    void moverDerecha();
    void acercar();
    void alejar();

    void agregarPunto(double lat, double lon);
    void fijarHome(double lat, double lon);
    void borrarPunto();
    void limpiarPuntos();
    void guardarMision();
    void abrirMision();

private:
    void organizarMision();
    void crearPestanas();
    void actualizarTabla();           // reescribe la tabla entera (al añadir o borrar puntos)
    void actualizarAlturas();         // recalcula solo las columnas calculadas, sin rehacer la tabla
    void celdaEditada(int fila, int columna);
    double libramientoTramo(int indice);   // distancia mínima al terreno entre el punto anterior (o Home) y este
    int filaHome() const { return m_hayHome ? 0 : -1; }
    int indiceDeFila(int fila) const { return m_hayHome ? fila - 1 : fila; }   // −1 = fila de Home
    void cargarDem(const QString &carpeta);
    void aplicarModoVehiculo(int indice);   // 0 = UGV (terrestre), 1 = Quadcopter (aéreo)
    // Indicador «Vehículo» de la barra superior: nombre (editable con un clic) y tipo
    QString nombreVehiculoActivo() const;
    QList<OperacionWidget *> vistasOperacion() const;   // Operación y Cámara (las que existan)
    QList<MapWidget *> mapasTodos() const;              // Planificación + los de Operación y Cámara
    void actualizarChipVehiculo();
    void renombrarVehiculo();
    void marcarModificada(bool modificada = true);
    void actualizarTitulo();
    QVector<ChecklistMision::Elemento> elementosMision() const;   // Home + waypoints como viajan al vehículo
    void actualizarEstadoEnvio();      // semáforo y texto del envío en la pestaña Misión
    bool confirmarDescartarCambios();       // true = se puede seguir (guardó o descartó)
    void actualizarEtiquetaDem();

    Ui::MainWindow *ui;
    SaludSistema *m_salud = nullptr;          // System Health (semáforos de sensores)
    ChecklistMision *m_checklist = nullptr;   // checklist pre-misión
    SintonizacionGanancias *m_sintUgv = nullptr, *m_sintUav = nullptr;   // modo sintonización / bloqueo
    SintonizacionWidget *m_sintonia = nullptr;                          // pestaña Sintonización
    SemaforoWidget *m_ledEnvio = nullptr;
    TelemetriaVehiculo *m_telemetria = nullptr;   // estado del vehículo (simulado o real)
    SimuladorUgv *m_simUgv = nullptr;             // UGV simulado que recorre la misión
    bool m_simulacionActiva = false;
    QTimer m_temporizadorDem;                 // agrupa las teselas DEM que llegan seguidas     // pestaña Misión: ¿el vehículo tiene esta misión?
    class CamaraWidget *m_camara = nullptr;
    class Navegacion *m_nav = nullptr;
    OperacionWidget *m_operacion = nullptr;
    OperacionWidget *m_vistaCamara = nullptr;   // pestaña Cámara: video grande + mapa pequeño
    UbicacionPc *m_ubicacionPc = nullptr;   // ubicación aproximada del PC (por IP)
    QPushButton *m_btnUbicacion = nullptr;        // botón "◎" sobre el mapa de Misión
    void prepararUbicacionPc();
    void mostrarUbicacionPc(double lat, double lon, const QString &lugar, double precisionKm, bool centrar);   // pestaña Operación (también muestra la misión)
    QList<PuntoMision> m_puntos;              // LA lista de puntos de la misión (la única "verdad")
    QString m_usuario;
    QString m_archivoMision;                  // ruta del archivo de la misión actual ("" = sin guardar)
    bool m_modoAereo = false;                 // false = UGV: sin alturas ni avisos de terreno
    bool m_hayHome = false;
    PuntoMision m_home;                       // Home: despegue y regreso (su AGL es 0: está en el suelo)
    ModeloElevacion m_dem;                    // modelo digital de elevación (archivos .hgt)
    bool m_rellenandoTabla = false;           // evita reaccionar a nuestros propios cambios en la tabla
};
#endif // MAINWINDOW_H
