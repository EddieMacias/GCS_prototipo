#include "modeloelevacion.h"

#include <QDir>
#include <QFile>
#include <QImageReader>
#include <QSaveFile>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QNetworkRequest>
#if QT_CONFIG(ssl)
#include <QSslError>
#endif
#include <QRegularExpression>
#include <QStandardPaths>
#include <QtEndian>
#include <QtMath>
#include <algorithm>
#include <cmath>
#include <limits>

namespace {
constexpr qint16 kSinDato = -32768;          // "vacío" en los archivos SRTM
constexpr int kZoomDem = 13;                 // teselas de ≈ 19 m por píxel en el ecuador
constexpr int kMaxPrecarga = 400;            // límite de teselas por zona (≈ 100 MB en disco)
constexpr int kLadoTesela = 256;             // píxeles por lado de una tesela Terrarium
constexpr int kCacheTerrariumKB = 64 * 1024; // ≈ 250 teselas en memoria (256 KB cada una)
constexpr int kCacheHgtMB = 250;             // ≈ 9 archivos SRTM1 (26 MB) en memoria
constexpr int kTiempoMaxRedMs = 15000;       // sin respuesta en 15 s: la descarga falla (no se cuelga)
// Tamaños válidos de un .hgt: SRTM3 (1201 × 1201) y SRTM1 / NASADEM (3601 × 3601), 2 bytes por punto
constexpr qint64 kBytesSrtm3 = qint64(1201) * 1201 * 2;
constexpr qint64 kBytesSrtm1 = qint64(3601) * 3601 * 2;
const char *kUrlTerrarium = "https://s3.amazonaws.com/elevation-tiles-prod/terrarium/%1/%2/%3.png";
const double kNan = std::numeric_limits<double>::quiet_NaN();

// Píxel "global" del mundo en el zoom del DEM (mismo cálculo Web Mercator que el mapa)
QPointF pixelMundo(double lat, double lon)
{
    const double n = 256.0 * (1 << kZoomDem);
    const double latRad = qDegreesToRadians(lat);
    return QPointF((lon + 180.0) / 360.0 * n,
                   (1.0 - std::log(std::tan(latRad) + 1.0 / std::cos(latRad)) / M_PI) / 2.0 * n);
}
}

ModeloElevacion::ModeloElevacion(QObject *parent)
    : QObject(parent)
    , m_red(new QNetworkAccessManager(this))
    , m_dirCache(QStandardPaths::writableLocation(QStandardPaths::CacheLocation) + "/dem_terrarium")
{
    m_terrarium.setMaxCost(kCacheTerrariumKB);
    m_hgt.setMaxCost(kCacheHgtMB);
#if QT_CONFIG(ssl)
    // Errores de certificado (proxy, portal cautivo...): se registran y la descarga falla.
    // NUNCA se ignoran: aceptar un certificado falso permitiría datos de elevación falsos.
    connect(m_red, &QNetworkAccessManager::sslErrors, this, [](QNetworkReply *r, const QList<QSslError> &errores) {
        for (const QSslError &e : errores)
            qWarning("DEM: error SSL en %s: %s", qPrintable(r->url().host()), qPrintable(e.errorString()));
    });
#endif
}

// ======================= Fuente local: archivos .hgt =======================

QString ModeloElevacion::nombreHgt(int latSur, int lonOeste)
{
    return QString("%1%2%3%4")
        .arg(latSur >= 0 ? 'N' : 'S').arg(std::abs(latSur), 2, 10, QChar('0'))
        .arg(lonOeste >= 0 ? 'E' : 'W').arg(std::abs(lonOeste), 3, 10, QChar('0'));
}

void ModeloElevacion::setCarpeta(const QString &carpeta)
{
    m_carpeta = carpeta;
    m_archivos.clear();
    m_hgt.clear();
    m_hgtInvalidos.clear();
    if (carpeta.isEmpty())
        return;
    // Acepta N04W075.hgt, n04w075.hgt, NASADEM_HGT_n04w075.hgt…: busca el patrón dentro del nombre
    static const QRegularExpression patron("([NS])(\\d{2})([EW])(\\d{3})", QRegularExpression::CaseInsensitiveOption);
    const QFileInfoList lista = QDir(carpeta).entryInfoList({"*.hgt", "*.HGT"}, QDir::Files);
    for (const QFileInfo &info : lista) {
        const QRegularExpressionMatch m = patron.match(info.fileName());
        if (!m.hasMatch())
            continue;
        const int lat = m.captured(2).toInt() * (m.captured(1).toUpper() == "S" ? -1 : 1);
        const int lon = m.captured(4).toInt() * (m.captured(3).toUpper() == "W" ? -1 : 1);
        m_archivos.insert(nombreHgt(lat, lon), info.absoluteFilePath());
    }
}

