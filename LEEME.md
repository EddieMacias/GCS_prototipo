# GRIFO — Estación de control (miniGcs)

Gestión Robótica Integrada de Flotas Operativas tierra-aire.

## Requisitos
- Qt 6 con los módulos **Widgets** y **Network**.
- Opcional: **Qt Serial Port** (Qt Maintenance Tool → Additional Libraries). Si no está instalado,
  el proyecto compila igual, pero la pestaña Comunicaciones no lista los puertos serie.

## Abrir y compilar
1. Qt Creator → File → Open File or Project… → `CMakeLists.txt`.
2. Elegir el kit (macOS: el de Qt 6; Windows: MinGW 64-bit) → Configure Project.
3. ▶

## Pestañas y archivos
En el orden de trabajo en campo: conectar → configurar → planificar → verificar → operar → analizar.

| Pestaña | Archivos |
| --- | --- |
| Comunicaciones | `comunicacioneswidget.*` (datalink XBee y, para el futuro, la base RTK u-blox ZED-F9P) |
| Plataforma UGV | `plataformawidget.*`, `figuraugvwidget.*` (figura con las medidas del formulario y botón **?** que abre la lámina de geometría completa `imagenes/ugv_geometria.png`) |
| Plataforma Quadcopter | `plataformauavwidget.*` |
| Misión | `mainwindow.*`, `mapwidget.*`, `fuentesmapa.h`, `puntomision.h`, `modeloelevacion.*` (DEM) |
| System Health | `saludsistema.*` (sensores por vehículo y timeouts), `saludsistemawidget.*` (pestaña, simulador, barra de estado, mini panel y alarma de Operación), `semaforowidget.*` (LED) |
| Checklist | `checklistwidget.*` (pestaña), `checklistmision.*` (verificación automática y ecos), `sintonizacionganancias.*` (modo sintonización y bloqueo de ganancias) |
| Operación | `operacionwidget.*` (usa otro `MapWidget`; icono del vehículo, tramo activo e instrumentos), `telemetriavehiculo.h` (estado del vehículo), `simuladorugv.*` (UGV simulado); mini System Health y franja de alarma en `saludsistemawidget.*` |
| Gráficas | `graficaswidget.*`, `scopewidget.*` (scopes estilo Simulink), `muestracontrol.h` |
| Cámara | `camarawidget.*` |
| SLAM | `slamwidget.*`, `mapaslamwidget.*` (mapa de ocupación) |
| Inicio de sesión | `logindialog.*` (sobre la imagen de presentación), `main.cpp` |

Cada pestaña va dentro de un área con desplazamiento (`QScrollArea`): en pantallas pequeñas aparecen barras de desplazamiento en vez de salirse la ventana. GRIFO se abre al 92 % del espacio útil de la pantalla.

Imágenes en `imagenes/`, incluidas en el programa con `qt_add_resources` (CMakeLists.txt).

## Trabajar en otro PC
```
git clone <url de tu repositorio>
```
Abrir `CMakeLists.txt` con Qt Creator. Al terminar de trabajar: `git add .`, `git commit -m "…"`, `git push`.
En el otro PC, antes de empezar: `git pull`.

## Usuarios

Para cambiar la contraseña: menú **GRIFO → Cambiar contraseña…** (pide la actual).
La primera vez que se abre GRIFO pide crear el usuario administrador. Las contraseñas se guardan
cifradas (PBKDF2-SHA256 con sal aleatoria) con QSettings, en el perfil del usuario del sistema:
cada computador tiene sus propios usuarios.

## Modelo de elevación (DEM)
La pestaña Misión obtiene la altura del terreno de dos fuentes:

1. **Internet, sin cuenta (por defecto):** AWS Terrain Tiles (formato Terrarium, datos SRTM de la NASA).
   Se descarga automáticamente lo necesario y se guarda en disco, así que después funciona sin internet.
   Antes de salir a campo, pulsa **Guardar DEM de la zona visible** con el mapa sobre la zona de trabajo.
2. **Archivos .hgt propios (opcional):** botón **Archivos .hgt…**. Tienen prioridad donde cubren.
   `N04W075.hgt` = latitud 4 a 5, longitud −75 a −74 (Madrid, Cundinamarca).

