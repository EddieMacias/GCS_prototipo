#ifndef FORMULARIOJSON_H
#define FORMULARIOJSON_H

// Guardar y cargar formularios de parámetros (pestañas de plataforma) como JSON.
// Cada casilla se guarda con su objectName como clave: una casilla nueva en el diseñador
// se guarda sola, sin tocar código.

#include <QCheckBox>
#include <QComboBox>
#include <QDoubleSpinBox>
#include <QFile>
#include <QFileDialog>
#include <QJsonDocument>
#include <QJsonObject>
#include <QMessageBox>
#include <QSaveFile>
#include <QSpinBox>
#include <algorithm>

namespace FormularioJson {

inline QJsonObject leer(const QList<QWidget *> &raices)
{
    QJsonObject datos;
    for (const QWidget *raiz : raices) {
        for (const QDoubleSpinBox *c : raiz->findChildren<QDoubleSpinBox *>())
            datos[c->objectName()] = c->value();
        for (const QSpinBox *c : raiz->findChildren<QSpinBox *>())
            datos[c->objectName()] = c->value();
        for (const QCheckBox *c : raiz->findChildren<QCheckBox *>())
            datos[c->objectName()] = c->isChecked();
        for (const QComboBox *c : raiz->findChildren<QComboBox *>())
            datos[c->objectName()] = c->currentIndex();
    }
    return datos;
}

inline void aplicar(const QList<QWidget *> &raices, const QJsonObject &datos)
{
    for (QWidget *raiz : raices) {
        for (QDoubleSpinBox *c : raiz->findChildren<QDoubleSpinBox *>())
            if (datos.contains(c->objectName()))
                c->setValue(datos[c->objectName()].toDouble());
        for (QSpinBox *c : raiz->findChildren<QSpinBox *>())
            if (datos.contains(c->objectName()))
                c->setValue(datos[c->objectName()].toInt());
        for (QCheckBox *c : raiz->findChildren<QCheckBox *>())
            if (datos.contains(c->objectName()))
                c->setChecked(datos[c->objectName()].toBool());
        for (QComboBox *c : raiz->findChildren<QComboBox *>())
            if (datos.contains(c->objectName()))
                c->setCurrentIndex(std::clamp(datos[c->objectName()].toInt(), 0, c->count() - 1));
    }
}

// Pide la ruta y guarda. QSaveFile: o se guarda entero, o el archivo anterior queda intacto.
inline void guardarConDialogo(QWidget *padre, const QString &titulo, const QString &nombrePorDefecto,
                              const QJsonObject &datos)
{
    const QString ruta = QFileDialog::getSaveFileName(padre, titulo, nombrePorDefecto, "Configuración (*.json)");
    if (ruta.isEmpty())
        return;
    QSaveFile archivo(ruta);
    const QByteArray bytes = QJsonDocument(datos).toJson(QJsonDocument::Indented);
    if (!archivo.open(QIODevice::WriteOnly) || archivo.write(bytes) != bytes.size() || !archivo.commit())
        QMessageBox::warning(padre, "Error", "No se pudo guardar el archivo:\n" + archivo.errorString());
}

// Pide la ruta y lee. Devuelve false si se canceló o el archivo no es válido (ya avisado).
inline bool cargarConDialogo(QWidget *padre, const QString &titulo, QJsonObject &datos)
{
    const QString ruta = QFileDialog::getOpenFileName(padre, titulo, QString(), "Configuración (*.json)");
    if (ruta.isEmpty())
        return false;
    QFile archivo(ruta);
    if (!archivo.open(QIODevice::ReadOnly)) {
        QMessageBox::warning(padre, "Error", "No se pudo abrir el archivo:\n" + archivo.errorString());
        return false;
    }
    const QJsonDocument doc = QJsonDocument::fromJson(archivo.readAll());
    if (!doc.isObject()) {
        QMessageBox::warning(padre, "Error", "El archivo no es una configuración válida de GRIFO.");
        return false;
    }
    datos = doc.object();
    return true;
}

} // namespace FormularioJson

#endif // FORMULARIOJSON_H