const ModeloElevacion::TeselaHgt *ModeloElevacion::teselaHgt(int latSur, int lonOeste)
{
    const QString nombre = nombreHgt(latSur, lonOeste);
    if (const TeselaHgt *cargada = m_hgt.object(nombre))
        return cargada;
    if (!m_archivos.contains(nombre) || m_hgtInvalidos.contains(nombre))
        return nullptr;
    QFile archivo(m_archivos.value(nombre));
    // Comprobar el TAMAÑO antes de leer: un archivo que no es un .hgt (o está truncado) no se lee
    // entero, y se recuerda como inválido para no volver a abrirlo en cada consulta
    const qint64 bytes = archivo.size();
    if ((bytes != kBytesSrtm3 && bytes != kBytesSrtm1) || !archivo.open(QIODevice::ReadOnly)) {
        qWarning("DEM: %s no es un archivo .hgt válido (%lld bytes)", qPrintable(archivo.fileName()), bytes);
        m_hgtInvalidos.insert(nombre);
        return nullptr;
    }
    auto *t = new TeselaHgt;
    t->datos = archivo.readAll();
    if (t->datos.size() != bytes) {
        delete t;
        m_hgtInvalidos.insert(nombre);
        return nullptr;
    }
    t->n = bytes == kBytesSrtm1 ? 3601 : 1201;
    const int costeMB = int(bytes / (1024 * 1024)) + 1;
    m_hgt.insert(nombre, t, costeMB);   // la caché es dueña de t (lo borra al expulsarlo)
    return m_hgt.object(nombre);
}

double ModeloElevacion::elevacionHgt(double lat, double lon)
{
    const int latSur = int(std::floor(lat));
    const int lonOeste = int(std::floor(lon));
    const TeselaHgt *t = teselaHgt(latSur, lonOeste);
    if (!t)
        return kNan;

    // Fila 0 = borde NORTE de la tesela, columna 0 = borde OESTE
    const double fFila = (latSur + 1 - lat) * (t->n - 1);
    const double fCol = (lon - lonOeste) * (t->n - 1);
    const int f0 = std::clamp(int(std::floor(fFila)), 0, t->n - 2);
    const int c0 = std::clamp(int(std::floor(fCol)), 0, t->n - 2);
    const double df = fFila - f0, dc = fCol - c0;
    auto valor = [t](int f, int c) {
        return qFromBigEndian<qint16>(t->datos.constData() + 2 * (qsizetype(f) * t->n + c));
    };
    const qint16 v[4] = {valor(f0, c0), valor(f0, c0 + 1), valor(f0 + 1, c0), valor(f0 + 1, c0 + 1)};
    const double peso[4] = {(1 - df) * (1 - dc), (1 - df) * dc, df * (1 - dc), df * dc};

    // Interpolación bilineal entre los 4 puntos vecinos, ignorando los vacíos
    double suma = 0, pesos = 0;
    for (int i = 0; i < 4; ++i) {
        if (v[i] == kSinDato)
            continue;
        suma += v[i] * peso[i];
        pesos += peso[i];
    }
    return pesos > 0 ? suma / pesos : kNan;
}

// ======================= Fuente en línea: AWS Terrain Tiles =======================

void ModeloElevacion::setEnLinea(bool activo)
{
    m_enLinea = activo;
    m_fallidas.clear();   // al reactivar, volver a intentar las que fallaron
}

QString ModeloElevacion::rutaDisco(int x, int y) const
{
    return QString("%1/%2/%3/%4.png").arg(m_dirCache).arg(kZoomDem).arg(x).arg(y);
}

int ModeloElevacion::teselasEnDisco() const
{
    int total = 0;
    const QDir base(QString("%1/%2").arg(m_dirCache).arg(kZoomDem));
    for (const QString &columna : base.entryList(QDir::Dirs | QDir::NoDotAndDotDot))
        total += int(QDir(base.filePath(columna)).entryList({"*.png"}, QDir::Files).size());
    return total;
}

const QImage *ModeloElevacion::teselaTerrarium(int x, int y)
{
    // OJO: el puntero devuelto vale hasta la próxima inserción en la caché (que puede expulsarlo):
    // quien llama lo usa enseguida y no lo guarda.
    const QString clave = QString("%1/%2").arg(x).arg(y);
    if (const QImage *enMemoria = m_terrarium.object(clave))
        return enMemoria;

    // ¿Está guardada en disco de una sesión anterior? (así funciona sin internet)
    QImage imagen(rutaDisco(x, y));
    if (imagen.size() == QSize(kLadoTesela, kLadoTesela)) {
        m_terrarium.insert(clave, new QImage(imagen.convertToFormat(QImage::Format_RGB32)), kLadoTesela * kLadoTesela * 4 / 1024);
        return m_terrarium.object(clave);
    }

    if (m_enLinea)
        pedirTerrarium(x, y);
    return nullptr;
}