Notas:
- Las alturas son sobre el nivel del mar (geoide EGM96). Para comparar con el GPS, usa su altura sobre el nivel
  del mar (hMSL), no la altura elipsoidal.
- El DEM tiene errores de ≈ 10 a 16 m y no siempre incluye árboles ni edificios: deja margen de altura.
- Las teselas guardadas están en la carpeta de caché de la app (QStandardPaths::CacheLocation/dem_terrarium).

## Guardar y abrir misiones

En la pestaña Misión, **Guardar misión…** escribe un archivo `.json` legible con el vehículo, el Home y los waypoints
(lat, lon, AGL y terreno; el terreno editado a mano se conserva). **Abrir misión…** lo carga, restaura el vehículo
y centra los mapas en la misión. Si hay cambios sin guardar, el título muestra `*` y GRIFO pregunta antes de abrir
otra misión o cerrar. Se recuerda la última carpeta usada.

```json
{ "formato": "GRIFO-mision", "version": 1, "vehiculo": "Quadcopter",
  "home": { "lat": 4.722857, "lon": -74.275047, "terreno": 2535.9, "terrenoManual": false },
  "waypoints": [ { "lat": 4.732266, "lon": -74.270755, "agl": 30, "terreno": 2560.5, "terrenoManual": true } ] }
```

## System Health y Checklist

**System Health.** La Zynq lleva un contador por bus que sube con cada trama válida (checksum OK) de cada
sensor y envía los contadores en `GRIFO_SENSOR_HEALTH` (2 Hz). Si el contador de un sensor no cambia durante
su timeout, su semáforo pasa a **rojo**; si cambia, **verde**. La lista de sensores depende del vehículo
(`SaludSistema::perfilSensores`): UGV = enlace, GPS, IMU, radio RC, RPi4; Quadcopter = enlace, GPS, IMU,
barómetro, radio RC. La variable `systemHealth` tiene un bit por sensor en ese orden.

**Dos receptores GNSS:** GPS1 = M9N (`GPS_RAW_INT`, siempre) y GPS2 = ZED-F9P (`GPS2_RAW`, opcional, RTK). System Health, Operación (Instrumentos y mini panel) y el Checklist muestran los dos, el receptor en uso para navegar y la diferencia entre ellos (`GRIFO_GNSS_SELECT`). Si el F9P no está instalado se ve en gris y no pone el sistema en rojo. Modo de cada receptor con su color: Sin fix / 2D (rojo), GPS 3D / DGPS (verde), RTK float (ámbar, decímetros), RTK fixed (azul, 1–2 cm). El Checklist tiene la casilla reservada *Exigir RTK fixed* para cuando haya base RTK y receptor RTK en el vehículo.

**System Health** muestra los sensores en dos columnas (Navegación · Enlace, radio y cómputo); el número de bit de cada sensor está en su ayuda emergente. Los registros de eventos de System Health y del Checklist tienen una altura limitada para que cada pestaña quepa en la ventana maximizada.

**En Operación** hay un mini System Health de solo lectura (semáforos, GPS, batería y edad del enlace;
clic → pestaña completa) y una franja roja que aparece cuando un sensor que estaba en verde cae a rojo.
Se oculta sola cuando todo vuelve a verde, o con *Entendido* hasta la próxima falla.

**Checklist pre-misión.** El botón *Iniciar misión automática* solo se habilita si todo está en verde:

| Lo verifica el sistema | Cómo |
|---|---|
| Sensores en verde | System Health |
| Home fijado | Pestaña Misión |
| Waypoints recibidos | Eco de cada waypoint idéntico a lo enviado, y sin cambios desde entonces |
| Plataforma recibida | Grupos de geometría, servo/tracción o motores de la pestaña de plataforma |
| Ganancias recibidas | Grupo PID de la pestaña de plataforma |
| Límites y failsafe recibidos | Grupos de navegación/límites y seguridad |
| Ganancias validadas y bloqueadas | Fuera del modo sintonización y con la plataforma sin cambios desde la validación |
| GPS con fix 3D | GPS_RAW_INT: fix_type ≥ 3 y satélites ≥ mínimo |
| Batería sobre el mínimo | SYS_STATUS: voltage_battery ≥ mínimo |

