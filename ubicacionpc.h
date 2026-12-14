#ifndef UBICACIONPC_H
#define UBICACIONPC_H

#include <QObject>
#include <QString>

class QNetworkAccessManager;

// Ubicación aproximada de ESTE PC a partir de su IP pública (nivel de ciudad, unos km).
// Sirve para abrir el mapa sobre el sitio de trabajo la primera vez (site survey).
// Consulta un servicio público por HTTPS (ipapi.co y, si falla, ipwho.is): el servicio ve la IP
// pública del PC. Sin internet no hace nada y el mapa sigue en la última ubicación guardada.
class UbicacionPc : public QObject
{
    Q_OBJECT
public:
    explicit UbicacionPc(QObject *parent = nullptr);
    void solicitar();                      // pide la ubicación; responde con encontrada() o fallo()
    bool ocupado() const { return m_ocupado; }

signals:
    void encontrada(double lat, double lon, const QString &lugar, double precisionKm);
    void fallo(const QString &motivo);

private:
    void consultar(int servicio);
    QNetworkAccessManager *m_red = nullptr;
    bool m_ocupado = false;
};

#endif // UBICACIONPC_H
