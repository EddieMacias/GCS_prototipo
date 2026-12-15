# Formatos de log por tramas

La pestaña **Análisis → Log** abre tres tipos de log de la SD:

1. **Tramas `$GU` del UGV de GRIFO** (ICD 4.12): `$GUCTL,tick,v1,v2,…*hh`. Su formato va
   incluido en el programa (`grifo_ugv.json`): no hace falta elegir nada.
2. **Tramas de otros proyectos**, una por línea: `ETIQ:t,v1,v2,…` (con `*hh` opcional).
   Con un archivo de formato propio (botón **«Formato de tramas…»**) cada campo tiene nombre y unidad.
3. **CSV con encabezado** (v0.18).

## Validación de tramas

GRIFO descarta **solo la trama dañada**, nunca el log entero:
- checksum `*hh` incorrecto (XOR de los caracteres entre el `$` y el `*`);
- algún campo que no es un número (en las tramas numéricas);
- número de campos distinto del habitual para esa etiqueta (trama cortada o pegada a otra).

El número de tramas descartadas aparece debajo del tramo. Las tramas numéricas se juntan en una
sola tabla sobre la etiqueta más frecuente; las más lentas mantienen su último valor.

## Archivo de formato (JSON)

```json
{
  "nombre": "Mi vehículo",
  "escala_tiempo": 0.01,
  "tramas": [
    { "etiqueta": "NAV", "descripcion": "Navegación",
      "campos":   ["tick",  "lat", "lon", "alt", "v"],
      "unidades": ["10 ms", "°",   "°",   "m",   "m/s"] },
    { "etiqueta": "EVT", "descripcion": "Eventos", "tipo": "evento",
      "campos": ["tick", "codigo", "texto"] },
    { "etiqueta": "WPT", "descripcion": "Waypoints", "tipo": "waypoint",
      "campos": ["tick", "seq", "lat", "lon", "radio"] }
  ],
  "trayectoria": { "lat": "NAV.lat", "lon": "NAV.lon", "alt": "NAV.alt" },
  "reporte": [
    { "titulo": "Trayectoria", "tipo": "trayectoria" },
    { "titulo": "Velocidad",   "graficas": [["NAV.v"]] },
    { "titulo": "Eventos",     "tipo": "eventos" }
  ]
}
```

- `campos[0]` es el tiempo. `escala_tiempo` lo pasa a segundos (0.01 si es el tick de 10 ms; 1 si ya está en segundos).
- `"tipo": "evento"` marca una trama asíncrona: admite texto, no va a la tabla y se muestra en la pestaña
  «Eventos» y como líneas verticales en las gráficas. `"tipo": "waypoint"` además dibuja la misión
  (campos `seq`, `lat`, `lon`, `radio`; `seq` 0 empieza una misión nueva).
- `reporte` es opcional: sin él, GRIFO hace una figura de trayectoria, una por etiqueta (4 gráficas por
  figura) y una de eventos. Cada elemento de `graficas` es una gráfica con una o varias variables; las que
  terminan en `_ref` se dibujan discontinuas.