**Verificación por eco.** Cada bloque se convierte en una lista de elementos con los valores tal como
viajan por el enlace (lat/lon en enteros de 1e-7°, alturas y parámetros en float32). El vehículo devuelve
cada elemento tal como lo guardó y GRIFO lo compara campo por campo con lo enviado: si todos son
idénticos el bloque queda confirmado; si uno difiere se rechaza indicando el elemento, el campo y los dos
valores; si faltan ecos a los 3 s, dice cuáles. Un envío nuevo anula la confirmación anterior hasta
verificar su eco. Si cambias algo después de confirmarlo, ese punto vuelve a rojo.

| Bloque | Elemento | Mensaje MAVLink de ida → eco |
|---|---|---|
| Waypoints | `WP0` (Home), `WP1`… con lat·1e7, lon·1e7, altura relativa (quad) o 0 (UGV) | MISSION_ITEM_INT → MISSION_ITEM_INT devuelto por la Zynq |
| Plataforma, ganancias, límites | Un parámetro por casilla; nombre = objectName sin `spn/chk/cmb`, en mayúsculas, ≤16 letras (p. ej. `RATEROLLKP`) | PARAM_SET → PARAM_VALUE |

Las casillas que solo ayudan a editar en GRIFO (propiedad `soloGcs`, p. ej. "Pitch igual a Roll") no se envían. La pestaña Misión tiene **Enviar al vehículo**
(waypoints) y la de Plataforma UGV, **Enviar al UGV** (plataforma, ganancias y límites).

**Modo sintonización.** En cada pestaña de plataforma, encima del PID, hay un panel con el estado de las
ganancias. *Validar y bloquear…* pide el **nombre** de la plataforma (p. ej. GRIFO-Q1: solo letras, números, `-` y `_`, máximo 16; si coincide con una contraseña de GRIFO se rechaza) y deja las
ganancias de solo lectura; cualquier cambio posterior (cargar un archivo, valores por defecto) se deshace.
*Modo sintonización…* las desbloquea tras un aviso y la contraseña del usuario. Si cambia la plataforma
(masa, hélices, geometría) después de validar, las ganancias dejan de ser válidas. Las ganancias validadas
se guardan y se restauran al abrir GRIFO, y cada validación o desbloqueo queda en un historial.

Los contadores llegan en `GRIFO_SENSOR_HEALTH` (ID 42502, 49 B, 2 Hz). Definición completa en `mavlink/grifo.xml` y `mavlink/ICD_GRIFO.md`.

## MAVLink: dialecto e ICD (carpeta `mavlink/`)

| Archivo | Qué es |
|---|---|
| `grifo.xml` | Dialecto MAVLink de GRIFO (incluye `common.xml`). Mensajes propios 42500–42506 |
| `ICD_GRIFO.md` | Documento de interfaz: qué mensaje usa cada pestaña, protocolos (eco de parámetros y misión, bloqueo de ganancias), reglas de seguridad del vehículo, presupuesto de ancho de banda y tabla de parámetros |
| `generar_mavlink.sh` | Regenera las librerías tras cambiar `grifo.xml` (necesita `pip install pymavlink`) |
| `c/` | Librería C (solo cabeceras) para la Zynq y para GRIFO |
| `python/` | Módulo Python para el emulador del vehículo y pruebas |
| `common.xml`, `standard.xml`, `minimal.xml` | Definiciones oficiales de MAVLink que incluye `grifo.xml` |

## Revisión de código (v0.9.10)

Revisión con la skill `qt-cpp-review` (linter + 6 análisis: modelos, propiedad, hilos, API, errores, rendimiento).
Corregido en esta versión:

- **Abrir una misión de otro vehículo** podía cerrar GRIFO (lectura fuera de rango): ahora se rehace la tabla antes de cambiar el vehículo.
- **Guardar** (misión, plataforma, teselas DEM) es atómico con `QSaveFile`: si falla, el archivo anterior queda intacto y GRIFO lo dice.
- **Abrir misión** valida tipos y rangos (lat/lon, AGL 0–1000 m, terreno −500–9000 m), Home, versión, vehículo, tamaño y número de waypoints (máx. 500).
- **Ajustes corruptos** (umbrales del checklist, timeouts, vehículo, iteraciones de PBKDF2) se corrigen al leerlos.
- **Panel de ganancias**: se actualiza al cambiar la plataforma (antes seguía en verde).
- **Memoria**: cachés con límite para el mapa (~128 MB), el DEM en línea (~64 MB) y los `.hgt` (~250 MB).
- **DEM**: `.hgt` inválidos se detectan por tamaño y no se vuelven a leer; la precarga reintenta y solo cuenta lo que pide; tiempo máximo de 15 s y registro de errores SSL en las descargas.
- **Rendimiento**: huellas del checklist en caché, recálculo del DEM agrupado, estilos y ajustes que ya no se reescriben 5 veces por segundo.
- **Windows**: `(std::min)` / `(std::max)` protegidos de las macros de `<windows.h>`.

