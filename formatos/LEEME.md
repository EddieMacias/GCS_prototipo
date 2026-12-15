# Formatos de log por tramas

La pestaña **Análisis → Log** abre dos tipos de log de la SD:

1. **CSV con encabezado** (el log del UGV, ICD 4.12).
2. **Tramas con etiqueta**, una por línea: `ETIQ:t,v1,v2,…` (opcionalmente con checksum NMEA al final, `*hh`).
   El primer valor es siempre el tiempo en segundos.

## Validación de tramas

GRIFO descarta **solo la trama dañada**, nunca el log entero:
- checksum `*hh` incorrecto (XOR de los caracteres entre el `$` opcional y el `*`);
- algún campo que no es un número;
- número de campos distinto del habitual para esa etiqueta (trama cortada o pegada a otra).

El número de tramas descartadas aparece debajo del tramo. Las tramas se juntan en una sola
tabla sobre la etiqueta más frecuente; las más lentas mantienen su último valor.

## Archivo de formato (JSON)

Sin formato, los campos se llaman `ETIQ.c2`, `ETIQ.c3`… Con un formato (botón **«Formato de tramas…»**)
cada campo tiene nombre y unidad, y el reporte puede tener figuras propias:

```json
{
  "nombre": "Mi vehículo",
  "tramas": [
    { "etiqueta": "NAV", "descripcion": "Navegación",
      "campos":   ["t", "lat", "lon", "alt", "v"],
      "unidades": ["s", "°",   "°",   "m",   "m/s"] }
  ],
  "trayectoria": { "lat": "NAV.lat", "lon": "NAV.lon", "alt": "NAV.alt" },
  "reporte": [
    { "titulo": "Trayectoria", "tipo": "trayectoria" },
    { "titulo": "Velocidad",   "graficas": [["NAV.v"]] }
  ]
}
```

- `campos[0]` es el tiempo.
- `reporte` es opcional: sin él, GRIFO hace una figura de trayectoria y una por etiqueta (4 gráficas por figura).
- Cada elemento de `graficas` es una gráfica con una o varias variables; las que terminan en `_ref` se dibujan discontinuas.
