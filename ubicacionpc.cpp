#include "ubicacionpc.h"

#include <QJsonDocument>
#include <QJsonObject>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QStringList>
#include <QUrl>
#include <cmath>

namespace {
// Dos servicios gratuitos, sin clave y por HTTPS. Si el primero falla se prueba el segundo.
const char *const kServicios[] = {"https://ipapi.co/json/", "https://ipwho.is/"};
constexpr int kNumServicios = 2;
constexpr int kTiempoMaxMs = 8000;
constexpr double kPrecisionCiudadKm = 10.0;   // la ubicación por IP suele acertar la ciudad, no la calle
}

UbicacionPc::UbicacionPc(QObject *parent)
    : QObject{parent}
    , m_red(new QNetworkAccessManager(this))
{
}

void UbicacionPc::solicitar()
{
    if (m_ocupado)
        return;
    m_ocupado = true;
    consultar(0);
}

void UbicacionPc::consultar(int servicio)
{
    QNetworkRequest pedido{QUrl(QString::fromLatin1(kServicios[servicio]))};
    pedido.setHeader(QNetworkRequest::UserAgentHeader, "GRIFO-GCS");
    pedido.setTransferTimeout(kTiempoMaxMs);
    QNetworkReply *r = m_red->get(pedido);
    connect(r, &QNetworkReply::finished, this, [this, r, servicio] {
        r->deleteLater();
        QString motivo;
        if (r->error() != QNetworkReply::NoError) {
            motivo = r->errorString();
        } else {
            const QJsonObject o = QJsonDocument::fromJson(r->readAll()).object();
            const double lat = o.value("latitude").toDouble(NAN);
            const double lon = o.value("longitude").toDouble(NAN);
            const bool rechazado = o.value("error").toBool(false) || (o.contains("success") && !o.value("success").toBool());
            if (!rechazado && std::isfinite(lat) && std::isfinite(lon) && (lat != 0.0 || lon != 0.0)) {
                QStringList partes;
                for (const char *k : {"city", "region"}) {
                    const QString t = o.value(k).toString().trimmed();
                    if (!t.isEmpty() && !partes.contains(t))
                        partes << t;
                }
                const QString pais = o.value(o.contains("country_name") ? "country_name" : "country").toString().trimmed();
                if (!pais.isEmpty())
                    partes << pais;
                m_ocupado = false;
                emit encontrada(lat, lon, partes.join(", "), kPrecisionCiudadKm);
                return;
            }
            motivo = o.value("reason").toString(o.value("message").toString("respuesta sin coordenadas"));
        }
        if (servicio + 1 < kNumServicios) {
            consultar(servicio + 1);   // probar con el siguiente servicio
            return;
        }
        m_ocupado = false;
        emit fallo(motivo);
    });
}