Pendiente para la capa MAVLink: enums con ámbito para vehículo, sensores y `fix_type`; separar `MainWindow` en modelo de misión y servicio DEM; unificar el código repetido de formularios y LEDs.

## Compilar en Windows

1. Instalar Qt 6 con el instalador online y elegir un kit: **MSVC 2022 64-bit** (recomendado; necesita Visual Studio 2022 Build Tools) o **MinGW 64-bit** (viene con el instalador de Qt).
2. En el mismo instalador marcar **Qt Serial Port** (Additional Libraries) para que GRIFO liste los puertos COM.
3. Abrir `CMakeLists.txt` en Qt Creator, elegir el kit, *Build → Run CMake* y ▶ Run.
4. Para llevar GRIFO a otro PC sin Qt: compilar en *Release* y ejecutar `windeployqt miniGcs.exe` en la carpeta del `.exe` (copia las DLL de Qt).

El proyecto ya contempla Windows: `/utf-8` para MSVC (tildes y símbolos), `(std::min)`/`(std::max)` protegidos de las macros de `<windows.h>`, `M_PI` vía `<QtMath>`, y los puertos serie aparecen como `COM3`, `COM4`…

## Vehículo en el mapa y simulador del UGV (v0.10.0)

- **Operación** dibuja el UGV en su posición real, **a escala** (largo y ancho de la pestaña Plataforma UGV; tamaño mínimo para que se vea con poco zoom), **rotado según el rumbo** y con las **ruedas delanteras giradas** según el ángulo del servo. Si la posición deja de llegar, se ve en gris con "última posición hace N s".
- El **tramo activo** de la misión (el que va al waypoint actual) se resalta con una línea **naranja punteada** sobre la ruta.
- El mapa **no sigue al vehículo**: el operador lo mueve arrastrando y hace zoom con los botones **+ / −** de la esquina superior derecha del mapa (o con la rueda del ratón).
- Instrumentos: modo, rumbo, velocidad, servo, velocidad de cada rueda trasera y "Waypoint n de m".
- **Simulador**: con *Simular el vehículo* activado, al pulsar *Iniciar misión automática* (Checklist completo) el UGV **recorre la misión cargada**: modelo cinemático Ackermann + guiado *pure pursuit*, con batalla, ángulo máximo, velocidad del servo, crucero, aceleración, frenado, radio de llegada y distancia de anticipación de la pestaña Plataforma UGV. Los GNSS simulados siguen al vehículo.
- En el recuadro *Simulador* de System Health, fila **UGV simulado**: la **velocidad** del UGV simulado (se puede cambiar en marcha) y **Recorrer la misión al simular (sin checklist)**: con esa casilla marcada, el UGV arranca en cuanto se marca *Simular el vehículo* (carga la misión antes). Es solo para simulación: con el vehículo real la misión siempre se inicia desde el Checklist completo.
- Los datos salen de `TelemetriaVehiculo`: hoy los llena el simulador; con MAVLink vendrán de `GLOBAL_POSITION_INT`, `VFR_HUD`, `MISSION_CURRENT`, `UGV_CONTROL_STATUS` y `HEARTBEAT`.

Cambios en el ICD: radio Futaba por **PWM por canal** (sin S.BUS) con detección del failsafe del receptor; contador de **ticks a 100 Hz** capturado al armar cada mensaje (`time_boot_ms = ticks × 10`); mensajes hacia GRIFO a **5 Hz o 1 Hz** (contadores de 20 o 100 ticks); `GRIFO_SENSOR_HEALTH` a 5 Hz.

## Geometría del UGV (v0.10.3)

