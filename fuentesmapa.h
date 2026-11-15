#ifndef FUENTESMAPA_H
#define FUENTESMAPA_H

#include <QList>
#include <QString>

// Tipos de mapa base
enum class TipoMapa { Calles, Satelite, Relieve };

// La "ficha" de un servidor de mapas
struct FuenteMapa
{
    QString id;        // identificador corto y único
    QString nombre;    // lo que ve el usuario en la lista
    TipoMapa tipo;
    QString url;       // plantilla: {z}, {x} e {y} se reemplazan por los números de la tesela
    QString credito;   // atribución obligatoria
    int zoomMax;       // zoom máximo que ofrece el servidor
};

// El catálogo: la lista de fichas
inline const QList<FuenteMapa> &catalogoMapas()
{
    static const QList<FuenteMapa> lista = {
                                             // ----- Calles -----
                                             {"osm", "Calles – OpenStreetMap", TipoMapa::Calles,
                                              "https://tile.openstreetmap.org/{z}/{x}/{y}.png",
                                              "© OpenStreetMap contributors", 19},
                                             {"esri-calles", "Calles – Esri", TipoMapa::Calles,
                                              "https://server.arcgisonline.com/ArcGIS/rest/services/World_Street_Map/MapServer/tile/{z}/{y}/{x}",
                                              "Tiles © Esri", 19},

                                             // ----- Satélite -----
                                             {"esri-sat", "Satélite – Esri World Imagery", TipoMapa::Satelite,
                                              "https://server.arcgisonline.com/ArcGIS/rest/services/World_Imagery/MapServer/tile/{z}/{y}/{x}",
                                              "Imagery © Esri, Maxar, Earthstar Geographics", 19},
                                             {"esri-clarity", "Satélite – Esri Clarity (beta)", TipoMapa::Satelite,
                                              "https://clarity.maptiles.arcgis.com/arcgis/rest/services/World_Imagery/MapServer/tile/{z}/{y}/{x}",
                                              "Imagery © Esri", 19},

                                             // ----- Relieve -----
                                             {"opentopo", "Relieve – OpenTopoMap", TipoMapa::Relieve,
                                              "https://tile.opentopomap.org/{z}/{x}/{y}.png",
                                              "© OpenStreetMap contributors, SRTM · © OpenTopoMap (CC-BY-SA)", 17},
                                             {"esri-topo", "Relieve – Esri Topográfico", TipoMapa::Relieve,
                                              "https://server.arcgisonline.com/ArcGIS/rest/services/World_Topo_Map/MapServer/tile/{z}/{y}/{x}",
                                              "Tiles © Esri", 19},
                                             {"esri-sombreado", "Relieve – Esri Sombreado", TipoMapa::Relieve,
                                              "https://server.arcgisonline.com/ArcGIS/rest/services/Elevation/World_Hillshade/MapServer/tile/{z}/{y}/{x}",
                                              "Tiles © Esri", 16},
                                             };
    return lista;
}

#endif // FUENTESMAPA_H