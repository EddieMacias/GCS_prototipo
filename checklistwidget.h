#ifndef CHECKLISTWIDGET_H
#define CHECKLISTWIDGET_H

#include <QVector>
#include <QWidget>

class ChecklistMision;
class QCheckBox;
class QGroupBox;
class QLabel;
class QPlainTextEdit;
class QProgressBar;
class QPushButton;
class SaludSistema;
class SemaforoWidget;

// Pestaña "Checklist": la PUERTA antes de operar.
//   arriba:  lo que verifica el sistema (sensores, Home, envíos con eco, ganancias, GPS, batería)
//            + botones para enviar cada bloque al vehículo
//   medio:   lo que verifica el operador + botón "Iniciar misión automática"
//            (solo se habilita cuando TODO está en verde)
//   abajo:   eventos del checklist (envíos, ecos, bloqueo de ganancias)
class ChecklistWidget : public QWidget
{
    Q_OBJECT

public:
    ChecklistWidget(SaludSistema *salud, ChecklistMision *checklist, QWidget *parent = nullptr);

signals:
    void iniciarMisionSolicitada();   // el operador pulsó "Iniciar misión automática" y confirmó

private:
    void construirManuales();     // casillas del operador según el vehículo
    void refrescar();
    void iniciarMision();
    void registrar(const QString &texto);

    SaludSistema *m_salud;
    ChecklistMision *m_checklist;

    QVector<SemaforoWidget *> m_leds;
    QVector<QLabel *> m_detalles;
    QVector<QPushButton *> m_btnEnvio;   // uno por bloque (ChecklistMision::Envio)
    QGroupBox *m_grupoManual;
    QWidget *m_cajaManuales = nullptr;
    QVector<QCheckBox *> m_manuales;
    QPushButton *m_btnIniciar;
    QLabel *m_lblFaltan;
    QProgressBar *m_progreso;
    QPlainTextEdit *m_registro;
};

#endif // CHECKLISTWIDGET_H