Medidas reales por defecto: 450 × 285 × 160 mm, batalla 340 mm, vía 233 mm, rueda Ø110 mm (radio 55 mm).
La figura de la pestaña Plataforma UGV (`imagenes/ugv_plano.png`, sin textos de medidas) muestra siempre los valores del
formulario. El botón **?** de la figura abre la lámina completa (`imagenes/ugv_geometria.png`): vista frontal, lateral,
superior y detalle de rueda.

## Pestaña Sintonización (v0.11.0)

Nueva pestaña entre *Plataforma Quadcopter* y *Misión* (orden de trabajo: plataforma → sintonización → misión).
Sirve para afinar los controladores con un **bypass del guiado**: GRIFO manda la consigna (velocidad o ángulo)
directamente al lazo que se prueba.

- **Los PID se mudaron aquí** desde las pestañas de plataforma. Siguen siendo parte de la configuración del vehículo:
  se guardan y cargan con *Guardar… / Cargar…* de Plataforma UGV, viajan en el envío de ganancias (con eco) y los
  protege el mismo panel de **Validar y bloquear / Modo sintonización**.
- **UGV: dos bloques**
  - **Control propulsivo**: PID de velocidad de cada motor (m/s → % PWM). Lazos: las dos ruedas, rueda izquierda o derecha.
  - **Control de dirección (steering)**: PID nuevo (`DIRKP`, `DIRKI`, `DIRKD`, `DIRIMAX`, `DIROMAX`) con su
    **variable controlada** (`DIRVARIABLE`): rumbo ψ (IMU), velocidad de guiñada r (IMU) o ángulo de las ruedas δ.
    Su salida es el ángulo de las ruedas (servo). Las pruebas de rumbo y guiñada piden una *velocidad de avance*.
- **Quadcopter**: un bloque de actitud (rate y ángulo de roll, pitch y yaw).
- **Consigna de prueba**: escalón, rampa, seno, cuadrada o manual (deslizador con "hombre muerto": al soltarlo vuelve a 0),
  con valor inicial, amplitud, periodo y duración. Se recorta a los límites de la pestaña Plataforma.
- **Modos**:
  - *Simulación en GRIFO* (funciona ya): PID discreto a 100 Hz contra un modelo simple del vehículo (motor con zona
    muerta, servo con su velocidad de giro, modelo de bicicleta; actitud del quad). Con *Simular el enlace* la
    consigna llega a la Zynq a 5 Hz o 1 Hz con ~40 ms de retardo, como pasará con el XBee.
  - *Banco* (vehículo real) y *HIL* (Zynq + planta simulada): piden ganancias desbloqueadas, las tres casillas de
    seguridad y el enlace MAVLink (todavía no está en GRIFO; mientras tanto se usa la simulación).
- **Gráficas**: consigna aplicada en la Zynq, medida (lo que tendrá el log de la SD a 100 Hz), puntos de la telemetría
  (lo que llega por el XBee), la prueba anterior en gris para comparar y, abajo, la salida del PID.
- **Métricas** del escalón: sobrepaso, subida 10–90 %, establecimiento ±2 %, error permanente y salida pico (avisa si
  satura). En otras señales, error RMS. Con el vehículo real son aproximadas (telemetría a 5 Hz): **el ajuste fino se
  hace con el log de la SD**. Cada prueba tiene un **número** (`test_id`) que va a la Zynq y al log, y al CSV
  (*Exportar CSV…*), para encontrarla después.
- **■ PARADA** (o tecla **Esc**): detiene la prueba; con el vehículo real enviará fin del bypass + HOLD.

Ganancias por defecto nuevas de los motores (unidades físicas, m/s → %): Kp 60, Ki 300. Si tenías las ganancias del
UGV validadas con una versión anterior, GRIFO las **desbloquea** al abrir (faltaba el PID de dirección): vuelve a
validarlas.

ICD (`mavlink/ICD_GRIFO.md`, sección 4.10) y `grifo.xml`: modo `GRIFO_MODE_TUNING` (4), mensajes
`GRIFO_TUNING_SETPOINT` (42508, GCS → vehículo, 27 B) y `GRIFO_TUNING_STATUS` (42509, vehículo → GCS, 46 B),
enums `GRIFO_TUNING_LOOP` y `GRIFO_TUNING_STATE`, watchdog de 3 periodos, parámetros `DIR*` y nuevo vector de
prueba del CRC de ganancias (`0xA2D0C657`).

## v0.11.1