bool ModeloElevacion::pedirTerrarium(int x, int y)
{
    const QString clave = QString("%1/%2").arg(x).arg(y);
    if (m_pidiendo.contains(clave) || m_fallidas.contains(clave))
        return false;
    m_pidiendo.insert(clave);

    QNetworkRequest peticion(QUrl(QString(kUrlTerrarium).arg(kZoomDem).arg(x).arg(y)));
    peticion.setHeader(QNetworkRequest::UserAgentHeader, "miniGcs-GRIFO (Qt)");
    peticion.setTransferTimeout(kTiempoMaxRedMs);
    QNetworkReply *respuesta = m_red->get(peticion);
    connect(respuesta, &QNetworkReply::finished, this, [this, respuesta, clave, x, y] {
        m_pidiendo.remove(clave);
        const QByteArray bytes = respuesta->readAll();
        QImage imagen;
        // Solo vale un PNG de 256 × 256: un portal cautivo o un proxy pueden devolver otra cosa
        if (respuesta->error() == QNetworkReply::NoError && imagen.loadFromData(bytes, "PNG")
            && imagen.size() == QSize(kLadoTesela, kLadoTesela)) {
            // Guardar en disco para usarla sin internet. QSaveFile: o se escribe entera, o nada
            // (una tesela a medias quedaría como "guardada" y en campo daría alturas vacías)
            QDir().mkpath(QFileInfo(rutaDisco(x, y)).absolutePath());
            QSaveFile archivo(rutaDisco(x, y));
            if (!archivo.open(QIODevice::WriteOnly) || archivo.write(bytes) != bytes.size() || !archivo.commit())
                qWarning("DEM: no se pudo guardar la tesela %s: %s", qPrintable(clave), qPrintable(archivo.errorString()));
            m_terrarium.insert(clave, new QImage(imagen.convertToFormat(QImage::Format_RGB32)), kLadoTesela * kLadoTesela * 4 / 1024);
        } else {
            m_fallidas.insert(clave);
        }
        respuesta->deleteLater();
        emit datosNuevos();
    });
    return true;
}

double ModeloElevacion::elevacionTerrarium(double lat, double lon)
{
    // Píxel del mundo y sus 4 vecinos (pueden caer en teselas distintas)
    const QPointF p = pixelMundo(lat, lon) - QPointF(0.5, 0.5);   // centro de los píxeles
    const qint64 gx = qint64(std::floor(p.x())), gy = qint64(std::floor(p.y()));
    const double dx = p.x() - gx, dy = p.y() - gy;

    double v[4];
    const qint64 xs[4] = {gx, gx + 1, gx, gx + 1}, ys[4] = {gy, gy, gy + 1, gy + 1};
    bool faltan = false;
    for (int i = 0; i < 4; ++i) {
        const QImage *t = teselaTerrarium(int(xs[i] / kLadoTesela), int(ys[i] / kLadoTesela));
        if (!t) { faltan = true; continue; }   // seguir para pedir todas las que falten
        const QRgb c = t->pixel(int(xs[i] % kLadoTesela), int(ys[i] % kLadoTesela));   // se usa YA (ver teselaTerrarium)
        v[i] = qRed(c) * 256.0 + qGreen(c) + qBlue(c) / 256.0 - 32768.0;
    }
    if (faltan)
        return kNan;
    return v[0] * (1 - dx) * (1 - dy) + v[1] * dx * (1 - dy) + v[2] * (1 - dx) * dy + v[3] * dx * dy;
}

int ModeloElevacion::precargarZona(double latMin, double latMax, double lonMin, double lonMax)
{
    const QPointF a = pixelMundo(latMax, lonMin) / 256.0, b = pixelMundo(latMin, lonMax) / 256.0;
    const int x0 = int(std::floor(a.x())), x1 = int(std::floor(b.x()));
    const int y0 = int(std::floor(a.y())), y1 = int(std::floor(b.y()));
    const qint64 total = qint64(x1 - x0 + 1) * (y1 - y0 + 1);
    if (total > kMaxPrecarga)
        return -int(total);   // zona demasiado grande: el llamador avisa al usuario
    int nuevas = 0;
    for (int x = x0; x <= x1; ++x)
        for (int y = y0; y <= y1; ++y) {
            // ¿Ya está en disco Y es una imagen válida? (no basta con que el archivo exista:
            // podría estar truncado de una descarga anterior)
            const QString ruta = rutaDisco(x, y);
            if (QFile::exists(ruta) && QImageReader(ruta).size() == QSize(kLadoTesela, kLadoTesela))
                continue;
            // Petición explícita del usuario: reintentar también las que fallaron antes
            m_fallidas.remove(QString("%1/%2").arg(x).arg(y));
            if (pedirTerrarium(x, y))
                ++nuevas;   // contar solo las que de verdad se piden
        }
    return nuevas;
}

// ======================= Consulta =======================

double ModeloElevacion::elevacion(double lat, double lon)
{
    const double local = elevacionHgt(lat, lon);   // los archivos .hgt tienen prioridad
    if (!std::isnan(local))
        return local;
    return elevacionTerrarium(lat, lon);
}
