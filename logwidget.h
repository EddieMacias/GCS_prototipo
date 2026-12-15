#ifndef LOGWIDGET_H
#define LOGWIDGET_H

#include "logtramas.h"

#include <QHash>
#include <QStringList>
#include <QVector>
#include <QWidget>

class GraficaRespuesta;
class VistaTrayectoria;
class QTabWidget;
class QComboBox;
class QDoubleSpinBox;
class QLabel;
class QListWidget;
class QPushButton;
class QTableWidget;

// Pestaña «Log» (Análisis): abre el log de la micro SD del vehículo al terminar la misión
// (CSV con encabezado, a 100 Hz) para la sintonización fina de los controladores.
//  - Elige variables y un tramo (o una prueba por su test_id) y las dibuja.
//  - Compara una referencia con su medida: sobreimpulso, tiempo de subida y de
//    establecimiento, error en régimen permanente, IAE y error RMS.
//  - Estadísticas de cada variable y exportación del tramo a CSV (para MATLAB).
// El formato recomendado está en el ICD (4.12); la pestaña acepta cualquier CSV con encabezado.
class LogWidget : public QWidget
{
    Q_OBJECT
public:
    explicit LogWidget(QWidget *parent = nullptr);
    bool cargar(const QString &ruta, QString *error = nullptr);

private:
    void abrir();
    void aplicarPreset(int indice);
    void elegirPrueba(int indice);
    void redibujar();
    void analizar();
    void exportarTramo();
    void elegirFormato();
    void generarReporte();
    void exportarKml();
    void cargarFormatoGuardado();
    int columna(const QString &nombre) const;            // -1 si no existe
    double tiempo(int fila) const { return m_t.value(fila); }
    void rangoFilas(int &desde, int &hasta) const;     // filas dentro del tramo elegido

    TablaLog m_tabla;
    FormatoTramas m_formato;   // nombres de los campos de las tramas con etiqueta (JSON)
    // Datos del log: una columna numérica por variable
    QStringList m_nombres;
    QVector<QVector<double>> m_cols;
    QVector<double> m_t;          // s desde el arranque
    QString m_ruta, m_origenTiempo;

    QLabel *m_lblArchivo = nullptr;
    QLabel *m_lblInfo = nullptr;
    QComboBox *m_cmbPreset = nullptr;
    QComboBox *m_cmbPrueba = nullptr;
    QDoubleSpinBox *m_spnDesde = nullptr;
    QDoubleSpinBox *m_spnHasta = nullptr;
    QListWidget *m_lista = nullptr;
    GraficaRespuesta *m_grafica = nullptr;
    QComboBox *m_cmbRef = nullptr;
    QComboBox *m_cmbMedida = nullptr;
    QLabel *m_lblAnalisis = nullptr;
    QTableWidget *m_tblStats = nullptr;
    QPushButton *m_btnExportar = nullptr;
    QPushButton *m_btnReporte = nullptr;
    QPushButton *m_btnKml = nullptr;
    QLabel *m_lblFormato = nullptr;
    QTabWidget *m_vistas = nullptr;
    VistaTrayectoria *m_tray = nullptr;
    bool m_cambiandoLista = false;
};

#endif // LOGWIDGET_H