- El PID de dirección controla el **rumbo fusionado IMU + GPS** (giróscopo a corto plazo, rumbo de avance del GPS a largo plazo): el selector ahora lo dice así.
- ICD, sección 4.10: cómo se fusiona el rumbo, por qué el lazo de rumbo se sintoniza en el suelo avanzando, qué debe guardar el log de la SD (rumbo fusionado, rumbo del GPS, guiñada del giróscopo, sesgo) y el control en cascada rumbo → guiñada.

## v0.12.0 · Orden de la interfaz (1): Comunicaciones

- **Interfaz compacta** en toda la aplicación: letra 1 punto menor y menos espacio entre controles (mismo aspecto
  nativo de macOS / Windows). Así cada pestaña necesita menos desplazamiento. Se puede desactivar con el ajuste
  `interfaz/compacta = false`.
- **Comunicaciones** en dos columnas:
  - izquierda: **Datalink** (puerto, velocidad, perfil de telemetría con su consumo estimado de la UART, IDs MAVLink)
    y **Base RTK** (la casilla del título la activa; sin marcar queda plegada);
  - derecha: **Cámara** (URL del video), **Calidad del enlace** (preparada para heartbeat, paquetes perdidos, caudal,
    RSSI y GRIFO_LINK_STATS) y **Prueba del XBee**.
- **Prueba del XBee con líneas numeradas** (lo que se hacía con RealTerm): envía N líneas `000123 ABCD… 5A` al 90 %
  de la velocidad de la UART. En modo **eco** (XBee remoto con DIN unido a DOUT, o la Zynq devolviendo lo que recibe)
  cuenta perdidas, corruptas, desordenadas y duplicadas y mide el **caudal real** ida y vuelta: es el número que pide
  el ICD (sección 6) para ajustar las frecuencias. En modo **solo envío** se revisa el otro lado a mano.
- El perfil de telemetría usa los nombres del ICD (MÍNIMO / NORMAL / AJUSTE EN MESA); 115200 marcado como valor del
  ICD; se quitó "Dialecto (XML) · Examinar…" (el dialecto va compilado en GRIFO). Todo se recuerda entre sesiones.
- `comunicacioneswidget.ui` ya no se usa (la pestaña se construye en código): se puede borrar.

## v0.12.1 · Orden de la interfaz (2): Plataforma UGV

- Tres columnas, sin desplazamiento: **figura** | dimensiones, geometría y servo | tracción, navegación, seguridad y valores calculados.
- Antes la columna de parámetros tenía scroll y "Seguridad (failsafe)" quedaba oculta; ahora todo se ve a la vez (cabe desde unos 980 × 560 px).
- Las casillas tienen ancho fijo y las etiquetas van alineadas a la derecha: los números quedan juntos a su nombre.
- **v0.12.2:** la figura ocupa todo el alto de la columna izquierda: el resto del recuadro se pinta del azul del plano, con su cuadrícula. En pantallas más bajas (p. ej. 1280 × 720) se reduce sola, sin scroll.
- Los valores calculados y la nota de los PID pasan a la columna derecha.
- No cambia ningún parámetro: los archivos `.json` guardados se cargan igual.

## v0.12.3 · Orden de la interfaz (3): Plataforma Quadcopter

- Misma distribución que el UGV, sin desplazamiento: **figura** | geometría, motores y límites de vuelo | seguridad y valores calculados.
- **Figura nueva**, dibujada a escala con los valores del formulario (vista superior, estilo plano):
  - brazos, motores numerados (orden PX4) y sentido de giro de cada hélice (azul horario, ámbar antihorario);
  - cambia entre **Quad X** y **Quad +**;
  - cota de la diagonal entre motores;
  - si las hélices se tocan, se pintan en rojo y aparece un aviso con los milímetros que faltan.
- **Valores calculados** (nuevo): relación empuje/peso (recomendado ≥ 2), gas aproximado en vuelo estacionario y separación entre puntas de hélices.
- **Cargar… / Guardar…** ahora funcionan (antes no hacían nada) y hay **Valores por defecto**, que también restaura los PID de actitud de la pestaña Sintonización.
- `formulariojson.h`: guardar/cargar compartido por las dos pestañas de plataforma.

## v0.12.4 · Orden de la interfaz (4): Sintonización

- **Sin scroll**: pedía 870 px de alto; ahora cabe en 607 (probado en 1512 × 945 y 1280 × 720). Las gráficas crecen con la ventana.
- Cabecera sin título; la explicación de cada modo pasa al icono **ⓘ** junto a «Modo» (y a la ayuda del combo).
- Panel de bloqueo de ganancias en **una línea** (semáforo · estado · detalle · botón).
- Las ganancias van sin título repetido (el bloque ya dice qué controlador es); «Usar los mismos valores…» pasa a la esquina de la rejilla como **Ambos iguales** / **Pitch = Roll**.
- Consigna de prueba en **dos filas**: lazo y señal (y avance) · inicial, amplitud, periodo y duración.
- Métricas en **una línea** bajo las gráficas (la explicación de cada métrica y la nota de simulación, en su ayuda).
- Gráficas: título y leyenda en la misma línea si caben, y menos marcas en el eje Y cuando la gráfica es baja.
- Detalle técnico: un texto con ajuste de línea dentro de una pestaña con scroll hace que Qt use el alto *preferido* y no el mínimo; por eso las métricas ya no ajustan línea.

## v0.12.5 · Orden de la interfaz (5): Misión

- **El mapa ocupa toda la columna izquierda.** Se quitan las flechas ▲▼◀▶ (el mapa se mueve arrastrándolo) y la fila «ZOOM».
- **Controles flotantes sobre el mapa**, oscuros y semitransparentes (ya con la paleta del tema oscuro):
  capa del mapa arriba a la derecha, zoom **+ / −** abajo a la derecha y coordenadas del cursor abajo a la izquierda.
- Panel derecho **«Waypoints»** más estrecho (400 px con el UGV, 600 px con el dron, que tiene más columnas).
- Tabla: latitud y longitud se reparten el ancho (antes la última columna ocupaba casi todo) y filas más compactas.
- Botones dentro del panel: *Borrar / Limpiar*, *Abrir / Guardar* y, al final, junto al estado del envío, **Enviar al vehículo** destacado.

## v0.12.6 · Orden de la interfaz (6): System Health

- Abajo, **dos columnas**: *Eventos de los sensores* (crece con la ventana; antes tenía un máximo de 6 líneas y sobraba espacio) | *Simulador* compacto, una idea por fila.
- La nota sobre GRIFO_SENSOR_HEALTH y los timeouts pasa a la ayuda del icono **ⓘ** de «Sensores conectados».
- La línea de la base RTK ya no ajusta línea (se recorta si no cabe; el texto completo, en su ayuda).
- Sin scroll en 1512 × 945 ni en 1280 × 720.

## v0.12.7 · Orden de la interfaz (7): Checklist

- **Dos columnas**: a la izquierda lo que se verifica (*sistema* y *operador*); a la derecha el resultado.
- Nuevo recuadro **Inicio de la misión**: barra de progreso («8 de 14 verificados»), lo que **falta** en una lista (un punto por línea, antes era una frase larga) y el botón **Iniciar misión automática**.
- *Eventos del checklist* crece con la ventana (antes, máximo 6 líneas).
- Los detalles de cada punto van en una línea (texto completo en la ayuda). Sin scroll en 1512 × 945 ni en 1280 × 720.

## v0.12.8 — Operación con el mapa como protagonista

- El mapa ocupa todo el centro. Desaparece la columna «Instrumentos» de la izquierda.
- Columna derecha (340 px): mini System Health, **Telemetría** en tarjetas con números grandes
  (Rumbo, Velocidad y, según el vehículo, Dirección/Ruedas del UGV o Roll/Pitch del dron) y Cámara (16:9).
- El resumen GNSS repetido se quitó: ya lo muestra el mini System Health.
- Botones de zoom del mapa con el estilo oscuro flotante de la pestaña Misión.
- Barra inferior: mandos de la misión y una **barra de progreso por waypoints**.

## v0.12.9 — Gráficas más legibles

- **Doble clic** sobre una gráfica: ocupa toda la pestaña; otro doble clic y vuelven las seis.
- Eje Y con **alto mínimo** por gráfica (rumbo 10°, velocidad 0,5 m/s, XTE 1 m…): con la señal
  estable, el ruido ya no parece una oscilación enorme.
- Menos rayas en el eje Y cuando la gráfica es bajita; la última etiqueta de tiempo ya no se corta.
- Aviso ámbar **● DATOS SIMULADOS** mientras el modo demostración está activo.
- Gráficas más juntas (menos espacio entre ellas).

## v0.13.0 — Cámara con video real

- La pestaña **Cámara** reproduce el video de la URL configurada en Comunicaciones
  (RTSP, HTTP/MJPEG o un archivo de prueba), con **Qt Multimedia**.
  - Si tu Qt no trae el módulo, GRIFO compila igual y la pestaña avisa. Para instalarlo:
    *Qt Maintenance Tool → Add or remove components → Qt 6.x → Additional Libraries → Qt Multimedia*,
    y luego en Qt Creator **Build → Run CMake**.
- **HUD** sobre el video (se puede ocultar): modo del vehículo, hora, rumbo, velocidad y waypoint;
  en rojo si la telemetría está vieja.
- **Capturar imagen**: guarda un PNG en *Imágenes/GRIFO* (con el HUD si está visible).
- **Pantalla completa** con el botón o con doble clic; **Esc** para salir.
- Estado con colores de estado: gris desconectada, ámbar conectando, verde en vivo (resolución y fps),
  rojo error o "sin imagen hace N s" (vigilancia de 8 s).
- La miniatura de la pestaña **Operación** muestra el mismo video.

## v0.13.1 — SLAM con controles sobre el mapa

- El mapa ocupa toda la pestaña; la línea de leyenda de abajo desapareció.
- Paneles oscuros flotantes: **escala** automática (50 cm, 1 m, 2 m, 5 m…) abajo a la izquierda y
  **leyenda** con muestras de color abajo a la derecha.
- Botones **+ / −** y **⌖ centrar en el UGV** (vuelve a seguirlo) arriba a la derecha.
- Al arrastrar el mapa ya no salta la vista; el zoom con botones acerca sobre el centro.
- Fondo fuera de la cuadrícula con el color del tema oscuro, y aviso ámbar **● DATOS SIMULADOS**.

## v0.14.0 — Tema oscuro y navegación nueva (según los mockups)

- **Tema oscuro** con la paleta acordada (módulo `tema.h/.cpp`): paleta de Qt + hoja de estilo global.
  Cian solo para navegación, foco y acciones principales; verde/ámbar/rojo/azul solo para estados.
  Los colores fijos del código pasaron a roles (`Tema::hex(Tema::Ok)`, `Tema::Error`...).
- **Tema claro** disponible en el menú *GRIFO → Tema oscuro* (desmarcar); se aplica al reiniciar.
- **Barra superior**: emblema del grifo, GRIFO, subtítulo y estados en vivo de **Datalink**, **GNSS**
  (mejor receptor, modo y satélites) y **Batería** (voltaje del vehículo).
- **Menú lateral con 5 secciones**; las 11 pestañas quedan agrupadas:
  - Preparación: Comunicaciones · Plataforma UGV · Plataforma Quadcopter · Sintonización
  - Planificación: Misión
  - Verificación: System Health · Checklist
  - Vuelo: Operación · Cámara
  - Análisis: Gráficas · SLAM
  En pantallas estrechas (< 1450 px) el menú lateral muestra solo los iconos.
- **Pantalla de acceso** nueva sobre la imagen de presentación, con el formulario oscuro y el botón cian.
- Iconos de línea dibujados en código (sin archivos ni módulos extra).

## Paleta del tema oscuro (aplicada en v0.14.0)

| Uso | Color |
|---|---|
| Fondo principal (azul carbón) | `#111820` |
| Paneles (gris azulado oscuro) | `#1A2530` |
| Superficies elevadas y campos | `#222F3A` |
| Bordes y separadores (gris pizarra) | `#34434F` |
| Texto principal (blanco frío) | `#E6EDF2` |
| Texto secundario (gris azulado) | `#9BAAB5` |
| Acento de interfaz (cian moderado) | `#36B8C4` |
| Selección activa (cian profundo) | `#176A73` |

Estados (solo para estados, nunca para navegación): normal/conectado `#48B881`, precaución `#E9B44C`, error/crítico `#E56B6F`, información `#6FA8DC`.

Reglas: el cian se reserva para navegación, foco y acciones seleccionadas. En el mapa, controles y paneles oscuros para que la cartografía sea el centro. Paneles con el mismo fondo base y bordes sutiles, sin tarjetas de colores distintos por grupo.
