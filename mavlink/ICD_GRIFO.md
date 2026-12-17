# GRIFO · Documento de interfaz (ICD) GCS ↔ vehículo

Contrato entre la estación de control **GRIFO** (Qt) y el software del vehículo (**Zynq**: PS + PL).
Si algo de aquí cambia, se cambia **primero aquí y en `grifo.xml`**, y después en los dos lados.

| | |
|---|---|
| Protocolo | MAVLink **2** (obligatorio: los IDs propios son > 255) |
| Dialecto | `grifo.xml` (incluye `common.xml`) · versión 1 |
| Enlace | XBee-PRO 900HP en modo transparente · UART 115200 8N1 |
| Orden de bytes | little-endian (igual que el ARM de la Zynq: no hay que convertir nada) |
| Base de tiempo | **Ticks de 100 Hz** (10 ms) del IP **`MAINLOOP_COUNTER`** de la PL, que leen las dos CPU. Se captura al armar cada mensaje (ver 4.6) |
| Frecuencias hacia GRIFO | Cada mensaje periódico sale a **5 Hz o 1 Hz**, según el perfil que elija el operador (ver 4.9) |
| Librerías | `c/` (Zynq y GRIFO) y `python/` (emulador y pruebas), generadas con `./generar_mavlink.sh` |

## 1. Nodos e identificadores

| Nodo | sysid | compid | Notas |
|---|---|---|---|
| GRIFO (GCS) | 255 | 190 (`MAV_COMP_ID_MISSIONPLANNER`) | Envía HEARTBEAT a 1 Hz: el vehículo lo usa para su failsafe de enlace |
| UGV | 1 | 1 (`MAV_COMP_ID_AUTOPILOT1`) | HEARTBEAT.type = `MAV_TYPE_GROUND_ROVER` (10) |
| Quadcopter(s) | 2, 3, … | 1 | HEARTBEAT.type = `MAV_TYPE_QUADROTOR` (2). Enjambre: un sysid distinto por vehículo |
| RPi4 (SLAM) | mismo sysid que su vehículo | 191 (`MAV_COMP_ID_ONBOARD_COMPUTER`) | Solo si habla MAVLink; la Zynq reenvía sus mensajes |

GRIFO elige el perfil de sensores (UGV / Quadcopter) a partir de `HEARTBEAT.type`.

**Dos detalles de MAVLink 2 para la Zynq:**
- Los bytes en cero **al final** del payload no se envían (truncado). Es normal que un mensaje mida menos que su máximo; la librería lo maneja sola.
- Cada paquete lleva un número de secuencia (0–255). Saltos en la secuencia = paquetes perdidos. GRIFO mide así la bajada; la Zynq mide la subida y la informa en `GRIFO_LINK_STATS`.

## 2. Qué mensajes usa cada pestaña

| Pestaña | Bajada (vehículo → GRIFO) | Subida (GRIFO → vehículo) |
|---|---|---|
| **Comunicaciones** | HEARTBEAT, `GRIFO_LINK_STATS`, RADIO_STATUS (si la radio lo genera), TIMESYNC, GPS_RAW_INT (`fix_type` 5/6 = RTK float/fixed) | HEARTBEAT (1 Hz), TIMESYNC, PARAM_SET `TELEMPROFILE`, **GPS_RTCM_DATA** (correcciones de la base RTK, futuro) |
| **Plataforma UGV / Quadcopter** | PARAM_VALUE (eco), `GRIFO_GAIN_LOCK_STATUS` | PARAM_SET, PARAM_REQUEST_LIST ("Leer del UGV"), `GRIFO_GAIN_LOCK` |
| **Sintonización** (PID de propulsión y de dirección del UGV; actitud del quad) | `GRIFO_TUNING_STATUS`, PARAM_VALUE (eco de las ganancias), `GRIFO_GAIN_LOCK_STATUS`, HEARTBEAT (modo TUNING) | `GRIFO_TUNING_SETPOINT` (bypass del guiado), PARAM_SET de ganancias, `GRIFO_GAIN_LOCK`, `MAV_CMD_DO_SET_MODE` (TUNING / HOLD) |
| **Misión** | MISSION_REQUEST_INT, MISSION_ACK, MISSION_COUNT + MISSION_ITEM_INT (relectura = eco), HOME_POSITION | MISSION_COUNT, MISSION_ITEM_INT, MISSION_REQUEST_LIST, MISSION_REQUEST_INT |
| **System Health / Checklist** | `GRIFO_SENSOR_HEALTH`, SYS_STATUS (batería), GPS_RAW_INT (M9N) y GPS2_RAW (ZED-F9P): fix, satélites, incertidumbre, edad de la corrección; `GRIFO_GNSS_SELECT`, **GPS_GLOBAL_ORIGIN** (origen WP0), `GRIFO_GAIN_LOCK_STATUS`, PARAM_VALUE / MISSION_* (ecos) | envíos de waypoints y parámetros, `GRIFO_GAIN_LOCK` (QUERY) |
| **Operación** (icono del vehículo: `GLOBAL_POSITION_INT` lat/lon/`hdg`; tramo activo: `MISSION_CURRENT.seq`) | HEARTBEAT (modo, armado), GLOBAL_POSITION_INT, ATTITUDE, VFR_HUD, GPS_RAW_INT, GPS2_RAW, `GRIFO_GNSS_SELECT`, SYS_STATUS, MISSION_CURRENT, MISSION_ITEM_REACHED, NAV_CONTROLLER_OUTPUT, SERVO_OUTPUT_RAW, `UGV_CONTROL_STATUS`, STATUSTEXT, COMMAND_ACK | COMMAND_LONG: `MAV_CMD_DO_SET_MODE` (Manual/Auto/Hold/RTL), `MAV_CMD_COMPONENT_ARM_DISARM`, `MAV_CMD_MISSION_START`, `MAV_CMD_DO_PAUSE_CONTINUE` |
| **Gráficas** | `UGV_CONTROL_STATUS`, `UAV_ATTITUDE_CONTROL_STATUS`, ATTITUDE, SERVO_OUTPUT_RAW | PARAM_SET `TELEMPROFILE` = AJUSTE_MESA |
| **Cámara** | — | — (el video **no** va por el XBee: enlace aparte desde la RPi4) |
| **SLAM** | LOCAL_POSITION_NED (pose), OBSTACLE_DISTANCE (resumen del lidar, opcional) | — (el mapa completo **no** cabe en el XBee: va por WiFi desde la RPi4) |
| **Datalogger (Pico)** | `UGV_CONTROL_STATUS`, `GRIFO_TIME_SYNC` y el resto, a la frecuencia alta del log (hasta 50 Hz, por su UART de 230400; **no** por el XBee) | — |

## 2b. Mensajes estándar de MAVLink que usa GRIFO

No están en `grifo.xml` porque ya existen en MAVLink: `grifo.xml` incluye `common.xml` → `standard.xml` → `minimal.xml`, y la librería generada los trae igual (por ejemplo `mavlink_msg_heartbeat_pack()`). Cuentan para el enlace como cualquier otro mensaje.

| ID | Mensaje | Dirección | Bytes en el enlace | Frecuencia (NORMAL) | Para qué |
|---:|---|---|---:|---|---|
| **0** | **`HEARTBEAT`** | **UGV → GCS** | **21** | **1 Hz, siempre (en todos los perfiles)** | **Latido del vehículo:** `type` = 10 (rover), `autopilot` = 0, `base_mode` (armado = +128), `custom_mode` = `GRIFO_MODE`, `system_status` (STANDBY / ACTIVE / CRITICAL / EMERGENCY). GRIFO marca «Sin enlace» tras 3 s sin recibirlo |
| **0** | **`HEARTBEAT`** | **GCS → UGV** | **21** | **1 Hz, siempre** | **Latido de GRIFO:** `type` = 6 (GCS), `autopilot` = 8. Pone el bit 0 (XBEE) de SENSOR STATUS; sin él durante `FSDATALINK` (2 s) en AUTO o TUNING → HOLD |
| 0 | `HEARTBEAT` | RPi4 → Zynq (UART, no va a tierra) | 21 | 1 Hz | `type` = 18 (computador a bordo), compid 191. Pone el bit 5 (RPI) |
| 1 | `SYS_STATUS` | UGV → GCS | 55 | 1 Hz | Batería: voltaje, corriente, % |
| 24 | `GPS_RAW_INT` | UGV → GCS | 64 | 1 Hz | GPS M9N: fix, lat/lon, satélites, precisión |
| 30 | `ATTITUDE` | UGV → GCS | 40 | 5 Hz | Roll, pitch y rumbo fusionado |
| 33 | `GLOBAL_POSITION_INT` | UGV → GCS | 40 | 5 Hz | Posición y `hdg` fusionado |
| 36 | `SERVO_OUTPUT_RAW` | UGV → GCS | 49 | 1 Hz | PWM de los motores y del servo |
| 42 | `MISSION_CURRENT` | UGV → GCS | 30 | 1 Hz | Waypoint actual |
| 49 | `GPS_GLOBAL_ORIGIN` | UGV → GCS | 32 | al fijarse y cada 5 s | Origen WP0 de la tierra plana (4.2b) |
| 62 | `NAV_CONTROLLER_OUTPUT` | UGV → GCS | 38 | 1 Hz | Rumbo de referencia, distancia, error transversal |
| 65 | `RC_CHANNELS` | UGV → GCS | 54 | 1 Hz | Canales CH1–CH6 de la Futaba |
| 74 | `VFR_HUD` | UGV → GCS | 32 | 1 Hz | Velocidad, rumbo, acelerador |
| 111 | `TIMESYNC` | ↔ | 30 | cada 5 s | Latencia del enlace |
| — | `PARAM_*`, `MISSION_*`, `COMMAND_LONG` / `COMMAND_ACK`, `STATUSTEXT` | ↔ | — | por evento | Parámetros y ganancias, misión, comandos y avisos (ver sección 4) |

**Cómo los rellena el UGV** (GRIFO_Zynq, `sdk/src/cpu1/main_cpu1.c`; probado con `sdk/test/test_telemetria_cpu1.c`). Medido: 5 Hz = 188 B y 1 Hz = 393 B → **≈ 1,3 kB/s, el 12 % de la UART** a 115200 (los ceros del final no se envían).
- `GLOBAL_POSITION_INT`: posición y altitud del GPS, `vx`/`vy` desde la velocidad y el `cog` (0 parado), `hdg` = rumbo fusionado (65535 sin rumbo válido), `relative_alt` = 0.
- `SERVO_OUTPUT_RAW`: `servo1` motor izquierdo y `servo2` derecho como 1500 ± 5 µs por % de PWM (1000 = −100 %, 2000 = +100 %); `servo3` = pulso del servo de dirección en µs.
- `GPS_GLOBAL_ORIGIN`: `latitude`/`longitude` = WP0 (1e-7 °), `altitude` = altitud MSL media (mm), `time_usec` = hora UTC de la última época usada. No se envía hasta que el UGV fija el origen (4.2b).
- `MISSION_CURRENT`: `seq` = WP actual, `total` = ítems con Home, `mission_state` 1 sin misión · 2 sin empezar · 3 en curso (AUTO) · 4 pausada · 5 completa, `mission_id` = CRC de la misión.
- `NAV_CONTROLLER_OUTPUT`: `nav_bearing` = rumbo de referencia, `target_bearing` = rumbo al WP, `wp_dist`, `aspd_error` = v_ref − v, `xtrack_error`.
- `RC_CHANNELS`: CH1–CH6; `rssi` 0 con la radio perdida y 255 (desconocido) si no.
- `VFR_HUD`: `airspeed` = velocidad de los encoders, `groundspeed` = la del GPS, `heading` = rumbo fusionado, `throttle` = media de |PWM|.
- `GRIFO_SENSOR_HEALTH`: el bit 0 (XBee) lo pone la CPU1 con el HEARTBEAT de GRIFO; `present` = XBee, GPS, IMU, RC, encoders y batería, más el F9P en cuanto llegan sus tramas.
- `TIMESYNC`: el UGV responde a cada petición de GRIFO (`tc1` = 0) con su reloj en ns (resolución de 10 ms).
- `GRIFO_LINK_STATS`: perdidos = saltos en la secuencia de GRIFO; `rx_crc_errors` = paquetes con CRC mal; `tx_buffer_peak` = ocupación máxima del anillo de salida (4 KB) en el último segundo; si un mensaje no cabe se descarta entero (`tx_dropped`).
- Aún no: los perfiles (MÍNIMO), `GRIFO_GAIN_LOCK_STATUS.crc32_current` (llega con el bloqueo de ganancias) y el HEARTBEAT de la RPi4.

## 3. Mensajes propios (`grifo.xml`)

| ID | Mensaje | Dirección | Bytes en el enlace | Frecuencia (perfil NORMAL) | Para qué |
|---:|---|---|---:|---|---|
| 42500 | `UGV_CONTROL_STATUS` | vehículo → GCS | 79 | 5 Hz | Referencias comandadas y medidas en el mismo instante (velocidad, rumbo, guiñada, ruedas), salidas de los PID, servo, origen de las referencias + tick/subtick |
| 42501 | `GRIFO_TIME_SYNC` | vehículo → GCS | 32 | 1 Hz | Hora UTC del PPS + tick/subtick capturados en el PPS |
| 42502 | `GRIFO_SENSOR_HEALTH` | vehículo → GCS | 69 | 5 Hz (1 Hz en MÍNIMO) | System Health: palabra SENSOR STATUS de 16 bits, sensores instalados y tramas OK / con error por sensor |
| 42503 | `GRIFO_GAIN_LOCK` | GCS → vehículo | 35 | bajo demanda | Bloquear / desbloquear / consultar ganancias |
| 42504 | `GRIFO_GAIN_LOCK_STATUS` | vehículo → GCS | 41 | eco + al cambiar + 1 Hz | Estado del bloqueo y CRC de las ganancias |
| 42505 | `GRIFO_LINK_STATS` | vehículo → GCS | 31 | 1 Hz | Calidad del enlace vista desde el vehículo |
| 42506 | `UAV_ATTITUDE_CONTROL_STATUS` | vehículo → GCS | 72 | 5 Hz | Control de actitud del quad (futuro) |
| 42507 | `GRIFO_GNSS_SELECT` | vehículo → GCS | 21 | 1 Hz | Receptor GNSS en uso para navegar y diferencia entre M9N y ZED-F9P |
| 42508 | `GRIFO_TUNING_SETPOINT` | GCS → vehículo | 27 | 5 Hz o 1 Hz, solo durante una prueba | Consigna directa a un lazo de control (bypass del guiado) |
| 42509 | `GRIFO_TUNING_STATUS` | vehículo → GCS | 46 | 5 Hz o 1 Hz, solo en modo TUNING | Consigna aplicada, medida y salida del PID del lazo en prueba |
| 42510 | `UGV_CONFIG_GEOMETRY` | GCS → vehículo y eco | 41 | bajo demanda | Configuración UGV 1/4: dimensiones, radio de rueda, batalla, vía, encoder y reducción (ver 4.11) |
| 42512 | `UGV_CONFIG_STEERING` | GCS → vehículo y eco | 42 | bajo demanda | Configuración UGV 2/4: ángulos, BIAS, velocidad y PWM del servo, invertir el servo |
| 42513 | `UGV_CONFIG_DRIVE` | GCS → vehículo y eco | 45 | bajo demanda | Configuración UGV 3/4: velocidades, aceleración, frenado, guiado, declinación, PWM máximo en MANUAL, invertir motores, diferencial, PID en MANUAL |
| 42514 | `UGV_CONFIG_SAFETY` | GCS → vehículo y eco | 42 | bajo demanda | Configuración UGV 4/4: failsafe de datalink y de radio, batería (celdas, capacidad, voltajes por celda) y voltaje nominal del motor |
| 42511 | `QUADROTOR_CONFIG_PLATFORM` | GCS → vehículo y eco | 66 | bajo demanda | Configuración completa del Quadcopter en un paquete, con eco (ver 4.11) |

Cambios respecto a lo definido antes: `UGV_TIME_SYNC` → **`GRIFO_TIME_SYNC`** y `UGV_SENSOR_HEALTH` → **`GRIFO_SENSOR_HEALTH`** (los usan los dos vehículos; mismos IDs y mismos campos de tiempo). `GRIFO_SENSOR_HEALTH` ahora también cuenta tramas con error (`frames_err`) y dice qué sensores hay (`present`).

**SENSOR STATUS (16 bits) e índices de `GRIFO_SENSOR_HEALTH`.** El mismo orden sirve para tres cosas: el bit n de `status` (el sensor n recibe datos válidos dentro de su timeout, lo decide la Zynq), el bit n de `present` (INSTALADOS: GRIFO muestra en gris "No instalado" los que tengan 0 y no los cuenta para el semáforo general) y la posición n de `frames_ok` / `frames_err`.

| Bit / índice | UGV (`GRIFO_UGV_SENSOR`) | Se pone a 1 si… | Timeout | Quadcopter (`GRIFO_UAV_SENSOR`) |
|---:|---|---|---|---|
| 0 | **XBEE**: recepción de datos del XBee | llegó un paquete MAVLink válido de GRIFO (`HEARTBEAT` cada 1 s) | `FSDATALINK` (2 s) | XBEE |
| 1 | **GPS**: UART del M9N | llegó una frase NMEA válida | 1.5 s | GPS |
| 2 | **IMU**: UART de la IMU Yahboom CMP10A | llegó una trama válida | 1.0 s | IMU |
| 3 | **RC**: canal de modo de la radio | hay pulso válido en el canal de modo y la radio no está en failsafe | `FSRC` (1 s) | RC |
| 4 | **DGPS**: UART del ZED-F9P, **opcional** | llegó una frase válida (0 e INSTALADOS = 0 mientras no esté) | 1.5 s | DGPS, opcional |
| 5 | **RPI**: UART de la Raspberry Pi 4 | llegó su `HEARTBEAT` | 2.0 s | Barómetro (I²C) |
| 6 | **ENC_R**: encoder de la rueda derecha | cuenta con el motor en marcha, o el motor está parado | 0.5 s | BAT (batería) |
| 7 | **ENC_L**: encoder de la rueda izquierda | igual que ENC_R | 0.5 s | reserva |
| 8 | **BAT**: UART de la Pico con el INA226 (ficha 10.7) | llegó una trama `$BAT` válida con estado 0 (INA226 respondiendo) | 1.0 s | libre |
| 9–15 | libres (lidar, base F9P…) | — | — | libres |

**16 bits desde la v0.16.0.** `status` y `present` son `uint16_t` y `frames_ok` / `frames_err` tienen 16 posiciones, para que la batería (bit 8) y futuros sensores tengan sitio. Con MAVLink 2 los ceros finales de `frames_err` (posiciones 9–15, sin usar) no viajan: el mensaje ocupa **69 B** en el enlace (antes 50).

Ejemplo: `status = 0x01EF` = todo bien salvo el DGPS (bit 4), que no está instalado.

## 4. Protocolos

### 4.1 Parámetros con eco (plataforma, ganancias, límites)

```
GRIFO                                   Vehículo
  │── PARAM_SET  PIDLKP = 1.25 ─────────▶│  ¿existe? ¿en rango? ¿ganancias desbloqueadas?
  │◀──────── PARAM_VALUE PIDLKP = 1.25 ──│  responde SIEMPRE con lo que QUEDÓ guardado
  │  compara: 1.25 == 1.25 → OK          │
```
- El vehículo **siempre** responde `PARAM_VALUE` con el valor que tiene guardado **después** de procesar el `PARAM_SET`.
- Si rechaza el cambio (fuera de rango, ganancias bloqueadas), responde con el valor **anterior**: GRIFO ve un eco distinto y marca el envío en rojo. Además envía un `STATUSTEXT` con el motivo.
- Los valores viajan en float32; GRIFO compara exactamente en float32.
- `PARAM_REQUEST_LIST` → el vehículo envía todos sus parámetros (botón "Leer del UGV").

**Implementación en el UGV** (`GRIFO_Zynq/sdk/src/cpu0/config_cpu0.c`): una tabla de 55 parámetros (las 16 ganancias, la plataforma, los límites, la seguridad, `LOG_HZ` y `VOLTMIN`) con su rango y valor por defecto (sección 7).
- **Ganancias:** solo con el bloqueo en UNLOCKED; se pueden cambiar armado en TUNING para sintonizar.
- **Plataforma, límites y seguridad:** solo en HOLD y desarmado. También se comprueba la coherencia entre campos: `PWMMIN < PWMCENTRO < PWMMAX`, `VCELDAAVISO > VCELDACRIT > VCELDAHOLD`, `CELDAS` 0, 3 o 6, `MOTORVNOM` 0 o de 3 a 48, `ANGULOIZQ/DER ≤ ANGULOMAX`.
- **`LOG_HZ`** (10, 20, 50 o 100) se cambia en cualquier momento.
- Un nombre desconocido solo recibe el aviso (evento 18), sin `PARAM_VALUE`. `PARAM_REQUEST_LIST` se envía a 2 parámetros por tick (≈ 0,3 s), con reintento si la cola está llena; `PARAM_REQUEST_READ` acepta nombre o índice.
- `MOTORVNOM` vale 0 por defecto (sin compensación del PWM), porque los motores van por el LM2596 de 12 V.

### 4.2 Misión con eco por relectura

```
GRIFO                                   Vehículo
  │── MISSION_COUNT (n = WP + Home) ────▶│
  │◀──────────── MISSION_REQUEST_INT 0 ──│
  │── MISSION_ITEM_INT 0 (Home) ────────▶│   … se repite para cada seq …
  │◀────────── MISSION_ACK (ACCEPTED) ───│
  │                                      │
  │── MISSION_REQUEST_LIST ─────────────▶│   relectura = el ECO
  │◀──────────────────── MISSION_COUNT ──│
  │── MISSION_REQUEST_INT 0 ────────────▶│
  │◀──────────── MISSION_ITEM_INT 0 ─────│   GRIFO compara x, y, z con lo enviado
  │── MISSION_ACK ──────────────────────▶│
```
- Es el protocolo **estándar** de misión de MAVLink en las dos direcciones (también sirve para depurar con otras herramientas).
- `seq 0` = Home. Cada ítem: `command = MAV_CMD_NAV_WAYPOINT` (16), `x = lat·1e7`, `y = lon·1e7`, `z` = altura (float), `param2` = radio de llegada (`RADIOWP`), `autocontinue = 1`.
- `frame`: UGV → `MAV_FRAME_GLOBAL_INT` con `z = 0`; Quadcopter → `MAV_FRAME_GLOBAL_RELATIVE_ALT_INT`, `z` = altura sobre el terreno de Home.
- Una misión de 20 WP son ~2.8 kB en total (ida + relectura): menos de un segundo de enlace.
- **En el UGV** (GRIFO_Zynq `sdk/src/cpu0/mision_cpu0.c`): la misión nueva se guarda aparte y **solo se copia al terminar** (todo o nada); si algo falla, se queda la anterior. Si un ítem no llega en **1 s**, se vuelve a pedir; tras **3 reintentos** la subida se cancela (`MISSION_ACK` `OPERATION_CANCELLED` + evento 18). Un ítem repetido o adelantado hace que se pida otra vez el que toca.
- **Rechazos** (`MISSION_ACK`): en AUTO o RTL `DENIED` (+ evento 18); más de `MAX_WP` ítems `NO_SPACE`; frame distinto de 5/6 `UNSUPPORTED_FRAME`; comando distinto de 16 `UNSUPPORTED`; lat/lon fuera de rango o 0 `INVALID_PARAM5_X`/`6_Y`; radio de llegada fuera de 0–100 m `INVALID_PARAM2`. `MISSION_COUNT` con n = 0 o `MISSION_CLEAR_ALL` borran la misión.
- Al aceptar: CRC-32 de la misión (el mismo de `$GUMIS`) y waypoint actual = 1. Sin misión (Home + 1 WP como mínimo) no se puede entrar en AUTO.

### 4.2b Origen WP0 (tierra plana)

El guiado y la navegación trabajan en metros: **x = norte, y = este desde WP0**, con la aproximación de tierra plana (radio 6 371 000 m y `cos(lat)` del origen). Basta para trabajar a **menos de ~1 km del origen**. Los waypoints y Home siguen viajando en LLA (4.2), así que el origen no los mueve en el mapa.

**Lo fija el propio UGV**, con la primera posición GPS válida y estable (GRIFO_Zynq `sdk/src/cpu0/origen_cpu0.c`):

| Paso | Regla |
|---|---|
| Época válida | Fix 3D o mejor, **≥ 6 satélites** (el mínimo del Checklist) y **HDOP ≤ 2** |
| Estabilidad | **10 épocas seguidas** válidas (2 s con el M9N a 5 Hz). Una época mala reinicia la cuenta |
| Valor | WP0 = **media** de esas 10 épocas (lat, lon y altitud) |
| Después | **No cambia hasta reiniciar la Zynq**: la ruta nunca salta a mitad de misión |
| Aviso | Evento 21 `E21 Origen WP0 4.6097123 -74.0817123` (`STATUSTEXT` y `$GUEVT`) |
| A GRIFO | `GPS_GLOBAL_ORIGIN` al fijarse y luego **cada 5 s**, para que lo reciba también un GRIFO que se conecte más tarde |

- **AUTO y RTL lo exigen**: sin origen, `COMMAND_ACK` DENIED + evento 18 «Sin origen WP0: espera al GPS».
- **En GRIFO**: punto «Origen WP0 fijado por el vehículo» del Checklist (verde cuando ha llegado `GPS_GLOBAL_ORIGIN` en los últimos 15 s) y una cruz **WP0** en los mapas.
- Hoy lo fija el M9N (`fuente` = 1). Cuando llegue el ZED-F9P se decidirá si lo fija él en RTK fixed.

### 4.3 Bloqueo de ganancias (modo sintonización)

```
GRIFO                                    Vehículo (desarmado)
  │── GRIFO_GAIN_LOCK UNLOCK ────────────▶│  estado = UNLOCKED (acepta PARAM_SET de ganancias)
  │◀───── GRIFO_GAIN_LOCK_STATUS UNLOCKED ─│
  │   … sintonización: PARAM_SET con eco …
  │── GRIFO_GAIN_LOCK LOCK crc "GRIFO-Q1"▶│  calcula SU crc; si coincide → LOCKED y lo guarda en flash
  │◀───── GRIFO_GAIN_LOCK_STATUS LOCKED ───│  (si no coincide → sigue UNLOCKED: GRIFO lo ve en el eco)
```

**Cómo se calcula el CRC (igual en los dos lados):** CRC-32 estándar (el de zlib / Ethernet: polinomio 0xEDB88320 reflejado, inicio 0xFFFFFFFF, XOR final 0xFFFFFFFF) sobre, para cada parámetro del bloque **Ganancias** en orden alfabético de `param_id`: los 16 bytes del `param_id` (rellenos con bytes 0) + los 4 bytes del valor en float32 little-endian.

**Vector de prueba** (ganancias por defecto del UGV desde v0.20.3: 16 parámetros —motores y dirección—, 320 bytes, con `PIDLIMAX` = `PIDRIMAX` = 100, `DIRKI` = 0.5 y `DIRIMAX` = 3): `CRC = 0xA2D0C657`. Los primeros 20 bytes son `DIRIMAX` + 9 bytes 0 + float32(3.0) = `44 49 52 49 4d 41 58 00 00 00 00 00 00 00 00 00 00 00 40 40`. (Valores anteriores: `0xA3A8F8E3` en v0.20.2 y `0xD3A3470D` hasta v0.20.1.)

```c
uint32_t crc32_grifo(const uint8_t *d, size_t n) {   /* mismo resultado que zlib.crc32 */
    uint32_t c = 0xFFFFFFFFu;
    for (size_t i = 0; i < n; ++i) {
        c ^= d[i];
        for (int k = 0; k < 8; ++k) c = (c >> 1) ^ (0xEDB88320u & (0u - (c & 1u)));
    }
    return c ^ 0xFFFFFFFFu;
}
```

**Implementación en el UGV:** el vehículo recalcula su CRC en cada cambio de ganancia (`crc32_current`, va en el `GRIFO_GAIN_LOCK_STATUS` de 1 Hz). LOCK y UNLOCK solo desarmado; con el CRC distinto se queda en UNLOCKED y avisa con el evento 18. Al bloquear guarda el `platform_id` recibido. El vector de prueba `0xA2D0C657` se comprueba en `sdk/test/test_config_cpu0.c`. Falta guardarlo en la flash / SD.

### 4.4 Modos, armado e inicio de misión

Modos (`GRIFO_MODE`): 0 MANUAL, 1 HOLD, 2 AUTO, 3 RTL, **4 TUNING** (sintonización, ver 4.10).

| Acción en GRIFO | Mensaje | Respuesta |
|---|---|---|
| Manual / Automático / Hold / RTL | COMMAND_LONG `MAV_CMD_DO_SET_MODE`: param1 = 1 (`CUSTOM_MODE_ENABLED`), param2 = `GRIFO_MODE` | COMMAND_ACK; el modo se ve en `HEARTBEAT.custom_mode` |
| Armar / desarmar | COMMAND_LONG `MAV_CMD_COMPONENT_ARM_DISARM` (param1 = 1/0) | COMMAND_ACK; `HEARTBEAT.base_mode` bit `SAFETY_ARMED` |
| ▶ Iniciar misión | COMMAND_LONG `MAV_CMD_MISSION_START` | COMMAND_ACK |
| Pausar / continuar | COMMAND_LONG `MAV_CMD_DO_PAUSE_CONTINUE` (param1 = 0/1) | COMMAND_ACK |

Si el vehículo rechaza un comando responde `COMMAND_ACK` con `MAV_RESULT_DENIED` **y** un `STATUSTEXT` que diga por qué (p. ej. "AUTO: ganancias no bloqueadas").

### 4.5 System Health

La Zynq suma 1 en `frames_ok[i]` por cada trama válida del sensor i, y en `frames_err[i]` por cada trama con error. GRIFO marca rojo un sensor cuyo `frames_ok` no cambia durante su timeout (mínimo 2 mensajes: 0.4 s a 5 Hz, 2 s a 1 Hz). Con `frames_err` se ve un bus con ruido aunque el sensor siga "vivo".

**Radio Futaba sin S.BUS (PWM por canal).** La PCB ya fabricada lee cada canal por separado, así que la PL mide el ancho de pulso de cada uno:
- **Trama válida** (`frames_ok`, ~50 por segundo): un periodo de 20 ms en el que **todos** los canales tienen un pulso dentro de 900–2100 µs.
- **Trama con error** (`frames_err`): algún canal fuera de rango, o un periodo sin pulso en algún canal.
- ⚠️ **Cuidado con el failsafe del receptor:** al perder la señal de la radio, un receptor Futaba en PWM **sigue enviando pulsos** (mantiene el último valor, o la posición de failsafe que se programe). Por eso, que lleguen pulsos **no** prueba que haya enlace con la radio. Hay que programar en la radio el **failsafe (F/S) de un canal** (por ejemplo, el acelerador) a un valor **fuera del rango normal** (p. ej. 900 µs, si el uso normal es 1000–2000 µs). La PL toma ese valor como "radio perdida": no cuenta la trama como válida y activa el failsafe de radio.

### 4.6 Tiempo

- **Ticks de 100 Hz** (suman 1 cada 10 ms desde el arranque; en uint32 tardan 497 días en dar la vuelta). Salen del IP **`MAINLOOP_COUNTER`** de la PL (contador de 32 bits con divisor de 100 MHz a 100 Hz). Es **uno solo para las dos CPU**, que lo leen por AXI sin pasar por la memoria compartida (`reloj_ticks()` en GRIFO_Zynq `sdk/src/comun/reloj.h`). Mientras el IP no saque su divisor, `subticks` = 0. Si el IP no está en el diseño, `reloj.h` puede usar el Global Timer del PS.
- Las **interrupciones periódicas** de cada CPU no salen de este reloj: son IP `fit_timer` en la PL (CPU0: 100/50/10 Hz al GIC; CPU1: 100/5/1 Hz al AXI INTC), con FCLK_CLK1 = 1 MHz. Detalle en GRIFO_Zynq `hdl/LEEME.md`.
- **Se captura al armar cada mensaje**: cada contador de envío (el de cada mensaje periódico, a 5 Hz o 1 Hz) toma el valor del tick en el instante en que arma el mensaje y lo pone en `ticks`/`subticks` (mensajes propios). `subticks` es el valor del divisor de reloj dentro del tick, para separar eventos dentro de los 10 ms.
- **`time_boot_ms = ticks × 10`** en **todos** los mensajes, también en los estándar (`ATTITUDE`, `GLOBAL_POSITION_INT`…). Así todo lo que llega a GRIFO y al datalogger comparte la misma base de tiempo.
- `GRIFO_TIME_SYNC` (1 Hz) enlaza la hora UTC del PPS con el tick/subtick capturado en ese pulso: con eso, cualquier tick se convierte a hora UTC. **Mientras el UGV no use el PPS**, se usa la hora de la época NMEA con el tick del `$` de su primera frase y `clk_hz = 0` (ver 10.1).
- `TIMESYNC` (estándar; GRIFO lo pide cada 5 s y la Zynq responde) mide la latencia ida y vuelta del enlace.

### 4.7 Dos receptores GNSS en el vehículo

| | GPS1: u-blox M9N | GPS2: u-blox ZED-F9P (opcional) |
|---|---|---|
| Papel | Siempre disponible; respaldo | Rover RTK con las correcciones de la base |
| Mensaje | `GPS_RAW_INT` | `GPS2_RAW` |
| Precisión típica | ~2 m (3D), ~1 m (SBAS) | ~0.2–1 m (RTK float), ~1–2 cm (RTK fixed) |
| Bit en SENSOR STATUS | 1 (`GPS`) | 4 (`DGPS`) |

Campos que GRIFO usa: `fix_type`, `satellites_visible`, `lat`/`lon`, `h_acc` (incertidumbre, en mm) y, en `GPS2_RAW`, `dgps_age` (edad de la última corrección RTK, en ms).

**La Zynq decide qué receptor usa para navegar** y lo informa en `GRIFO_GNSS_SELECT` (1 Hz) junto con la distancia horizontal entre las dos posiciones, ya corregida por la separación entre antenas. Regla sugerida:
1. ZED-F9P en RTK float o fixed y sano → GPS2.
2. Si no, M9N con fix 3D o mejor y sano → GPS1.
3. Si no, ZED-F9P con fix 3D → GPS2. Si ninguno → `NONE` (y el vehículo debe hacer HOLD).

Verificación cruzada: entre un M9N y un F9P es normal una diferencia de hasta ~3 m (lo que se equivoca el M9N). GRIFO la muestra en gris hasta 3 m, en ámbar hasta 10 m y en rojo por encima: una diferencia grande indica multitrayecto, un RTK fixed falso o una antena suelta.

El Checklist acepta cualquiera de los dos receptores con fix 3D o mejor. Con *Exigir RTK fixed*, exige el ZED-F9P en RTK fixed.

### 4.8 Correcciones RTK (futuro)

```
Base ZED-F9P ──RTCM3 (USB/UART)──▶ GRIFO ──GPS_RTCM_DATA (por el XBee)──▶ Zynq ──UART──▶ receptor RTK del vehículo
```
- La base está fija junto a GRIFO (survey-in o posición conocida) y genera correcciones **RTCM3** (≈ 0.5–1 kB/s: mensajes 1005, 1074/1084/1094/1124 y 1230 a 1 Hz).
- GRIFO las corta en trozos de hasta 180 bytes y las envía en **`GPS_RTCM_DATA`** (ID 233, 194 B en el enlace). Si un mensaje RTCM no cabe en un paquete, se usa el campo `flags` (fragmento y secuencia).
- La Zynq **no interpreta** las correcciones: solo las pasa tal cual a la UART del receptor GPS del vehículo.
- Las correcciones van al **ZED-F9P del vehículo (GPS2)**. El M9N no las usa: sigue como respaldo.
- El resultado se ve en `GPS_RAW_INT.fix_type`: 5 = RTK float, 6 = RTK fixed.

### 4.9 Perfiles de telemetría

Hacia GRIFO cada mensaje periódico sale a **5 Hz o 1 Hz**, según el criterio del operador. En la Zynq cada mensaje tiene su **contador de envío**, que se programa contando ticks: **5 Hz = cada 20 ticks**, **1 Hz = cada 100 ticks**. (Las frecuencias altas, como 50 Hz, son solo para el datalogger.)

El parámetro **`TELEMPROFILE`** (`GRIFO_TELEMETRY_PROFILE`: 0 = MÍNIMO, 1 = NORMAL, 2 = AJUSTE_MESA) elige la tabla de la sección 6. Se cambia con PARAM_SET (con eco, como todo parámetro). Para cambiar un mensaje suelto entre 5 Hz y 1 Hz: `MAV_CMD_SET_MESSAGE_INTERVAL` (estándar; intervalo de 200000 µs o 1000000 µs).

GRIFO ajusta los timeouts de System Health al perfil: en MÍNIMO, `GRIFO_SENSOR_HEALTH` va a 1 Hz, así que los timeouts deben ser ≥ 2 s.

### 4.10 Sintonización: bypass del guiado (pestaña Sintonización)

Para afinar los controladores se salta el guiado: GRIFO manda **directamente la consigna** (velocidad o ángulo) al lazo que se prueba. En el UGV hay dos bloques:

| Bloque | Controlador | Lazos (`GRIFO_TUNING_LOOP`) | Consigna | Salida del PID |
|---|---|---|---|---|
| **Control propulsivo** | PID de velocidad de cada motor (`PIDL*`, `PIDR*`) | `UGV_WHEEL_LEFT`, `UGV_WHEEL_RIGHT`, `UGV_SPEED` (las dos) | m/s de la rueda | % de PWM |
| **Control de dirección** | PID de dirección (`DIR*`) | `UGV_STEERING` | según `DIRVARIABLE`: rumbo (°, relativo al de inicio), guiñada (°/s) o ángulo de ruedas (°) | grados de rueda (servo) |

```
GRIFO                                              Vehículo (Zynq)
  │── PARAM_SET de ganancias (con eco, 4.1) ───────────▶│  solo si las ganancias están UNLOCKED
  │── COMMAND_LONG DO_SET_MODE  TUNING ────────────────▶│  rechaza si LOCKED o si la radio tiene el control
  │◀──────────────────────────── COMMAND_ACK + HEARTBEAT custom_mode = 4
  │── GRIFO_TUNING_SETPOINT id=12 seq=0 loop ref ──────▶│  aplica la consigna y la RETIENE
  │◀──────── GRIFO_TUNING_STATUS id=12 seq=0 ref med u ──│  a la tasa de telemetría (eco de seq)
  │── GRIFO_TUNING_SETPOINT id=12 seq=1 … (5 Hz o 1 Hz)▶│  log de la SD: todo a 100 Hz con test_id
  │   …                                                  │
  │── GRIFO_TUNING_SETPOINT loop = 255 (fin) ──────────▶│  fin del bypass (también la PARADA)
  │── COMMAND_LONG DO_SET_MODE  HOLD ──────────────────▶│
```

- **La señal de prueba la genera GRIFO** (escalón, rampa, seno, cuadrada o manual) y sale a la **misma tasa que la telemetría** (5 Hz o 1 Hz). La Zynq **retiene** cada consigna hasta la siguiente (retenedor de orden cero). Un escalón llega limpio; un seno llega "en escalera": para senos usar periodos ≥ 10 veces el periodo del enlace (≥ 2 s a 5 Hz).
- **Watchdog:** si no llega una consigna nueva en **3 periodos** (0.6 s a 5 Hz, 3 s a 1 Hz), el vehículo para (`STOPPED_WATCHDOG`) y queda en HOLD.
- **`GRIFO_TUNING_STATUS`** (5 Hz en TUNING, una vez al salir y cada vez que cambia `state`): la CPU0 lo rellena en cada tick (`EstadoUgv.sint`) y la CPU1 lo envía. `state` dice por qué terminó la prueba: `IDLE` (fin normal, lazo 255), `STOPPED_WATCHDOG`, `STOPPED_RC` (el piloto pasó a MANUAL o se perdió la radio) o `REJECTED` (consigna fuera de TUNING o con ganancias bloqueadas). Tras parar, `test_id`, `seq` y los valores se quedan con los últimos de la prueba. En rumbo (`DIRVARIABLE = 0`), `reference` y `measured` van **relativos al rumbo de inicio**, en −180..180°, como la consigna.
- **Límites:** el vehículo recorta la consigna a `VELMAX` (ruedas), `ANGULOMAX`/`DIROMAX` (dirección) y a los límites del quad, y responde en `GRIFO_TUNING_STATUS.reference` con lo que aplicó.
- **Pruebas de rumbo o guiñada:** necesitan que el UGV avance: `aux` = velocidad de avance; los PID de los motores la mantienen durante la prueba. Con las ruedas en el aire solo tiene sentido `DIRVARIABLE = 2` (ángulo de ruedas).
- **`test_id`:** cada prueba de GRIFO tiene un número único (también en el CSV que exporta GRIFO). La Zynq lo escribe en el **log de la SD** junto con el tick: así cada gráfica de GRIFO se encuentra después en el log para el **ajuste fino** (MATLAB), con la respuesta completa a 100 Hz.
- **Métricas en GRIFO** (sobrepaso, subida 10–90 %, establecimiento ±2 %, error permanente; RMS en señales que no son escalón): con el vehículo real salen de `GRIFO_TUNING_STATUS` a 5 Hz y son **aproximadas**. El tiempo del escalón se cuenta desde que la Zynq **aplica** la consigna (`seq` del eco), no desde que GRIFO la envía.

- **Rumbo del UGV = fusión IMU + GPS** (en la Zynq, a 100 Hz). Con `DIRVARIABLE = 0`, la variable medida es el rumbo **fusionado**:
  - **corto plazo, giróscopo** de la IMU (Yahboom CMP10A): integra la velocidad de guiñada en cada tick (rápido y suave, pero se desvía);
  - **largo plazo, rumbo de avance del GPS** (M9N, o ZED-F9P con RTK): corrige el rumbo y el sesgo del giróscopo solo cuando la velocidad supera un umbral (~0.3–0.5 m/s); parado no hay rumbo del GPS y se sigue con el giróscopo (o el magnetómetro como respaldo, con `DECLINACION`, porque el GPS da norte verdadero);
  - por eso **el lazo de rumbo se sintoniza en el suelo, avanzando** (`aux`), nunca en el banco;
  - el estimador forma parte de la planta: un salto cuando llega una corrección del GPS el PID lo ve como una perturbación. El **log de la SD** debe guardar, a 100 Hz y con el `test_id`: rumbo fusionado, rumbo de avance del GPS crudo (y su velocidad), velocidad de guiñada del giróscopo y sesgo estimado. Así en MATLAB se separa lo que es del controlador y lo que es del estimador;
  - si el rumbo oscila o va lento: control en **cascada** (rumbo → consigna de guiñada → PID interno con el giróscopo, `DIRVARIABLE = 1`), sintonizando primero el lazo interno.

**PID de referencia** (el que simula GRIFO; conviene que el de la Zynq/Simulink tenga la misma forma para que las ganancias signifiquen lo mismo): paralelo, discreto a 100 Hz, `u = Kp·e + Ki·∫e dt + Kd·d(−y)/dt`, derivada **sobre la medida** con filtro de 1.er orden (N = 20 rad/s), integral limitada a ±`IMAX` (anti-windup) y salida limitada a ±`OMAX`.

### 4.11 Configuración de la plataforma por bloques

La configuración del UGV va en **4 mensajes**, uno por recuadro de la pestaña Plataforma UGV. Son cortos (41–45 B) para que una pérdida en el XBee (sin CTS) solo obligue a reenviar ese bloque, y para enviar solo el bloque que cambió:

| ID | Mensaje | Recuadro de GRIFO | Campos |
|---|---|---|---|
| 42510 | `UGV_CONFIG_GEOMETRY` | Dimensiones y Geometría | largo, ancho, alto, radio de rueda, batalla, vía, encoder, reducción |
| 42512 | `UGV_CONFIG_STEERING` | Dirección (servo) | ángulo máximo, izquierdo y derecho, BIAS, velocidad del servo, PWM mín / centro / máx, `flags` (INVERT_SERVO) |
| 42513 | `UGV_CONFIG_DRIVE` | Tracción y Navegación | velocidad máxima, aceleración, frenado, velocidad de crucero, radio de llegada, anticipación, declinación, PWM máximo en MANUAL, `flags` (INVERT_MOTOR_L/R, DIFFERENTIAL, MANUAL_PID) |
| 42514 | `UGV_CONFIG_SAFETY` | Seguridad y batería | failsafe de datalink y de radio, celdas, capacidad, voltajes por celda (aviso, crítica, protección), voltaje nominal del motor |

El Quadcopter, más simple, sigue en un solo mensaje: `QUADROTOR_CONFIG_PLATFORM` (42511, 66 B).

```
GRIFO                                          Vehículo (HOLD y desarmado)
  │── UGV_CONFIG_GEOMETRY (result = 3) ───────▶│  valida todos los campos del bloque
  │◀── UGV_CONFIG_GEOMETRY (eco) ───────────────│  result = ACCEPTED y los valores que quedaron
  │── UGV_CONFIG_STEERING … DRIVE … SAFETY ────▶│  (o REJECTED_* y el bloque anterior + STATUSTEXT)
  │◀── … cada uno con su eco ───────────────────│
  │   compara campo a campo con lo enviado      │
```
- **Todo o nada dentro de cada bloque:** si un campo está fuera de rango, ese bloque no se aplica.
- **Configuración completa = los 4 ecos aceptados.** Un bloque puede aplicarse y otro no; por eso el **Checklist** exige los 4 ecos (y que coincidan con la pestaña Plataforma) antes de iniciar la misión.
- Si un eco no llega en 1 s, GRIFO reenvía solo ese bloque (hasta 3 intentos).
- Solo en **HOLD y desarmado** (`REJECTED_STATE` si no).
- Al aceptarla, la guarda en Flash/SD con su CRC.
- **Leer la configuración** ("Leer del UGV"): `COMMAND_LONG` `MAV_CMD_REQUEST_MESSAGE` (512) con param1 = 42510, 42512, 42513 y 42514 (o 42511 para el quad) → el vehículo responde cada bloque con `result = REPORT`.
- Rangos: los de la sección 7. Los mismos valores siguen existiendo como **parámetros sueltos** (`PARAM_SET` con eco), útiles para cambiar uno solo.
- Las **ganancias** de los PID **no** van aquí: siguen con `PARAM_SET` y el bloqueo con CRC (4.3).
- Ocupan 41 + 42 + 45 + 42 = 170 B (UGV) y 66 B (Quadcopter) en el enlace: una configuración completa del UGV con sus ecos son ~340 B (≈ 0,07 s), frente a ~1.5 kB con parámetros sueltos.

**Implementación en el UGV:** cada bloque se valida entero y se aplica todo o nada; cada bloque solo toca sus banderas (STEERING: INVERT_SERVO; DRIVE: el resto). Además, DRIVE exige `vel_crucero ≤ vel_max`. `MAV_CMD_REQUEST_MESSAGE` (512) con 42510, 42512, 42513, 42514 o 42504 (estado del bloqueo) responde el mensaje y un `COMMAND_ACK` ACCEPTED; los demás ids los atiende la FSM. Falta guardarlo en la flash / SD.

### 4.12 Log de la SD: tramas `$GU` (pestaña Análisis → Log)

Lo escribe la **CPU1** en la micro SD con FatFs (xilffs), a partir de las fotos del estado que le pasa la CPU0 cada tick. Al terminar la misión se copia la tarjeta al PC y se abre en **Análisis → Log**: gráficas, análisis de cada prueba de sintonización, **reporte por sistemas en PDF**, trayectoria con los waypoints y **exportación a KML**.

**Archivo:** `LOG_nnnn.TXT`, uno por arranque (`nnnn` sube en cada arranque). Se escribe en bloques de **512 B** (un sector): la CPU1 llena un búfer y llama a `f_write` solo cuando está lleno, y hace `f_sync` cada segundo y al desarmar, para no perder más de 1 s si se corta la alimentación.

**Formato de cada línea (estilo NMEA):**

```
$GUCTL,12345,2,1,0,1.200,1.183,45.0,44.2,8.5,8.1,6.0,1596*67
```

- `$`, la **etiqueta** (`GU` = GRIFO UGV, más 3 letras del sistema; el cuadricóptero usará `GQ`), los campos separados por coma, `*hh` y CRLF.
- **`*hh` es el checksum NMEA:** XOR de todos los caracteres entre `$` y `*`, en hexadecimal de 2 cifras. Si no cuadra, GRIFO descarta **solo esa trama** y la cuenta.
- **El primer campo es siempre `tick`** (10 ms, `MAINLOOP_COUNTER`, 4.6). Es común a la CPU0 y la CPU1.
- Punto decimal, sin espacios. **Ningún campo lleva comas ni `*`**, y los textos (`GUEVT`, nombres de `GUPAR`) son **ASCII sin tildes**: el checksum se calcula byte a byte.
- **Ninguna trama pasa de ~100 caracteres**, así el mismo formato sirve para un enlace serie.

**Ritmos de grabación.** El control corre a 100 Hz, pero el log graba:

| Modo | `GUCTL`, `GURUE`, `GUIMU` | `GUNAV`, `GURCI` | `GUGPS` | `GUBAT`, `GUSYS` |
|---|---|---|---|---|
| Normal | **20 Hz** (1 de cada 5 ticks) | 10 Hz | 5 Hz | 1 Hz |
| **TUNING** (prueba de sintonización) | **100 Hz** (todos los ticks) | 10 Hz | 5 Hz | 1 Hz |

El ritmo normal es el parámetro **`LOG_HZ`** (20 por defecto; admite 10, 20, 50 o 100). Al entrar en TUNING sube solo a 100 Hz y al salir vuelve a `LOG_HZ`; cada cambio queda como evento (`GUEVT` 13 y 14). `GUCTL` y `GURUE` se graban **tal cual** en el tick que toca (valores exactos del lazo); `GUIMU` es la **media de los ticks** desde la grabación anterior, para que la vibración de los motores no aparezca como falsos picos. Unos **5 kB/s** en modo normal (~17 MB/h) y unos 22 kB/s durante una prueba.

**Tramas periódicas (numéricas):**

| Trama | Campos después de `tick` (unidad, decimales) |
|---|---|
| `$GUCTL` Control | `modo` (`GRIFO_MODE`), `fuente_ref` (`GRIFO_REF_SOURCE`), `test_id` (0 = sin prueba), `v_ref`, `v` (m/s, 3), `psi_ref`, `psi` (°, 1; `psi` es el rumbo fusionado que usa el control), `r_ref`, `r` (°/s, 1), `delta_ref` (°, 1), `pwm_servo` (µs) |
| `$GURUE` Ruedas | `wr_ref`, `wr`, `wl_ref`, `wl` (rad/s, 2), `u_r`, `u_l` (% con signo, 1), `cnt_r`, `cnt_l` (cuentas ×4 del encoder) |
| `$GUIMU` IMU | `yaw`, `pitch`, `roll` (°, 2), `p`, `q`, `r` (°/s, 2), `ax`, `ay`, `az` (mg) · ejes NED tras la prueba de signos (10.2) |
| `$GUNAV` Guiado | `wp`, `dist_wp` (m, 2), `rumbo_wp` (°, 1), `xte` (m, 2), `psi_fus` (°, 1), `sesgo_gyro` (°/s, 3), `psi_valido` (0/1) |
| `$GURCI` Radio | `ch1`, `ch3`, `ch5`, `ch6` (µs), `modo_pedido`, `sentido` (+1/0/−1), `rc_perdida` (0/1) |
| `$GUGPS` GNSS | `utc` (`hhmmss.ss`), `lat`, `lon` (°, 7), `alt` (m, 2), `vel` (m/s, 2), `cog` (°, 1), `sats`, `fix`, `hacc` (m, 2) |
| `$GUBAT` Batería | `mv`, `ma`, `mah`, `pct`, `celdas`, `estado` (0 OK, 1 aviso, 2 crítica, 3 protección) |
| `$GUSYS` Salud | `sensores` (SENSOR STATUS en hex, `0x01CF`), `armado`, `bloqueo`, `rx_ok`, `rx_perd`, `err_crc`, `desbordes` |

**Tramas asíncronas (cuando ocurren).** Lo que llega de GRIFO se graba **en el tick en que el vehículo lo acepta o lo rechaza**:

| Trama | Cuándo | Campos después de `tick` |
|---|---|---|
| `$GUHDR` Cabecera | Primera línea del archivo | `fw` (versión), `log_hz`, `vehiculo` (nombre) |
| `$GUPAR` Parámetro | Al arrancar (todos) y en cada `PARAM_SET` | `nombre`, `valor`, `resultado` |
| `$GUMIS` Misión | Al terminar de recibir una misión | `n_wp`, `crc` (hex), `resultado` |
| `$GUWPT` Waypoint | Uno por waypoint, justo después de `$GUMIS` | `seq` (0 = Home), `lat`, `lon` (°, 7), `radio` (m, 1) |
| `$GUCMD` Comando | En cada `COMMAND_LONG` | `comando` (`MAV_CMD`), `p1`, `p2`, `resultado` |
| `$GUREF` Consigna | Cuando un `GRIFO_TUNING_SETPOINT` cambia de lazo o de consigna (no en cada repetición a 5 Hz) | `test_id`, `seq`, `lazo` (`GRIFO_TUNING_LOOP`; 255 = fin), `referencia` (unidades del lazo), `aux` (m/s) |
| `$GUEVT` Evento | Cuando ocurre | `codigo`, `texto` (corto, sin comas) |

`resultado`: 0 = aceptado; otro valor = rechazado (código `MAV_RESULT` o `MAV_PARAM_ERROR`).

**Quién escribe cada una:** la CPU1 graba las asíncronas al ver el **eco** de la CPU0 (`PARAM_VALUE` → `$GUPAR`, `COMMAND_ACK` → `$GUCMD`, `MISSION_ACK` → `$GUMIS` + `$GUWPT`), y `$GUREF` al recibir la consigna. Los cambios de modo, armado, waypoint y prueba los detecta en las fotos del estado. Los eventos que solo conoce la CPU0 (failsafes, watchdog de prueba, consigna rechazada, misión completa) los manda como `STATUSTEXT` con el texto `E<código> <texto>` (p. ej. `E5 Failsafe de enlace`): llega a GRIFO como mensaje y la CPU1 lo graba como `$GUEVT`. Código en GRIFO_Zynq `sdk/src/cpu1/log_sd.c`.

Códigos de `$GUEVT`: 1 arranque · 2 cambio de modo (`HOLD>AUTO`) · 3 armado · 4 desarmado · 5 failsafe de enlace · 6 failsafe de radio · 7 failsafe de batería · 8 inicio de misión · 9 waypoint alcanzado (`WP3 alcanzado`) · 10 misión completa · 11 inicio de prueba · 12 fin de prueba · 13 log a 100 Hz · 14 log a `LOG_HZ` · 15 error de la SD · 16 watchdog de prueba (sin consigna en 3 periodos → HOLD) · 17 consigna de sintonización rechazada (fuera de TUNING o con las ganancias bloqueadas; una vez por prueba) · 18 petición rechazada (modo, armado o misión), con el motivo (`Vehiculo desarmado`, `Sin mision cargada`, `La radio tiene el control`, `Mision rechazada: en AUTO o RTL`…) · 19 llegada a Home (fin del RTL) · 20 sin posición GPS durante 1 s en AUTO o RTL → HOLD · 21 origen WP0 fijado, con su lat y lon (4.2b).

**La CPU0 envía** los códigos 5, 6, 7, 10 y 16 a 21 (código en GRIFO_Zynq `sdk/src/cpu0/eventos_cpu0.c`, `modos_cpu0.c`, `guiado_cpu0.c` y `origen_cpu0.c`). Los failsafes también avisan al recuperarse, con el mismo código: `E5 Enlace recuperado`, `E6 Radio recuperada`. Los demás los detecta la CPU1.

**Qué hace GRIFO con él:** junta las tramas en una tabla (la trama más frecuente marca las filas; las más lentas repiten su último valor); lista cada prueba por su `test_id`; marca los eventos, comandos y consignas como líneas verticales en las gráficas y en una pestaña «Eventos»; dibuja la misión de `$GUWPT` sobre la trayectoria; y genera el reporte en PDF y el KML. El formato de los campos va incluido en GRIFO (`formatos/grifo_ugv.json`). Hay un log de ejemplo en `ejemplos/log_ugv_ejemplo.txt`.

**Otros logs.** GRIFO también abre logs de otros proyectos con tramas `ETIQ:t,v1,…` (con un archivo de formato JSON, ver `formatos/LEEME.md`) y el CSV con encabezado de la v0.18 (`ejemplos/log_sd_ejemplo.csv`).

## 5. Reglas que debe cumplir el vehículo (seguridad)

GRIFO **avisa**; el vehículo **decide**. Lo crítico no puede depender de la GCS:

1. **Failsafe de enlace:** sin HEARTBEAT de la GCS durante `FSDATALINK` (UGV) / `FSUAV` (quad) → en AUTO o TUNING, HOLD (UGV) o la acción `ACCIONFS` (quad). En MANUAL no cambia nada: manda la radio. (En AUTO el UGV necesita el datalink: por él llegan las correcciones RTK.)
2. **Failsafe de radio:** sin tramas PWM válidas, **o con el acelerador en su valor F/S** (ver 10.6), durante `FSRC` → en MANUAL, HOLD; en AUTO, **sigue la misión** (manda GRIFO); en TUNING, HOLD. Tabla completa en 10.6.
3. **Manual por radio:** la FSM general del PS elige el modo con el interruptor de la Futaba (10.4). La posición MANUAL siempre gana sobre GRIFO. Los límites de los pulsos (servo y motores) se aplican también en la PL, para que un fallo del PS no los pueda sobrepasar.
4. **Parámetros:** rechazar `PARAM_SET` desconocido o fuera de rango (tabla de la sección 7) y responder con el valor que quedó.
5. **Ganancias:** con estado LOCKED, rechazar cambios de ganancias. `UNLOCK` solo con el vehículo desarmado.
6. **AUTO** solo si: ganancias LOCKED, misión cargada, GPS con fix 3D y todos los sensores de `present` vivos.
7. **Armar** prohibido con `CRC_MISMATCH` (memoria corrupta o cambio no autorizado).
8. Guardar parámetros, misión y estado del bloqueo en memoria no volátil (QSPI flash o SD) con su CRC.
9. **TUNING** solo con las ganancias UNLOCKED y nunca desde AUTO con la misión en curso. En TUNING: watchdog de 3 periodos sin `GRIFO_TUNING_SETPOINT` → HOLD; consignas recortadas a los límites; la radio Futaba (PL) puede tomar el control en cualquier momento (`STOPPED_RC`).

## 6. Presupuesto de ancho de banda

Bytes = tamaño máximo en el enlace (payload completo + 12 de cabecera/CRC de MAVLink 2). Con el truncado de ceros, el real es igual o menor.

**UGV** (bajada, vehículo → GCS)

| Mensaje | Bytes | MÍNIMO (Hz) | B/s | NORMAL (Hz) | B/s | AJUSTE EN MESA (Hz) | B/s |
|---|---:|---:|---:|---:|---:|---:|---:|
| HEARTBEAT | 21 | 1 | 21 | 1 | 21 | 1 | 21 |
| SYS_STATUS | 55 | 1 | 55 | 1 | 55 | 1 | 55 |
| GPS_RAW_INT | 64 | 1 | 64 | 1 | 64 | 1 | 64 |
| GPS2_RAW | 69 | 1 | 69 | 1 | 69 | 1 | 69 |
| GRIFO_GNSS_SELECT | 21 | 1 | 21 | 1 | 21 | 1 | 21 |
| GLOBAL_POSITION_INT | 40 | 1 | 40 | 5 | 200 | 5 | 200 |
| ATTITUDE | 40 | — | — | 5 | 200 | 5 | 200 |
| VFR_HUD | 32 | — | — | 1 | 32 | 1 | 32 |
| NAV_CONTROLLER_OUTPUT | 38 | — | — | 1 | 38 | 1 | 38 |
| MISSION_CURRENT | 30 | 1 | 30 | 1 | 30 | 1 | 30 |
| SERVO_OUTPUT_RAW | 49 | — | — | 1 | 49 | 5 | 245 |
| UGV_CONTROL_STATUS | 79 | — | — | 5 | 395 | 5 | 395 |
| GRIFO_SENSOR_HEALTH | 69 | 1 | 69 | 5 | 345 | 5 | 345 |
| GRIFO_TIME_SYNC | 32 | 1 | 32 | 1 | 32 | 1 | 32 |
| GRIFO_LINK_STATS | 31 | 1 | 31 | 1 | 31 | 1 | 31 |
| GRIFO_GAIN_LOCK_STATUS | 41 | 1 | 41 | 1 | 41 | 1 | 41 |
| TIMESYNC (respuesta) | 30 | 0.2 | 6 | 0.2 | 6 | 0.2 | 6 |
| **Total** | | | **479** | | **1 629** | | **1 825** |
| **% de la UART a 115200 (11 520 B/s)** | | | **4.2 %** | | **14.1 %** | | **15.8 %** |

**Durante una prueba de sintonización** (modo TUNING) se suma `GRIFO_TUNING_STATUS` 46 B × 5 Hz = **+230 B/s** de bajada (+2 %) y `GRIFO_TUNING_SETPOINT` 27 B × 5 Hz = **135 B/s** de subida. A 1 Hz: +46 B/s y 27 B/s.

**Quadcopter** (bajada, vehículo → GCS)

| Mensaje | Bytes | MÍNIMO (Hz) | B/s | NORMAL (Hz) | B/s | AJUSTE EN MESA (Hz) | B/s |
|---|---:|---:|---:|---:|---:|---:|---:|
| HEARTBEAT | 21 | 1 | 21 | 1 | 21 | 1 | 21 |
| SYS_STATUS | 55 | 1 | 55 | 1 | 55 | 1 | 55 |
| GPS_RAW_INT | 64 | 1 | 64 | 1 | 64 | 1 | 64 |
| GPS2_RAW | 69 | 1 | 69 | 1 | 69 | 1 | 69 |
| GRIFO_GNSS_SELECT | 21 | 1 | 21 | 1 | 21 | 1 | 21 |
| GLOBAL_POSITION_INT | 40 | 1 | 40 | 5 | 200 | 5 | 200 |
| ATTITUDE | 40 | 1 | 40 | 5 | 200 | 5 | 200 |
| VFR_HUD | 32 | — | — | 1 | 32 | 1 | 32 |
| NAV_CONTROLLER_OUTPUT | 38 | — | — | 1 | 38 | 1 | 38 |
| MISSION_CURRENT | 30 | 1 | 30 | 1 | 30 | 1 | 30 |
| SERVO_OUTPUT_RAW | 49 | — | — | 1 | 49 | 5 | 245 |
| UAV_ATTITUDE_CONTROL_STATUS | 72 | — | — | 5 | 360 | 5 | 360 |
| GRIFO_SENSOR_HEALTH | 69 | 1 | 69 | 5 | 345 | 5 | 345 |
| GRIFO_TIME_SYNC | 32 | 1 | 32 | 1 | 32 | 1 | 32 |
| GRIFO_LINK_STATS | 31 | 1 | 31 | 1 | 31 | 1 | 31 |
| GRIFO_GAIN_LOCK_STATUS | 41 | 1 | 41 | 1 | 41 | 1 | 41 |
| TIMESYNC (respuesta) | 30 | 0.2 | 6 | 0.2 | 6 | 0.2 | 6 |
| **Total** | | | **519** | | **1 594** | | **1 790** |
| **% de la UART a 115200 (11 520 B/s)** | | | **4.5 %** | | **13.8 %** | | **15.5 %** |

Todas las frecuencias son 5 Hz o 1 Hz (contadores de 20 o 100 ticks). TIMESYNC no es periódico: es la respuesta a la petición de GRIFO cada 5 s. Los mensajes GPS2_RAW y GRIFO_GNSS_SELECT solo se envían si el ZED-F9P está instalado (sin él: −90 B/s). Los datos a 50 Hz para afinar controladores van al datalogger, no al XBee.

**Opcional con SLAM (UGV, se suma a NORMAL):** LOCAL_POSITION_NED 40 B × 1 Hz + OBSTACLE_DISTANCE 179 B × 1 Hz = +219 B/s (+1.9 %).

**Subida (GRIFO → vehículo):** HEARTBEAT 21 B/s + TIMESYNC ~6 B/s en reposo. Con base RTK (futuro): + ≈ 0.7–1.2 kB/s de `GPS_RTCM_DATA` (6–10 % de la UART), **en la dirección contraria a la telemetría**, así que no le quita espacio a la bajada en la UART, aunque sí comparte el aire del XBee (es half-duplex). Ráfagas: misión de 20 WP ≈ 2.8 kB (ida + relectura); todos los parámetros del UGV ≈ 1.3 kB de ida + 1.4 kB de eco.

**Ojo:** el porcentaje es de la UART (115200). El caudal **real** del XBee por radio puede ser bastante menor (depende de `BR`, `RO`, distancia y reintentos). Regla práctica: mantener el perfil de operación por debajo del **50 % del caudal medido** del XBee. Ese número sale de la prueba de líneas numeradas.

## 7. Parámetros

El `param_id` es el nombre de la casilla en la pestaña de plataforma sin el prefijo (`spn`, `chk`, `cmb`), en mayúsculas y con 16 caracteres como máximo. Una casilla nueva en la interfaz genera su parámetro sola. Las casillas de ayuda de la interfaz ("PID derecho igual al izquierdo", "Pitch igual a Roll") **no** son parámetros. Todos viajan como `MAV_PARAM_TYPE_REAL32`; booleanos = 0/1 y listas = índice.

Además, en los dos vehículos: `TELEMPROFILE` (Comunicaciones), entero 0..2, defecto 1.

### UGV

| param_id | Bloque | Descripción | Unidad | Rango | Defecto |
|---|---|---|---|---|---:|
| `ALTO` | Plataforma | Alto total | mm | 50..2000 | 160 |
| `ANCHO` | Plataforma | Ancho total | mm | 50..2000 | 285 |
| `LARGO` | Plataforma | Largo total | mm | 50..2000 | 450 |
| `BATALLA` | Plataforma | Batalla (entre ejes) | m | 0.05..3 | 0.34 |
| `ENCODERCPR` | Plataforma | Encoder (CPR) | pulsos/vuelta | 1..100000 | 2048 (medido: 4 × CPR × reducción = 679,2) |
| `RADIORUEDA` | Plataforma | Radio de rueda | m | 0.01..1 | 0.055 |
| `REDUCCION` | Plataforma | Reducción del motor | : 1 | 1..1000 | 30 |
| `VIA` | Plataforma | Ancho de vía trasero | m | 0.05..3 | 0.233 |
| `ANGULOMAX` | Plataforma | Ángulo máximo | ° | 1..60 | 30 |
| `BIAS` | Plataforma | Bias / trim | ° | -15..15 | 0 |
| `INVERTIRSERVO` | Plataforma | Invertir sentido del servo | booleano | 0..1 | 0 |
| `PWMCENTRO` | Plataforma | PWM centro | µs | 500..2500 | 1500 |
| `PWMMAX` | Plataforma | PWM máximo | µs | 500..2500 | 2000 |
| `PWMMIN` | Plataforma | PWM mínimo | µs | 500..2500 | 1000 |
| `VELSERVO` | Plataforma | Velocidad de giro | °/s | 10..1000 | 180 |
| `ACELMAX` | Plataforma | Aceleración máxima | m/s² | 0.1..20 | 1 |
| `FRENADOMAX` | Plataforma | Frenado máximo | m/s² | 0.1..20 | 2 |
| `INVERTIRMOTORDER` | Plataforma | Invertir motor derecho | booleano | 0..1 | 0 |
| `INVERTIRMOTORIZQ` | Plataforma | Invertir motor izquierdo | booleano | 0..1 | 0 |
| `VELMAX` | Plataforma | Velocidad máxima | m/s | 0.1..20 | 2 |
| `DIFERENCIAL` | Plataforma | Diferencial electrónico en las curvas (bandera de UGV_CONFIG_DRIVE, 10.4) | booleano | 0..1 | 1 |
| `PIDLIMAX` | Ganancias | PID motor izquierdo · límite integral | % | 0..100 | 100 |
| `PIDLKD` | Ganancias | PID motor izquierdo · Kd | %·s/m | 0..100 | 0 |
| `PIDLKI` | Ganancias | PID motor izquierdo · Ki | %/m | 0..5000 | 300 |
| `PIDLKP` | Ganancias | PID motor izquierdo · Kp | %/(m/s) | 0..1000 | 60 |
| `PIDLOMAX` | Ganancias | PID motor izquierdo · límite de salida | % | 0..100 | 100 |
| `PIDRIMAX` | Ganancias | PID motor derecho · límite integral | % | 0..100 | 100 |
| `PIDRKD` | Ganancias | PID motor derecho · Kd | %·s/m | 0..100 | 0 |
| `PIDRKI` | Ganancias | PID motor derecho · Ki | %/m | 0..5000 | 300 |
| `PIDRKP` | Ganancias | PID motor derecho · Kp | %/(m/s) | 0..1000 | 60 |
| `PIDROMAX` | Ganancias | PID motor derecho · límite de salida | % | 0..100 | 100 |
| `DIRIMAX` | Ganancias | PID de dirección · límite integral | ° de rueda | 0..60 | 3 |
| `DIRKD` | Ganancias | PID de dirección · Kd (sobre la medida) | ° de rueda por unidad/s | 0..10 | 0.1 |
| `DIRKI` | Ganancias | PID de dirección · Ki | ° de rueda por unidad·s | 0..50 | 0.5 |
| `DIRKP` | Ganancias | PID de dirección · Kp | ° de rueda por unidad de error | 0..50 | 1.5 |
| `DIROMAX` | Ganancias | PID de dirección · ángulo de rueda máximo que puede pedir | ° | 1..60 | 30 |
| `DIRVARIABLE` | Ganancias | Variable del PID de dirección | índice: 0=rumbo ψ fusionado IMU + GPS (°) / 1=guiñada r, giróscopo (°/s) / 2=ángulo de ruedas δ (°) | 0..2 | 0 |
| `DECLINACION` | Límites y failsafe | Declinación magnética | ° | -30..30 | -7.5 |
| `LOOKAHEAD` | Límites y failsafe | Distancia de anticipación | m | 0.2..50 | 1.5 |
| `RADIOWP` | Límites y failsafe | Radio de llegada al waypoint | m | 0.2..50 | 1 |
| `VELCRUCERO` | Límites y failsafe | Velocidad de crucero | m/s | 0.1..20 | 1 |
| `FSDATALINK` | Límites y failsafe | Sin datalink → detener tras | s | 0.5..30 | 2 |
| `FSRC` | Límites y failsafe | Sin radio Futaba → detener tras | s | 0.2..30 | 1 |
| `VOLTMIN` | Límites y failsafe | Voltaje mínimo de batería | V | 3..60 | 10.5 |
| `LOG_HZ` | Límites y failsafe | Ritmo de grabación del log de la SD (control, ruedas e IMU; en TUNING siempre 100 Hz, ICD 4.12) | Hz | 10, 20, 50, 100 | 20 |

### Quadcopter

| param_id | Bloque | Descripción | Unidad | Rango | Defecto |
|---|---|---|---|---|---:|
| `CONFIGUAV` | Plataforma | Configuración | índice: 0=Quad X / 1=Quad + | 0..1 | 0 |
| `DISTMOTORES` | Plataforma | Distancia entre motores (diagonal) | mm | 100..2000 | 450 |
| `MASAUAV` | Plataforma | Masa al despegue | kg | 0.1..30 | 1.2 |
| `EMPUJEMAX` | Plataforma | Empuje máximo por motor | g | 50..10000 | 1000 |
| `HELICE` | Plataforma | Diámetro de hélice | in | 3..30 | 10 |
| `KV` | Plataforma | Constante del motor | KV | 100..5000 | 920 |
| `ANGULOPITCHKP` | Ganancias | Ángulo pitch · Kp |  | 0..20 | 4.5 |
| `ANGULOROLLKP` | Ganancias | Ángulo roll · Kp |  | 0..20 | 4.5 |
| `ANGULOYAWKP` | Ganancias | Ángulo yaw · Kp |  | 0..20 | 4 |
| `RATEPITCHKD` | Ganancias | Rate pitch · Kd |  | 0..10 | 0.004 |
| `RATEPITCHKI` | Ganancias | Rate pitch · Ki |  | 0..10 | 0.1 |
| `RATEPITCHKP` | Ganancias | Rate pitch · Kp |  | 0..10 | 0.15 |
| `RATEROLLKD` | Ganancias | Rate roll · Kd |  | 0..10 | 0.004 |
| `RATEROLLKI` | Ganancias | Rate roll · Ki |  | 0..10 | 0.1 |
| `RATEROLLKP` | Ganancias | Rate roll · Kp |  | 0..10 | 0.15 |
| `RATEYAWKD` | Ganancias | Rate yaw · Kd |  | 0..10 | 0 |
| `RATEYAWKI` | Ganancias | Rate yaw · Ki |  | 0..10 | 0.02 |
| `RATEYAWKP` | Ganancias | Rate yaw · Kp |  | 0..10 | 0.2 |
| `ALTMAX` | Límites y failsafe | Altura máxima | m | 5..500 | 120 |
| `INCLINACIONMAX` | Límites y failsafe | Inclinación máxima | ° | 5..60 | 30 |
| `VELASCENSO` | Límites y failsafe | Velocidad de ascenso | m/s | 0.5..10 | 3 |
| `VELDESCENSO` | Límites y failsafe | Velocidad de descenso | m/s | 0.3..10 | 1.5 |
| `ACCIONFS` | Límites y failsafe | Acción | índice: 0=Volver a casa (RTL) / 1=Aterrizar / 2=Mantener posición | 0..2 | 0 |
| `FSUAV` | Límites y failsafe | Sin datalink → acción tras | s | 0.5..30 | 2 |
| `VOLTMINUAV` | Límites y failsafe | Voltaje mínimo de batería | V | 3..60 | 14 |

## 8. Uso de la librería en la Zynq (C, bare-metal)

Copiar la carpeta `c/` al proyecto de Vitis/SDK e incluir `grifo/mavlink.h` (son solo cabeceras: no hay que compilar nada aparte).

```c
#include "grifo/mavlink.h"
#define MI_SYSID 1                       /* UGV */

static mavlink_message_t rx;
static mavlink_status_t  rx_estado;

/* Llamar por CADA byte que llega de la UART del XBee (desde la interrupción o un buffer circular) */
void datalink_byte(uint8_t c) {
    if (mavlink_parse_char(MAVLINK_COMM_0, c, &rx, &rx_estado)) {
        switch (rx.msgid) {
        case MAVLINK_MSG_ID_PARAM_SET: {
            mavlink_param_set_t p;
            mavlink_msg_param_set_decode(&rx, &p);
            int i = buscar_parametro(p.param_id);             /* tu tabla de parámetros */
            if (i >= 0 && parametro_permitido(i, p.param_value))
                param_valor[i] = p.param_value;
            if (i >= 0) enviar_param_value(i);                /* eco: SIEMPRE lo que quedó */
            break;
        }
        case MAVLINK_MSG_ID_HEARTBEAT:
            ultimo_heartbeat_gcs_ms = ms_desde_arranque();    /* para el failsafe de enlace */
            break;
        /* … MISSION_*, COMMAND_LONG, GRIFO_GAIN_LOCK … */
        }
    }
}

/* Enviar System Health (llamar a 5 Hz: cada 20 ticks del contador de 100 Hz) */
void enviar_salud(void) {
    mavlink_message_t m;
    uint8_t buf[MAVLINK_MAX_PACKET_LEN];
    mavlink_msg_grifo_sensor_health_pack(MI_SYSID, 1, &m, ms_desde_arranque(),
                                         frames_ok, frames_err, 0x0F /* GPS, IMU, RC, RPi */);
    uart_datalink_escribir(buf, mavlink_msg_to_send_buffer(buf, &m));
}
```

Compilar con `-Wno-address-of-packed-member` para silenciar avisos internos de la librería (inofensivos).

**Verificado:** mensajes empaquetados en C se decodifican en Python y al revés, con bytes idénticos en los dos lenguajes; la librería compila en C99 y en C++17 (Qt).

## 9. Decisiones abiertas

- Base RTK ZED-F9P: medir si el XBee aguanta telemetría + RTCM a la vez.
- Separación entre las antenas del M9N y del ZED-F9P en cada vehículo (para corregir la diferencia entre receptores).
- Confirmar el bus del barómetro del quad y su frecuencia.
- Definir los modos propios del quad (despegue, aterrizaje) cuando se desarrolle su autopiloto.
- Sintonización: confirmar que el PID de la Zynq (Simulink) tiene la forma de 4.10 (derivada sobre la medida, anti-windup por recorte) y las unidades de las ganancias (motores: m/s → % PWM). Si no, ajustar el simulador de GRIFO para que coincida.
- Fusión del rumbo del UGV (IMU + GPS): filtro complementario definido en 10.2. Falta ajustar `FUSTAU`, `FUSVMIN` y `FUSKBIAS` en campo y decidir si el rumbo de 9 ejes (magnetómetro) se usa como respaldo parado. Más adelante, valorar un segundo ZED-F9P (moving base) para tener rumbo también parado.
- IMU (10.2): configurarla a 115200 y 100 Hz desde el programa de Yahboom, calibrar el acelerómetro montada en el UGV y hacer la prueba de signos.
- Encoders (10.3): ✅ 679,2 cuentas ×4 por vuelta de rueda (de tus pruebas). Falta: sacar el signo del IP.
- Motores (10.4): ✅ MDD10A en modo PWM + DIR y parámetro `DIFERENCIAL` (bandera de UGV_CONFIG_DRIVE). Falta: pasar el IP PWM a 20 kHz y comprobar el sentido de cada motor en la mesa.
- Servo (10.5): medir `ANGIZQ` y `ANGDER` (círculo a tope) y añadir en GRIFO el asistente de calibración con `MAV_CMD_DO_SET_SERVO`.
- Radio (10.6): CH1 = dirección, CH2 = no usado y CH3 = acelerador confirmados; CH5 = modo (SA) y CH6 = sentido (SC) confirmados; falta programar el failsafe de la T14SG (CH3 ≈ 950 µs; CH5 en Hold). Añadir `RC_CHANNELS` (1 Hz, 42 B) al presupuesto de la sección 6.
- Batería (10.7): alimentar el MDD10A directo de la batería (con fusible) en lugar de la salida de 12 V del LM2596; montar el INA226 con un shunt externo de 1,5–2 mΩ y programar la Pico (trama `$BAT`); decidir qué hace el UGV en una misión si se pierde la medida; sustituir `VOLTMIN` por los umbrales por celda en GRIFO; implementar volver a Home.
- RPi4 (10.8): unir las masas (GND) de la RPi y la Zynq; alimentar la RPi con su propio regulador de 5.1 V / 3 A; enviar el HEARTBEAT por la UART; elegir el lidar.
- XBee (10.9): comprobar en XCTU que `BR` = 1 (200 kbps) en los dos módulos y que las antenas son de 900 MHz; hacer la prueba de líneas numeradas a 10 m, 100 m, 500 m y 1 km.
- GPS1 (M9N): confirmar que están desactivadas GSV, GLL y VTG (ver 10.1) y si la placa del M9N saca el pin TIMEPULSE (PPS) para llevarlo a la PL.

## 10. Fichas de sensores

Una ficha por sensor: cómo llega a la Zynq, qué entrega, qué calcula la Zynq, qué va por el XBee a GRIFO y qué va solo al log de la SD.

### 10.1 GPS1 · u-blox M9N

| | |
|---|---|
| Conexión | UART al **PS** · **115200** 8N1 (`CFG-UART1-BAUDRATE` = 115200 en el M9N, guardado en Flash; antes 38400) |
| Protocolo | **NMEA** (texto) |
| Frecuencia de navegación | **5 Hz** (`CFG-RATE-MEAS` = 200 ms) |
| Parser | C en el PS, por interrupciones |
| PPS | **No se usa** (de momento). La hora se toma del NMEA (ver "Tiempo sin PPS") |
| Bit en SENSOR STATUS | 1 (`GPS`) · timeout 1.5 s |

**Frases que debe sacar el M9N.** A 115200 caben ~11 520 B/s. Con las frases por defecto a 5 Hz (sobre todo las GSV, que son 10–12 por época con 4 constelaciones) salen ~6–7 kB/s: cabrían (~60 %), pero a 38400 saturaban la UART. Aun así se apagan las que no se usan, para que el PS atienda menos interrupciones y el parser sea más simple. Configuración recomendada (u-center → `CFG-MSGOUT-NMEA_ID_*_UART1`, guardar en RAM + BBR + Flash):

| Frase | Para qué | Cada | B aprox. | B/s |
|---|---|---|---:|---:|
| `GGA` | hora, lat/lon, calidad del fix, satélites, HDOP, altitud, ondulación del geoide | 1 (5 Hz) | 75 | 375 |
| `RMC` | fecha, velocidad sobre el suelo, rumbo de avance, estado A/V | 1 (5 Hz) | 70 | 350 |
| `GST` | desviación típica de lat, lon y altitud (m) → `h_acc`, `v_acc` | 1 (5 Hz) | 60 | 300 |
| `GSA` | modo 2D/3D, VDOP (una por constelación, ~4) | 1 (5 Hz) | 260 | 1 300 |
| `GSV`, `GLL`, `VTG` | no se usan | **0 (apagadas)** | — | — |
| **Total** | | | | **≈ 2 300 B/s (20 % de 115200)** |

Con este margen se podría subir el M9N a 10 Hz (~4.6 kB/s, 40 %) si el guiado lo necesitara.

**De NMEA a `GPS_RAW_INT`** (1 Hz hacia GRIFO; 5 Hz al log):

| Campo MAVLink | Origen NMEA | Conversión |
|---|---|---|
| `time_usec` | RMC fecha + GGA hora UTC | µs desde 1970 |
| `fix_type` | GGA calidad + GSA modo | sin fix → 1; GSA modo 2 → 2 (2D); modo 3 → 3 (3D); GGA calidad 2 (SBAS/DGPS) → 4; 5 → 5 (RTK float); 4 → 6 (RTK fixed) |
| `lat`, `lon` | GGA `ddmm.mmmmm` y N/S, E/W | grados × 10⁷ (entero: `gg·10⁷ + mm.mmmmm·10⁷/60`; en enteros de 64 bits, sin `float`) |
| `alt` | GGA altitud MSL | mm |
| `alt_ellipsoid` | GGA altitud + ondulación del geoide | mm |
| `eph`, `epv` | GGA HDOP · GSA VDOP | × 100 (sin unidades) |
| `vel` | RMC velocidad (nudos) | cm/s = nudos × 51.444 |
| `cog` | RMC rumbo de avance (°) | cdeg (× 100). **Vacío** (parado) → 65535 |
| `satellites_visible` | GGA satélites usados | tal cual (en NMEA 4.10 GGA llega como mucho a 12) |
| `h_acc` | GST σ lat, σ lon | mm = √(σlat² + σlon²) × 1000 |
| `v_acc` | GST σ alt | mm |
| `vel_acc`, `hdg_acc` | — (NMEA no lo da) | 0 = desconocido |
| `yaw` | — | 0 = no disponible |

`GLOBAL_POSITION_INT` (5 Hz) **no** sale directo del GPS: sale de la fusión con la IMU (ficha 10.2).

**Reglas del parser.**
- La interrupción solo guarda bytes en un buffer circular y, al ver `$`, **captura el tick** de la PL. El análisis se hace fuera de la interrupción.
- Comprobar el checksum `*hh` de cada frase: válida → `frames_ok[1]++`; checksum o formato mal → `frames_err[1]++`.
- Ignorar el talker (`GP`, `GN`, `GL`…): mirar solo las tres letras de la frase.
- Campos vacíos = dato no disponible (no 0). Sin fix, GGA trae lat/lon vacíos.
- **Una época** = GGA + RMC (+ GST) con la misma hora `hhmmss.ss`. Solo cuando está completa se actualiza la posición que usan el guiado y la telemetría.

**Implementación** (GRIFO_Zynq, `sdk/src/comun/gps_nmea.c`, CPU0; probado en el PC con `sdk/test/test_gps_nmea.c`):
- Anillo de 1024 B que llena la interrupción (ID 64) y anillo de 32 ticks, uno por `$`. Se analiza cada 10 ms (~115 B), así que cabe ~0,9 s de datos si el bucle se retrasa; si se llena, los bytes perdidos se cuentan (`desbordes`) y las frases rotas van a `frames_err[1]`.
- La época se publica al tener GGA + RMC con la misma hora. Su `tick_epoca` es el del `$` de la primera de las dos. La GST de esa hora, que u-blox saca después, completa `h_acc` y `v_acc` de la época ya publicada.
- `fix_type`: GGA calidad 0 → 1; 1 → 2 o 3 según la última GSA (3 si no llegó); 2 → 4; 4 → 6; 5 → 5; 6 (estima) → 1. RMC `V` fuerza 1.
- Parado, el RMC trae el rumbo vacío: en la pizarra `cog_deg = -1` (en `GPS_RAW_INT`, 65535; en `$GUGPS`, -1.0). El guiado no corrige la dirección mientras no haya rumbo (hasta que esté la fusión).
- `SENSOR STATUS` bit 1: frase válida en los últimos 1,5 s. El ZED-F9P usa el mismo lector (bit 4, ID 66).

**Tiempo sin PPS.** `GRIFO_TIME_SYNC` (1 Hz) se rellena así mientras no haya PPS:
- `time_unix_usec` = hora UTC de la época (GGA + RMC);
- `ticks_pps` / `subticks_pps` = tick capturado en el `$` de la **primera frase** de esa época;
- `clk_hz` = **0** (indica a GRIFO y al datalogger que la referencia es NMEA, no PPS).

Error esperado: el M9N saca el NMEA unos decenas de ms después de la época, y una frase tarda ~7 ms en llegar a 115200. Queda un retraso casi fijo de ~20–60 ms con unos ms de variación: suficiente para alinear el log con la hora UTC, no para medir tiempos finos. Con el PPS en la PL se baja a < 1 µs.

**Log de la SD.** Todas las frases NMEA crudas, cada una con el tick de su `$` (≈ 2.3 kB/s). Así se puede reprocesar el GPS en MATLAB sin depender del parser.

### 10.2 IMU · Yahboom 10 ejes (módulo CMP10A)

| | |
|---|---|
| Módulo | Yahboom IMU de 10 ejes con núcleo **CMP10A**, versión sin GPS: giróscopo, acelerómetro, magnetómetro y barómetro, con su propio procesador que calcula la actitud (filtro de Kalman) |
| Alimentación | 3,3–5 V (regulador propio). Pines TTL compatibles con 3,3 V: **va directa a la Zybo** |
| Conexión | Pines TX/RX/GND/5V → **AXI UART Lite · IMU a 115200** (PL) → CPU0. El USB-C (CP2102) es solo para configurarla desde el PC |
| Protocolo | Estilo WitMotion: tramas de **11 bytes** que empiezan por `0x55` |
| Parser | C en la CPU0, por interrupciones: la interrupción guarda bytes y captura el tick (`sdk/src/comun/imu_cmp10a.c` en GRIFO_Zynq) |
| Bit en SENSOR STATUS | 2 (`IMU`) · timeout 1.0 s |

**Sustituye a la BNO085** (decisión de diciembre de 2026). Comparación:

| | BNO085 (antes) | Yahboom CMP10A (ahora) |
|---|---|---|
| Giróscopo para la fusión y el lazo de guiñada | Solo en la fase 2 (SH-2 a 3 Mbaud) | **Desde el principio** (trama `0x52`) |
| Velocidad de la UART | 115200 (RVC) → **3 Mbaud** (SH-2), con Clocking Wizard en la PL | **115200**, como las demás UART |
| Protocolo | RVC (19 B) y luego SHTP con la librería de CEVA | Una sola trama fija de 11 B: un lector de ~100 líneas de C |
| Modo | Jumpers PS0/PS1; el I²C se bloqueaba en la Zynq | Siempre UART; se configura una vez por USB con el programa del PC |
| Frecuencia | 100 Hz fijos (RVC) | Configurable, 0,2–200 Hz (usamos 100 Hz) |
| Sensores | Giro, acel, magnetómetro | Giro, acel, magnetómetro **y barómetro** |
| Rumbo absoluto | Rotation Vector (fase 2) | Algoritmo de 9 ejes (con el magnetómetro calibrado) |
| Lo que se pierde | — | Su estimador es más sencillo que el de la BNO085 (sin calibración dinámica). No importa en GRIFO: el rumbo lo calcula nuestra fusión con el giróscopo y el GPS |

En resumen: menos piezas (sin fase 2, sin Clocking Wizard, sin librería SH-2), el giróscopo desde el primer día y el mismo tipo de UART que el resto.

#### Configuración (una vez, desde el programa de Yahboom en un PC con Windows, por USB, antes de instalarla en el UGV)

La configuración se guarda en el módulo. Los valores de fábrica son **9600 baudios y 10 Hz**, que no sirven para el control.

| Ajuste en el programa | Registro | Valor para GRIFO | Fábrica |
|---|---|---|---|
| Communication Rate | `BAUD` (0x04) | **115200** | 9600 |
| Output Rate | `RRATE` (0x03) | **100 Hz** (código `0x09`) | 10 Hz (`0x06`) |
| Content | `RSW` (0x02) | **Acceleration + Velocity + Angle** (`0x000E`); añadir Mag (`0x001E`) solo si se usa el rumbo de 9 ejes | — |
| Algorithm | `AXIS6` (0x24) | **6 ejes** (`1`) para empezar; 9 ejes (`0`) cuando la IMU esté en su sitio y con el magnetómetro calibrado | — |
| Installation direction | `ORIENT` (0x23) | Horizontal | Horizontal |
| Gyro stabilization | — | Activado (corrige solo el sesgo del giróscopo cuando está quieta) | Activado |

Ocupa 3 tramas × 11 B × 100 Hz = **3 300 B/s, el 29 % de la UART** (38 % con el magnetómetro).

Si algún día hay que configurarla desde la Zynq, los comandos son de 5 bytes `FF AA reg dato_bajo dato_alto`:
desbloquear `FF AA 69 88 B5` → escribir los registros → guardar `FF AA 00 00 00`.
(El código de cada velocidad en `BAUD` no está en la documentación revisada: cambiarla siempre desde el programa del PC.)

#### Tramas que se usan

Cada trama: `0x55`, tipo, 8 bytes de datos (4 × int16 little-endian) y checksum = suma de los 10 bytes anteriores (módulo 256).

| Tipo | Contenido | Escala |
|---|---|---|
| `0x51` | Aceleración X, Y, Z (+ temperatura) | valor / 32768 × 16 g |
| `0x52` | Velocidad angular X, Y, Z | valor / 32768 × 2000 °/s |
| `0x53` | Ángulos roll, pitch, yaw | valor / 32768 × 180 ° (±180°) |
| `0x54` | Campo magnético X, Y, Z | crudo (solo 9 ejes y log) |

El 4.º valor de `0x51`–`0x53` (temperatura o versión) solo va al log.

**Reglas del parser.**
- Buscar `0x55`, leer 10 bytes más y comprobar el checksum. Bien → `frames_ok[2]++`; mal → `frames_err[2]++` y volver a buscar `0x55` desde el byte siguiente.
- El conjunto `0x51`+`0x52`+`0x53` de un mismo instante llega seguido: la medida se da por **completa al llegar la `0x53`**, con el tick capturado en el `0x55` de la `0x51`.
- Si pasan más de 20 ms sin un conjunto completo (100 Hz → 10 ms), se cuenta como perdido en `frames_err[2]`.

**Calibraciones** (desde el programa del PC, con la IMU ya montada en el UGV):
- **Acelerómetro:** el UGV en una superficie horizontal → *Acceleration* y *Angle Reference*. Roll y pitch quedan cerca de 0°.
- **Magnetómetro** (solo para 9 ejes): girar el UGV completo despacio, más de 360° sobre cada eje, con la IMU a **más de 20 cm** de motores, batería y cables de potencia.
- **Poner el rumbo a 0** (solo 6 ejes): *Reset Z axis angle*. GRIFO no lo necesita, porque la fusión toma el rumbo del GPS.

#### Ejes y signos

GRIFO y MAVLink usan **NED**: X adelante, Y a la derecha, Z abajo; el rumbo crece **girando a la derecha** (0° = norte).
El módulo usa **Z arriba**: su yaw y su giro en Z crecen girando a la **izquierda**. Con la IMU montada con su eje **X hacia el frente** del UGV, la conversión propuesta es:

| Magnitud NED | Desde la IMU | Verificar |
|---|---|---|
| Velocidad de guiñada `r` | **−gz** | girar a la derecha → `r` positiva |
| Rumbo relativo (6 ejes) | **−yaw** | girar a la derecha → aumenta |
| Rumbo absoluto (9 ejes) | **90° − yaw** (con yaw = 0 su eje Y apunta al norte) | apuntar el frente al norte → ~0° + `DECLINACION` |
| Pitch | pitch o −pitch | levantar el frente → positivo |
| Roll | roll o −roll | bajar el lado derecho → positivo |

**La tabla se confirma con la prueba de signos** en la mesa la primera vez, y los signos quedan fijos en el código (`imu_cmp10a.h`).

#### Fusión del rumbo (IMU + GPS) · filtro complementario

Se ejecuta en la **CPU0** (control) a **100 Hz**, con cada medida completa de la IMU. El giro de cada paso sale del giróscopo:
Δψ = (r − b̂) · dt, con r = −gz (NED) y b̂ el sesgo estimado. El yaw que calcula el propio módulo solo va al log (y sirve para comparar).

```
Cada trama de la IMU (100 Hz):
    ψ̂ ← ajustar_±180( ψ̂ + Δψ )

Cada época del GPS (5 Hz), solo si es fiable:
    v_gps > FUSVMIN  y  el UGV va hacia adelante (encoders)  y  fix 3D o mejor  y  cog válido
    e  = ajustar_±180( cog_gps − ψ̂ )
    ψ̂ ← ψ̂ + (dt_gps / FUSTAU) · e        (corrige el rumbo)
    b̂ ← b̂ − FUSKBIAS · e · dt_gps        (corrige el sesgo del giróscopo)
```

- **Por qué funciona:** el giróscopo es bueno a corto plazo pero se desvía; el rumbo de avance del GPS no se desvía, pero solo existe en movimiento y es ruidoso. Con `FUSTAU` de 5–10 s, el GPS corrige despacio y el ruido no pasa al rumbo.
- **Hacia adelante:** con un Ackermann a baja velocidad, el rumbo de avance del GPS coincide con el rumbo del vehículo. En **marcha atrás** difiere 180°, por eso solo se corrige avanzando.
- **Arranque:** mientras no haya rumbo inicial, ψ̂ no es válido y el Checklist debe marcarlo. Se inicializa con el primer `cog` fiable (avanzando unos metros) o, con el algoritmo de 9 ejes, con el rumbo absoluto de la IMU + `DECLINACION`.
- El GPS da **norte verdadero**: `DECLINACION` solo se usa con el rumbo del magnetómetro.

**Implementación** (GRIFO_Zynq, `sdk/src/cpu0/fusion_cpu0.c`; probada en el PC con `sdk/test/test_fusion_cpu0.c`, UGV simulado con sesgo de 0,5 °/s y cog con ±3° de ruido: error máximo 1,1° en un circuito con curvas, deriva de 0,2° en 60 s parado). Además de lo anterior:
- **Arranque:** ψ̂ se inicializa con el `cog` cuando **3 épocas fiables seguidas** coinciden en ±10° (unos 0,6 s avanzando a más de `FUSVMIN`). Hasta entonces `rumbo_valido = 0` y la CPU0 **rechaza AUTO y RTL** con el evento 18 «Sin rumbo: avanza unos metros». En la práctica: tras encender, avanzar unos metros en MANUAL.
- **Sin girar fuerte:** una época solo corrige si |r| < 30 °/s, porque en curva el `cog` va retrasado.
- **Sesgo parado:** con los encoders a 0 durante 1 s el giro real es 0, así que b̂ sigue la media del giróscopo (constante de 5 s). El rumbo apenas deriva mientras el UGV espera.
- **Sin IMU** durante 1 s: `rumbo_valido = 0` (vuelve solo cuando vuelve la IMU).
- El rumbo de 9 ejes (magnetómetro) aún no se usa para arrancar.

Parámetros (de momento fijos en el código con estos defectos; se añadirán a la pestaña Plataforma UGV):

| Nombre | Descripción | Unidad | Rango | Defecto |
|---|---|---|---|---|
| `FUSTAU` | Constante de tiempo de la corrección del GPS | s | 1..60 | 8 |
| `FUSVMIN` | Velocidad mínima para usar el rumbo del GPS | m/s | 0.1..2 | 0.5 |
| `FUSKBIAS` | Ganancia de la corrección del sesgo del giróscopo | 1/s | 0..0.1 | 0.01 |

#### Qué va a GRIFO y qué al log

| Destino | Qué | Frecuencia |
|---|---|---|
| XBee → GRIFO | `ATTITUDE`: roll, pitch, **yaw = ψ̂ fusionado**; `rollspeed`/`pitchspeed`/`yawspeed` del giróscopo | 5 Hz |
| XBee → GRIFO | `GLOBAL_POSITION_INT.hdg` = ψ̂ (cdeg) | 5 Hz |
| XBee → GRIFO | `GRIFO_SENSOR_HEALTH`: bit 2 de `status`, `frames_ok[2]`, `frames_err[2]` | 5 Hz |
| Log de la SD | Tramas crudas de la IMU con su tick (3 × 11 B a 100 Hz ≈ 3.3 kB/s) | 100 Hz |
| Log de la SD | ψ̂, yaw de la IMU, `cog` del GPS, velocidad del GPS, b̂ y un indicador "corrigió en esta época" | 100 Hz (los del GPS, 5 Hz) |

### 10.3 Encoders de las ruedas traseras

| | |
|---|---|
| Tipo | **Efecto Hall**, de cuadratura (A y B), integrado en cada motor |
| Resolución | **679,2 cuentas ×4 por vuelta de la rueda** (la que usa la fórmula de RPM de tus pruebas). Equivale a ~170 pulsos por canal por vuelta de rueda. `ENCODERCPR` × `REDUCCION` × 4 debe dar 679,2 |
| Salida | Colector abierto con pull-up a **3.3 V**, directo a pines de la PL |
| Decodificación | **En la PL**: tu IP `GEARMOTOR_DECODER` (`FSM_ENCODER` + `CLK_DIV_100ms`). Da las cuentas ×4 de una ventana de 100 ms, cada 110 ms, **sin signo**. Driver: GRIFO_Zynq `sdk/src/cpu0/perifericos_pl.h` |
| Mejoras previstas | Sacar el sentido (`ts_reg`) en el bit 16; sincronizar A y B con 2 flip-flops; pasar a contador libre de 32 bits con copia a 100 Hz (lo que describe esta ficha). Hasta entonces, la CPU0 pone el signo del último PWM pedido y la velocidad se actualiza a ~9 Hz |

**Resuelto con tus pruebas (679,2 cuentas por vuelta).** Texto original de la comprobación: Los encoders Hall que vienen montados en motores de este tipo suelen dar **11–16 pulsos por vuelta del motor**; 2048 es más típico de un encoder óptico. Prueba: con el contador de la PL en ×4, girar la rueda **una vuelta exacta** a mano. El contador debe sumar `4 × ENCODERCPR × REDUCCION`:

| Si es… | Cuentas por vuelta de rueda (×4) | Frecuencia por canal a 2 m/s | Resolución de velocidad a 100 Hz |
|---|---:|---:|---:|
| 2048 pulsos/vuelta del motor, reducción 30 | 245 760 | ~356 kHz | 0.00014 m/s |
| 11 pulsos/vuelta del motor, reducción 30 | 1 320 | ~1.9 kHz | 0.026 m/s |

- Con 2048, las señales llegan a **cientos de kHz**: el pull-up del colector abierto debe ser **fuerte** (1–2.2 kΩ) para que los flancos no se redondeen. Mirar A y B con el osciloscopio a velocidad máxima.
- Con 11–16, la medida a 100 Hz es **gruesa a baja velocidad** (saltos de 0.026 m/s). Remedio en la PL: medir también el **tiempo entre flancos** y usar 1/periodo cuando haya pocos pulsos por tick.

**Qué hace la PL** (por rueda):
1. **Sincronizar** A y B con dos flip-flops y filtrar pulsos de menos de ~200 ns.
2. Decodificar en **×4** (los 4 flancos) y llevar un contador **con signo de 32 bits** (posición).
3. En cada **tick de 10 ms**, copiar el contador a un registro que lee el PS (así la izquierda y la derecha se miden en el mismo instante).
4. Contar los **errores de cuadratura** (A y B cambian a la vez: pulso perdido o ruido) en otro registro.

**Qué hace el PS** (100 Hz):
```
Δn = n[k] − n[k−1]                           (resta en enteros: soporta la vuelta del contador)
ω_rueda = 2π · Δn / (4 · ENCODERCPR · REDUCCION · 0.01 s)     [rad/s]
v_rueda = ω_rueda · RADIORUEDA                                [m/s]
```
`INVERTIRMOTORIZQ` / `INVERTIRMOTORDER` invierten el signo del encoder **y** del PWM de su motor.

**Detección de fallos** (en el PS, cada tick):
- Motor con PWM > 20 % y Δn = 0 durante 0.3 s → **encoder sin señal o rueda bloqueada**: el vehículo pasa a HOLD y avisa con `STATUSTEXT` ("Encoder izq sin señal").
- Errores de cuadratura que aumentan rápido → ruido en el cable: avisar con `STATUSTEXT`.

### 10.4 Motores de tracción, driver y control de velocidad

| | |
|---|---|
| Motores | 2 × motorreductor de 12 V, **500 rpm** en la salida (sin carga), rueda de 11 cm |
| Driver | **Cytron MDD10A Rev 2.0** (2 canales, hasta 10 A, 5–30 V), sin medida de corriente ni salida de fallo |
| Mando | **PWM + DIR por canal** (modo signo-magnitud del MDD10A), PWM a **20 kHz**. Con tus IP: `PWM_OUT_x` → PWMx y `MOTOR_xF` → DIRx (DIR = 1 adelante); `MOTOR_xR` viene de un diseño para L298N y no se usa (la CPU0 lo deja a 0). El IP `PWM_2KHZ_PULSE` debe ir a periodo 5000 (`counter = 4999`); la CPU0 usa `PWM_PERIODO` = 5000. Si un motor gira al revés: `INVERTIRMOTORIZQ` / `INVERTIRMOTORDER` |
| Servo de dirección | Futaba S3102 (micro), **50 Hz, 1000–2000 µs**, con tu IP `STD_SERVO` (1 µs = 100 ciclos de 100 MHz) |
| PID de velocidad | En el **PS**, función generada desde MATLAB/Simulink (`VELOCITY_CONTROLLER_STEP()` o similar), llamada a **100 Hz** |

**Velocidad máxima real.** 500 rpm × π × 0.11 m = **2.88 m/s sin carga**; con carga, unos 2.3–2.6 m/s. `VELMAX` = 2.0 m/s deja margen para que el PID pueda corregir.

**Cadena de control a 100 Hz** (en cada tick, en este orden):
```
1. Leer encoders               → v_izq, v_der
2. Decidir la referencia según el modo (MANUAL / AUTO / HOLD / TUNING)
                               → v_ref, δ_ref
3. Diferencial electrónico     → v_ref_izq, v_ref_der
4. PID izquierdo y derecho     → u_izq, u_der (% de PWM, −100..100)
5. Escribir PWM + DIR en la PL; servo con δ_ref
```

**Guiado** (GRIFO_Zynq `sdk/src/cpu0/guiado_cpu0.c`, cada 10 ms salvo en TUNING):
- **AUTO: persecución pura** sobre el tramo wp[k−1] → wp[k]. Se proyecta la posición sobre el tramo y se toma un punto objetivo `LOOKAHEAD` metros por delante (sin pasar de wp[k]). Rumbo de referencia ψ_ref = rumbo al punto objetivo; α = ψ_ref − ψ (ψ fusionado, o el COG del GPS mientras la fusión no es válida); curvatura κ = 2·sen(α)/`LOOKAHEAD`; δ_ref = atan(`BATALLA`·κ), recortado a `ANGULOMAX`; r_ref = v·κ.
- **Llegada:** dentro del radio del waypoint (`param2`, o `RADIOWP`) **o al pasarlo de largo** (avance sobre el tramo ≥ su longitud), para no dar vueltas alrededor. Tras el último: HOLD + evento 10.
- **RTL:** el mismo guiado en línea recta desde donde estaba hasta Home; al llegar, HOLD + evento 19.
- **Velocidad:** `VELCRUCERO`; en el último punto frena con la mitad de `FRENADOMAX` para parar dentro del radio; rampa de `ACELMAX` al acelerar y `FRENADOMAX` al frenar.
- **MANUAL:** v_ref = sentido (CH6) × acelerador (CH3, 1000–2000 µs) × `VELMAX`; δ_ref = (CH1 − 1500)/500 × `ANGULOMAX`. **HOLD:** todo a 0 y dirección al centro.
- **Sin posición** (fix < 3D o sin época nueva en 1 s) en AUTO o RTL: se para; si dura más de 1 s, HOLD + evento 20.
- Probado en el PC en lazo cerrado con un modelo de bicicleta (misión de 4 WP, 1,2 m/s, lookahead 2,5 m): error transversal en recta < 0,2 m y parada a 1,9 m del último WP (`sdk/test/test_guiado_cpu0.c`, que también escribe un log `$GU` para GRIFO).

**Diferencial electrónico (Ackermann).** En una curva la rueda exterior recorre más camino. Con el ángulo de dirección δ (positivo a la derecha, como el rumbo), la batalla L = `BATALLA` y el ancho de vía trasero T = `VIA`:
```
k = T · tan(δ) / (2 · L)
v_ref_izq = v_ref · (1 + k)        (a la derecha, la izquierda es la exterior)
v_ref_der = v_ref · (1 − k)
```
Con los valores actuales (T = 0.233 m, L = 0.340 m) y δ = 30°: k = 0.20, es decir, **±20 %** entre ruedas. Notas:
- Usar el δ **que el servo ya alcanzó**, no el pedido: el servo no tiene realimentación, así que se estima limitando el cambio de δ_ref con `VELSERVO` (180 °/s).
- Si la rueda exterior pasaría de `VELMAX`, bajar `v_ref` para las dos (mantener la proporción).
- Parámetro `DIFERENCIAL` (0 = apagado, 1 = encendido, por defecto), para poder comparar en Sintonización.

**Ganancias del PID ajustables desde GRIFO.** Para que `PARAM_SET` (pestaña Sintonización) cambie las ganancias sin recompilar, en el modelo de Simulink las ganancias deben ser **parámetros ajustables**: `Kp`, `Ki`, `Kd`, `IMAX` y `OMAX` como entradas del bloque o con clase de almacenamiento `ExportedGlobal`. Así quedan como variables globales en el C generado, y el manejador de `PARAM_SET` las escribe (**solo con el vehículo en HOLD o TUNING**, y con el bloqueo de ganancias abierto, ver 4.3).

**Quién manda: radio Futaba y GRIFO.** La FSM general del PS lee un interruptor de la Futaba:

| Pulso del canal | Modo de la radio | Quién manda |
|---|---|---|
| < 1200 µs | **MANUAL** | La radio: v_ref y δ_ref salen de los sticks. GRIFO **no** puede cambiar el modo |
| 1200–1700 µs | **HOLD** (central) | Nadie mueve el vehículo: motores a 0 y dirección al centro. GRIFO solo puede leer y enviar parámetros |
| > 1700 µs | **AUTO** | GRIFO: misión, HOLD, TUNING… con `MAV_CMD_DO_SET_MODE` |

- **Histéresis de 50 µs:** se entra en MANUAL por debajo de 1200 µs y se sale por encima de 1250 µs; se entra arriba por encima de 1700 µs y se sale por debajo de 1650 µs. Lo mismo para el sentido (CH6: arriba > 1700 µs adelante, abajo atrás).
- La radio en MANUAL **siempre** gana: es la seguridad del operador de campo.
- **Cómo lo aplica la CPU0** (`sdk/src/cpu0/modos_cpu0.c`): abajo y centro mandan **siempre** (MANUAL y HOLD en cada tick). Arriba manda GRIFO: **al subir** el interruptor intenta AUTO (si no se puede, queda en HOLD con el evento 18 y el motivo); después GRIFO elige con `DO_SET_MODE` (176, `param2` = `GRIFO_MODE`), `NAV_RETURN_TO_LAUNCH` (20) o `MISSION_START` (300), y los failsafes pueden bajar a HOLD sin que el interruptor vuelva a subir el modo. Al arrancar no se actúa sobre la posición del interruptor (arriba no entra solo en AUTO). Con la radio perdida el interruptor no cuenta.
- **Condiciones** (si no se cumplen: `COMMAND_ACK` DENIED + evento 18): **AUTO** interruptor arriba, enlace, armado, ganancias bloqueadas, misión con Home + 1 waypoint, origen WP0 y rumbo válido · **RTL** interruptor arriba, enlace, armado, Home, origen WP0 y rumbo válido · **TUNING** interruptor arriba, enlace, armado, radio presente y ganancias desbloqueadas · **HOLD** siempre (salvo con el interruptor abajo) · **MANUAL** solo con el interruptor.
- **Armar** (`COMPONENT_ARM_DISARM`, 400, `param1` = 1): solo en HOLD y sin `CRC_MISMATCH`. **Desarmar** siempre se acepta y pasa a HOLD (en MANUAL sigue en MANUAL: MANUAL no necesita estar armado).
- El modo actual va a GRIFO en `HEARTBEAT.custom_mode`.

**Qué va a GRIFO y qué al log**

| Destino | Qué | Frecuencia |
|---|---|---|
| XBee → GRIFO | `UGV_CONTROL_STATUS`: v_ref y v, ψ_ref y ψ, r_ref y r, δ_ref, referencias y medidas de cada rueda (rad/s), salidas de los PID (d%), PWM del servo y origen de las referencias | 5 Hz |
| XBee → GRIFO | `SERVO_OUTPUT_RAW`: PWM de los dos motores y del servo | 1 Hz (5 Hz en AJUSTE EN MESA) |
| XBee → GRIFO | `STATUSTEXT`: fallos de encoder o rueda bloqueada | cuando ocurre |
| Log de la SD | Contadores crudos de los dos encoders, errores de cuadratura, v_ref, v_ref de cada rueda, v medida, u, PWM, DIR, δ_ref y modo | 100 Hz (~100 B por tick ≈ 10 kB/s) |

### 10.5 Servo de dirección

| | |
|---|---|
| Servo | Futaba **S3102** (micro), 50 Hz, 1000–2000 µs |
| Generación | **PL**: el PS escribe el ancho de pulso (µs) en un registro |
| Alimentación | 5 V desde un regulador **LM2596** de 2 A |
| Topes | No hay topes mecánicos: la dirección no toca nada entre 1000 y 2000 µs |
| Asimetría medida | Hacia la izquierda gira **~5° menos** que hacia la derecha |

**Alimentación.** El LM2596 de 2 A sobra para un micro servo (consume ~0.5–0.8 A al bloquearse). Poner un **condensador de 470–1000 µF** junto al conector del servo para absorber los picos. Si el regulador alimenta también la lógica (Zynq, RPi), separar el servo en su propio regulador.

**Calibración de la dirección (con la asimetría).** Un solo ángulo máximo no basta si la izquierda gira menos. Se usa una conversión **por tramos**, cada lado con su ángulo medido:
```
δ ≥ 0 (derecha):    pulso = PWMCENTRO + δ / ANGDER · (PWMMAX − PWMCENTRO)
δ < 0 (izquierda):  pulso = PWMCENTRO + δ / ANGIZQ · (PWMCENTRO − PWMMIN)
```
- `ANGDER` y `ANGIZQ` (nuevos): ángulo **medido** de las ruedas con `PWMMAX` y con `PWMMIN`.
- `ANGULOMAX` (el límite que pide el guiado) debe ser **≤ el menor** de los dos, para que el UGV gire igual a ambos lados.
- `PWMCENTRO` es el que deja el UGV **recto**: así el `BIAS` ya no hace falta (se deja en 0, o se quita).
- `INVERTIRSERVO` se aplica antes de la conversión (δ → −δ).
- La PL recorta siempre el pulso a `PWMMIN`..`PWMMAX`.

**Cómo medir el ángulo sin transportador.** Con la dirección a tope, conducir despacio un círculo completo y medir su **radio R** (al centro del eje trasero). Entonces δ = atan(L / R), con L = `BATALLA`. Es más exacto que medir la rueda, porque en un Ackermann cada rueda delantera tiene un ángulo distinto.

**Ajuste desde GRIFO.** Para centrar y medir desde la GCS, sin tocar la emisora: el comando estándar **`MAV_CMD_DO_SET_SERVO`** (183; param1 = número de salida, param2 = pulso en µs). El vehículo lo acepta **solo en HOLD**, y el servo vuelve a centro al salir de HOLD. En GRIFO se añadirá un asistente en Plataforma UGV: mover el servo a un pulso, ver el UGV y guardar `PWMCENTRO`, `ANGIZQ` y `ANGDER`.

Parámetros nuevos (pestaña Plataforma UGV, grupo Dirección):

| Nombre | Descripción | Unidad | Rango | Defecto |
|---|---|---|---|---|
| `ANGDER` | Ángulo de las ruedas con `PWMMAX` (a la derecha) | ° | 1..60 | 30 |
| `ANGIZQ` | Ángulo de las ruedas con `PWMMIN` (a la izquierda) | ° | 1..60 | 25 |

### 10.6 Radio Futaba

| | |
|---|---|
| Emisora | Futaba **T14SG** |
| Receptor | Futaba **R7008SB** (salidas PWM por canal; también tiene S.BUS y S.BUS2, no usados) |
| Lectura | La **PL** mide el ancho de pulso de cada canal; el PS lo lee en registros |
| Bit en SENSOR STATUS | 3 (`RC`) · timeout 1.0 s |

**Canales** (confirmados en la T14SG):

| Canal | Mando | Uso |
|---|---|---|
| CH1 ✔ | Stick de dirección (STEER) | δ en MANUAL |
| CH2 ✔ | **No usado** | La PL no lo lee |
| CH3 ✔ | Stick del acelerador (THROTTLE, no vuelve al centro) | Magnitud de la velocidad en MANUAL · **canal de failsafe** |
| CH4 | No usado | La PL no lo lee |
| CH5 ✔ | **AUX1 · interruptor SA** (3 posiciones) | **Modo:** abajo < 1200 µs MANUAL · centro HOLD · arriba > 1700 µs AUTO (ver 10.4) · bit 3 de SENSOR STATUS |
| CH6 ✔ | **AUX2 · interruptor SC** (3 posiciones) | **Sentido en MANUAL:** arriba adelante · centro **neutro** (motores a 0) · abajo atrás |

La PL lee **6 canales** (CH1–CH6); CH2 y CH4 se leen pero no se usan.

- **SA debe ser de 3 posiciones** (en la T14SG lo es): la posición central es HOLD. Comprobar en **Linkage Menu → End Point** que las tres posiciones dan ~1000, ~1500 y ~2000 µs.
- **SC:** los mismos umbrales que el modo (1200 / 1700 µs con histéresis). El centro neutro es la posición segura: si el interruptor queda a medio camino, el UGV no avanza.

**MANUAL: dos formas, elegibles con un parámetro.**

| `MANUALPID` | Qué hace el acelerador | Para qué |
|---|---|---|
| **0** (para empezar) | PWM directo a los motores: `u = sentido × acelerador × MANUALMAX` (%) | Funciona sin el PID: primeras pruebas |
| **1** | Consigna del PID: `v_ref = sentido × acelerador × VELMAX` | Misma velocidad con la batería llena o baja; el diferencial electrónico también funciona en manual |

En las dos formas:
- **Rampa:** el PWM (o `v_ref`) no cambia más de `ACELMAX`/`FRENADOMAX` por segundo, para proteger las reductoras.
- **Cambio de sentido seguro:** si el interruptor de sentido cambia con el vehículo en marcha, primero se frena a 0 y después se invierte.
- **Zona muerta:** acelerador por debajo del 5 % = 0.

**Failsafe de la emisora (programar en la T14SG, menú Fail Safe).**
1. **CH3 (acelerador):** reducir su recorrido normal (ATV/End Point) a ~1100–1900 µs y poner su F/S **por debajo**, en ~950 µs. La PL toma **CH3 < 1000 µs** como **radio perdida**.
2. **CH5 (modo, SA) y CH6 (sentido, SC):** F/S en **"Hold"** (mantener el último valor), para que el modo no cambie al perder la radio.
3. **Probarlo:** con las ruedas en el aire, apagar la emisora y mirar en GRIFO (System Health) que el RC pasa a rojo.

La PL también da la radio por perdida si **no llegan pulsos** en algún canal (receptor desconectado o sin alimentación).

**Qué hace el UGV en cada caso**

| Modo | Se pierde la radio Futaba (`FSRC`) | Se pierde el datalink (`FSDATALINK`) |
|---|---|---|
| **MANUAL** | **HOLD** | Sigue en MANUAL (manda la radio) |
| **HOLD** | Sigue en HOLD | Sigue en HOLD |
| **AUTO** | **Sigue la misión** (manda GRIFO) | **HOLD** (sin datalink no llegan las correcciones RTK) |
| **TUNING** | HOLD | HOLD (además del watchdog de 10.4) |

**Al volver la radio:** el modo se toma del interruptor, pero **MANUAL no arranca** hasta que el acelerador vuelva por debajo del 5 %. Así el UGV no sale disparado si el stick quedó subido.

**Qué va a GRIFO y qué al log**

| Destino | Qué | Frecuencia |
|---|---|---|
| XBee → GRIFO | `RC_CHANNELS` (estándar, 42 B): los 7 canales en µs y `rssi` = 255 (desconocido). GRIFO puede mostrar la posición del interruptor de modo y usarla en el Checklist | 1 Hz |
| XBee → GRIFO | `GRIFO_SENSOR_HEALTH`: bit 3 de `status`, `frames_ok[3]`, `frames_err[3]` | 5 Hz |
| XBee → GRIFO | `STATUSTEXT`: "Radio perdida" / "Radio recuperada" | cuando ocurre |
| Log de la SD | Los 7 canales en µs, el modo de la FSM y el indicador de radio perdida | 50 Hz |

Parámetros nuevos (pestaña Plataforma UGV, grupo Tracción y límites):

| Nombre | Descripción | Unidad | Rango | Defecto |
|---|---|---|---|---|
| `MANUALPID` | MANUAL por PWM directo (0) o por el PID de velocidad (1) | índice | 0..1 | 0 |
| `MANUALMAX` | PWM máximo en MANUAL directo | % | 10..100 | 50 |

### 10.7 Batería y alimentación

| | |
|---|---|
| Baterías | **LiPo 3S 5000 mAh** o **LiPo 6S 5000 mAh** (las dos sirven en la misma centralita) |
| Bit en SENSOR STATUS | 8 (`BAT`) · timeout 1.0 s (SENSOR STATUS ampliado a 16 bits) |
| Centralita | Condensador de 1000 µF / 35 V en la entrada y 3 × LM2596: **3.3 V**, **5 V** y **12 V** |
| Motores | MDD10A alimentado desde la salida de **12 V** del LM2596 (situación actual) |
| Medida | **INA226** (voltaje y corriente) leído por una **Raspberry Pi Pico**, que filtra y envía por UART a la Zynq (ver «Medida») |

**⚠️ Revisar la alimentación de los motores.**
- El LM2596 solo **baja** el voltaje: con la **3S** (12.6 → 9.9 V) la salida de "12 V" da ~10.5 V llena y ~8 V baja. Con la 6S sí da 12 V.
- Un LM2596 entrega **2–3 A**. Dos motores al arrancar, o con una rueda frenada, piden más: el regulador se calienta o se corta, y la caída puede **reiniciar la Zynq**, que cuelga de la misma batería.
- **Recomendado:** el MDD10A **directo a la batería**, con su propio fusible (10–15 A) y su interruptor. El MDD10A es la **Rev 2.0** (confirmado): admite de 5 a 30 V, así que vale para la 3S y la 6S (25.2 V llena). Los LM2596 quedan solo para la electrónica.
- Con la **6S** directa, los motores de 12 V recibirían hasta 25 V: el PS limita el PWM con **compensación de voltaje**: `u_aplicado = u · MOTORVNOM / V_bat` (con `MOTORVNOM` = 12 V), recortado a ±100 %. Con la 3S el factor queda en ~1 y además el PID ve siempre la misma "ganancia" de motor aunque la batería baje.
- El condensador de 35 V aguanta los 25.2 V de la 6S, pero justo para los picos que devuelven los motores: mejor **50 V**.

**Medida: INA226 → Raspberry Pi Pico → UART → Zynq.** La Pico hace el trabajo lento y delicado (I²C, filtros, carga consumida) y la Zynq solo recibe un dato limpio, como con el resto de sensores. Así la Zynq no usa I²C.

```
Batería ──[shunt externo]──► INA226 (módulo) ──I²C──► Pico ──UART 115200, $BAT a 10 Hz──► AXI UART Lite · BAT ──► CPU1 ──OCM──► CPU0
```

| | |
|---|---|
| INA226 | Mide el voltaje del bus (hasta **36 V**: vale para 3S y 6S) y la caída en el shunt (±81,92 mV, resolución 2,5 µV). Dirección I²C `0x40` |
| Shunt | **Externo, en el positivo de la batería**, en serie con todo el consumo. ⚠️ Los módulos INA226 baratos traen un shunt `R100` (0,1 Ω → solo **0,8 A**) o `R010` (10 mΩ → 8 A): no sirven para los picos de los motores. Usar un shunt de **75 mV / 50 A (1,5 mΩ)** o de 2 mΩ, quitar el del módulo y llevar sus dos extremos a IN+ / IN− |
| Rango con 1,5 mΩ | Hasta **54 A**, resolución ~1,7 mA |
| Pico | Alimentada desde los **5 V** de la centralita (VSYS). I²C0 (GP4 SDA, GP5 SCL) al INA226; UART0 TX (GP0) → RX de la Zynq. **GND común** con la Zynq y el INA226 |
| Zynq | Sexta **AXI UART Lite · BAT** a 115200 → entrada 3 del **AXI INTC de la CPU1**, que la lee y la publica en la OCM; la **CPU0** (control) la copia a 10 Hz y aplica los failsafes de batería |

**En la Pico:**
1. INA226 en modo continuo (voltaje y shunt), 1,1 ms por conversión y promedio interno de 4 → un dato cada ~9 ms (~110 Hz).
2. Por cada dato: voltaje = registro bus × 1,25 mV; corriente = registro shunt × 2,5 µV / R_shunt.
3. **Mediana de 5** (quita los picos sueltos al arrancar o invertir los motores) y **media móvil de 32 muestras** (~0,3 s). Los dos búferes de 32 valores de 16 bits ocupan los **128 bytes** previstos.
4. **Carga consumida (mAh):** suma de la corriente **sin filtrar** × dt, con todas las muestras.
5. Cada 100 ms envía una trama `$BAT`.

**Trama `$BAT`** (texto, estilo NMEA, ~35 B → 3 % de la UART):

```
$BAT,<seq>,<mV>,<mA>,<mAh>,<estado>*hh\r\n
```

| Campo | Qué es |
|---|---|
| `seq` | Contador 0..65535: la Zynq detecta tramas perdidas y si la Pico se reinició (vuelve a 0) |
| `mV` | Voltaje filtrado de la batería |
| `mA` | Corriente filtrada (negativa = carga) |
| `mAh` | Carga consumida desde que arrancó la Pico |
| `estado` | 0 = bien · 1 = el INA226 no responde · 2 = shunt saturado (> 81,9 mV) |
| `*hh` | Checksum: XOR de los caracteres entre `$` y `*`, en hexadecimal (igual que NMEA) |

**En la Zynq:** la **CPU1** lee la trama y la publica en la OCM; la **CPU0** la copia a **10 Hz** (`leer_bateria()`) y hace lo siguiente:
- Filtra el voltaje con un paso bajo de **2 s** antes de compararlo con los umbrales por celda (abajo): al acelerar, el voltaje cae un momento y no debe disparar un failsafe.
- Si la Pico se reinicia (`seq` vuelve a 0), suma los mAh que llevaba para no perder la cuenta.
- **Sin tramas durante 1 s:** `current_battery` = −1, `battery_remaining` = −1 y `STATUSTEXT` «Sin medida de batería»; el Checklist no deja iniciar una misión. En una misión en curso se **sigue** (propuesta: la batería no falla de golpe), pero sin protección por voltaje.

**Número de celdas.** Parámetro `CELDAS` (0 = detectar, 3 o 6). Con 0, la Zynq lo detecta **al arrancar**: más de 13.5 V → 6S; si no, 3S. Todos los umbrales van **por celda**, así sirven para las dos baterías:

| Estado | V por celda | 3S | 6S | Qué hace el UGV |
|---|---|---|---|---|
| Llena | 4.20 | 12.6 V | 25.2 V | — |
| Aviso | `VCELDAAVISO` = 3.50 | 10.5 V | 21.0 V | Aviso a GRIFO (ámbar). El Checklist no deja iniciar una misión |
| Crítica | `VCELDACRIT` = 3.30 | 9.9 V | 19.8 V | En AUTO: **volver a Home**. En MANUAL: aviso en rojo |
| Protección | `VCELDAHOLD` = 3.20 | 9.6 V | 19.2 V | **HOLD** en cualquier modo, para proteger la LiPo |

Cada estado se activa si el voltaje **filtrado** queda por debajo de su umbral durante **3 s** seguidos, y no se desactiva aunque el voltaje se recupere al parar (un LiPo descansado sube unas décimas): solo se rearma al reiniciar o cambiar la batería.

**Implementación** (GRIFO_Zynq, `sdk/src/cpu0/bateria_cpu0.c`; probada en el PC con `sdk/test/test_bateria_cpu0.c`):
- Cada estado se anuncia una vez con el **evento 7** (`$GUEVT` y `STATUSTEXT`): «Bateria en aviso», «Bateria critica: volviendo a Home» (o «Bateria critica» fuera de AUTO), «Bateria en proteccion: HOLD» y «Sin medida de bateria».
- **Crítica en AUTO sin Home** cargado: HOLD.
- **Protección en MANUAL:** pasa a HOLD aunque CH5 siga abajo. Para volver a conducir hay que llevar CH5 al centro y bajarlo otra vez: es una decisión consciente del piloto para sacar el UGV de un sitio peligroso.
- **Peticiones rechazadas** (evento 18): AUTO con batería en aviso o peor, o sin medida («Bateria baja», «Sin medida de bateria»); TUNING en crítica; RTL en protección.
- **Compensación de voltaje:** solo reduce el PWM (factor ≤ 1) y solo si GRIFO envió `MOTORVNOM` (> 0). Con los motores colgados del LM2596 de 12 V (situación actual) no debe enviarse.
- La CPU0 conserva sus campos (`v_filtrada_mv`, `celdas`, `estado`, `restante_pct`) y de la CPU1 solo toma lo que mide la Pico.

**Carga restante.** La Pico **cuenta la carga consumida** (integrando la corriente del INA226) y `battery_remaining = 100 · (1 − consumido / CAPACIDAD)`. Sin corriente, se estima por el voltaje en reposo (curva típica de LiPo), solo orientativa.

**Qué va a GRIFO y qué al log**

| Destino | Qué | Frecuencia |
|---|---|---|
| XBee → GRIFO | `SYS_STATUS`: `voltage_battery` (mV), `current_battery` (cA; −1 sin medida), `battery_remaining` (%; −1 sin estimación) | 1 Hz |
| XBee → GRIFO | `STATUSTEXT`: "Batería en aviso" / "crítica: volviendo a Home" / "protección: HOLD" | cuando ocurre |
| Log de la SD | Voltaje y corriente sin filtrar y filtrados, carga consumida (mAh), celdas detectadas y estado | 10 Hz |

Parámetros nuevos (pestaña Plataforma UGV, grupo Seguridad). `VOLTMIN` se sustituye por los umbrales por celda:

| Nombre | Descripción | Unidad | Rango | Defecto |
|---|---|---|---|---|
| `CELDAS` | Celdas de la batería (0 = detectar al arrancar) | — | 0, 3, 6 | 0 |
| `CAPACIDAD` | Capacidad de la batería | mAh | 500..30000 | 5000 |
| `VCELDAAVISO` | Aviso | V/celda | 3.0..4.0 | 3.50 |
| `VCELDACRIT` | Crítica → volver a Home (en AUTO) | V/celda | 3.0..4.0 | 3.30 |
| `VCELDAHOLD` | Protección → HOLD | V/celda | 3.0..4.0 | 3.20 |
| `MOTORVNOM` | Voltaje nominal de los motores (compensación de voltaje) | V | 3..48 | 12 |

### 10.8 Raspberry Pi 4 (cámara y, en el futuro, lidar y SLAM)

| | Hoy | Futuro |
|---|---|---|
| Cámara | **Pi Camera HQ** (12 MP, CSI) | — |
| Video | Servidor web propio (OpenCV + HTML) en la RPi: cualquiera en la red con la IP lo ve | RTSP en H.264 por hardware (ver abajo) |
| Lidar / SLAM | — (sin comprar) | Lidar 2D por USB + SLAM en la RPi |
| Enlace con la Zynq | UART a **3.3 V** (TX y RX), sin protocolo todavía | MAVLink, compid **191** |
| Bit en SENSOR STATUS | 5 (`RPI`) · timeout 2.0 s | |

**Conexión eléctrica.**
- Los dos lados trabajan a 3.3 V: TX de la RPi → RX de la Zynq y TX de la Zynq → RX de la RPi, sin adaptador.
- **Hace falta un tercer cable: la masa (GND) común.** Sin ella la UART funciona a ratos o nada.
- **Alimentación:** la RPi4 necesita **5.1 V y hasta 3 A**. Con la cámara y, más adelante, el lidar, conviene darle **su propio regulador** y no compartir el de 5 V con el servo: los picos del servo la reinician o la ralentizan (el aviso del rayo amarillo).

**La UART habla MAVLink desde el principio** (decisión cerrada). La RPi usa `pymavlink` con el dialecto de GRIFO (`mavlink/python/grifo.py`, ya generado) a **115200**:
- **Ya, sin lidar:** la RPi envía `HEARTBEAT` a 1 Hz (sysid del vehículo, compid 191, `MAV_TYPE_ONBOARD_CONTROLLER`). La Zynq cuenta cada uno válido en `frames_ok[5]` y pone el bit 5 de `status`: así el System Health de GRIFO muestra si la RPi está viva. Si la cámara falla o la RPi se calienta, puede mandar `STATUSTEXT` y la Zynq lo reenvía a GRIFO.
- **Con el lidar** (futuro), por la misma UART:

| Mensaje | De → a | Qué | Frecuencia | B/s |
|---|---|---|---|---:|
| `HEARTBEAT` | RPi → Zynq | La RPi está viva | 1 Hz | 21 |
| `OBSTACLE_DISTANCE` | RPi → Zynq | Distancia mínima en 72 sectores de 5° alrededor del UGV | 10 Hz | ~1 670 |
| `LOCAL_POSITION_NED` | RPi → Zynq | Pose del SLAM (x, y, rumbo) | 10 Hz | ~400 |
| **Total** | | | | **~2.1 kB/s (18 % de 115200)** |

Con el lidar, una regla de seguridad en la Zynq: en AUTO, si hay un obstáculo **delante** a menos de `OBSTDIST` (propuesto 0.5 m), **HOLD** y aviso a GRIFO.

**Video hacia GRIFO.**
- Va por **Wi-Fi**, nunca por el XBee.
- En la pestaña Comunicaciones de GRIFO hay que poner la **dirección directa del flujo de video**, no la de la página HTML. Con un servidor OpenCV suele ser algo como `http://IP:puerto/video_feed` (MJPEG). GRIFO lo reproduce con Qt Multimedia.
- **Mejora recomendada para más adelante:** `rpicam-vid` (H.264 por hardware) + **MediaMTX** como servidor RTSP (`rtsp://IP:8554/cam`). Usa mucha menos CPU y menos ancho de banda que MJPEG, con menos retraso.
- **Seguridad:** hoy cualquiera en la red ve el video. Mejor que la RPi cree **su propia red Wi-Fi con contraseña (WPA2)** a la que se conecta solo el Mac de GRIFO.
- El Wi-Fi alcanza mucho menos que el XBee: lo normal es que el video se pierda antes que la telemetría. GRIFO ya lo muestra ("Sin imagen hace N s").

**Lidar recomendado para empezar** (2D, barato, con drivers para ROS 2): LDROBOT **LD19** / **LD06** o Slamtec **RPLIDAR C1**. El SLAM se haría con **ROS 2** y **slam_toolbox** en la RPi. El mapa completo iría a GRIFO por Wi-Fi (la pestaña SLAM ya lo dibuja en modo demostración).

### 10.9 Enlace de datos · XBee-PRO 900HP

| | |
|---|---|
| Módulos | 2 × XBee-PRO 900HP (902–928 MHz) |
| Modo | **Transparente** (`AP` = 0), punto a punto: `DH`/`DL` de cada uno = dirección del otro |
| UART | **115200** 8N1 (`BD` = 7) en los dos lados |
| Control de flujo | **Ninguno** (sin CTS): se aceptan pérdidas. MAVLink las detecta (CRC y número de secuencia) y lo crítico va con eco (sección 4) |
| Lado de GRIFO | Adaptador **XBee Explorer** USB al Mac (`/dev/cu.usbserial-…`) |
| Antenas | Látigo de ~25 cm (comprobar que sea de **900 MHz**: una de 2.4 GHz no sirve) |
| Alcance necesario | **500 m – 1 km** |

**`BR` no es la velocidad de la UART.** `BD` es la UART (115200). `BR` es la **velocidad por radio** y solo tiene dos valores. Comprobarlo en XCTU (campo *RF Data Rate*):

| `BR` | Radio | Alcance en visión directa (hoja de Digi, antena de 2.1 dBi) | Caudal útil aprox. | Telemetría NORMAL (~1.4 kB/s) |
|---|---|---|---|---|
| 0 | 10 kbps | hasta ~15 km | < 1 kB/s | ❌ solo el perfil MÍNIMO |
| **1** (recomendado) | 200 kbps | hasta ~6 km | ~5–10 kB/s | ✅ con holgura |

Para 500 m – 1 km, **`BR` = 1** sobra en alcance y deja margen para telemetría, ecos, sintonización y, en el futuro, las correcciones RTK. **Los dos XBee deben tener el mismo `BR`**, o no se oyen.

**Sin CTS: cómo perder lo menos posible.** Las pérdidas llegan cuando el buffer del XBee se llena porque la UART (11.5 kB/s) envía más rápido de lo que sale por radio. Con `BR` = 1 y la telemetría NORMAL (~12 % de la UART) eso no pasa en marcha normal: solo en ráfagas (enviar una misión, por ejemplo). Reglas:
- Mantener la bajada media **por debajo de ~3 kB/s** (los perfiles de la sección 6 ya lo cumplen).
- Las ráfagas (misión, parámetros) ya van **una a una con eco** (sección 4): no se envía el siguiente hasta recibir respuesta.

**Configuración recomendada (XCTU, en los dos módulos)**

| Parámetro | Valor | Para qué |
|---|---|---|
| `ID` | igual en los dos (p. ej. `7FFF` → uno propio, como `4752`) | Red propia: no oír otros XBee |
| `HP` | igual en los dos (0–7) | Preámbulo / canal de saltos |
| `BR` | 1 | 200 kbps por radio |
| `BD` | 7 | UART 115200 |
| `AP` | 0 | Transparente |
| `DH` / `DL` | dirección del otro módulo | Punto a punto (unicast) |
| `TO` | `0x40` | Entrega punto a multipunto: sin la sobrecarga de la malla DigiMesh |
| `RR` | 3 | Reintentos de la radio si no llega el acuse: menos pérdidas, poco retraso |
| `PL` | 4 (máxima, 24 dBm) | Alcance |
| `RO` | 3 (por defecto) | Espera de 3 caracteres sin datos antes de enviar el paquete por radio |
| `KY` + `EE` = 1 | clave AES propia | Opcional: cifrar el enlace para que nadie más lea o mande comandos |

Guardar con **Write** en XCTU y anotar la configuración de cada módulo.

**Alcance real con el UGV.** A 900 MHz y 1 km, la **zona de Fresnel** (el "tubo" que la señal necesita libre) mide ~9 m de radio en el centro. Con la antena del UGV a ~0.3 m del suelo, el terreno tapa buena parte de ese tubo y el alcance real baja mucho respecto a la hoja de datos. Para llegar a 1 km:
- Subir la antena de GRIFO a un **mástil de 2–3 m**.
- Montar la antena del UGV lo **más alta** posible y vertical, lejos de los motores, de la batería y de metal.
- Las dos antenas con la **misma polarización** (verticales).

**Prueba de líneas numeradas** (pestaña Comunicaciones de GRIFO, "Prueba del XBee"), para cuando haya hardware:
1. En el XBee remoto, un **puente entre DIN y DOUT** (eco por hardware), o la Zynq devolviendo lo que recibe.
2. Probar a **10 m, 100 m, 500 m y 1 km**, con `BR` = 1.
3. Anotar en cada distancia el **caudal real** y el **% de líneas perdidas o corruptas**. Con eso se ajustan las frecuencias de la sección 6.

**Qué ve GRIFO del enlace:** `GRIFO_LINK_STATS` (1 Hz: paquetes recibidos y perdidos en cada sentido, calculados con el número de secuencia de MAVLink) y `RADIO_STATUS` si se usa. El RSSI del XBee se puede leer con el pin **RSSI/PWM** (DIO10) del módulo del vehículo: la PL mide su ciclo de trabajo y lo convierte a dBm.

## 11. Diccionario de datos del UGV

Resumen de **todas** las variables: de qué sensor salen, en qué variable de la Zynq viven, en qué mensaje y campo viajan a tierra y a qué frecuencia. La lista completa, con frecuencias y ancho de banda, está también en el cuadro **`mavlink/GRIFO_mensajes.xlsx`**. Las variables están agrupadas en la estructura C `EstadoUgv` de `mavlink/zynq/estado_ugv.h` (bloques SENSOR STATUS, GPS, IMU, MOTORES, RADIO CONTROL, GUIADO Y CONTROL…) (unidades en los comentarios), que es la "pizarra" común: los parsers escriben en ella, el control la usa y los emisores de MAVLink y del log la leen.

Frecuencias a tierra: perfil **NORMAL** (sección 6). "Log" = solo en la SD.

### 11.1 Bajada: medidas de los sensores

| Sensor | Variable (`EstadoUgv`) | Unidad | Se actualiza | Mensaje → campo | A tierra |
|---|---|---|---|---|---|
| **GPS1 M9N** | `gps.gps_fix` | 0–6 (tipo MAVLink) | 5 Hz | `GPS_RAW_INT.fix_type` | 1 Hz |
| | `gps.latitude_e7`, `gps.longitude_e7` | grados × 10⁷ | 5 Hz | `GPS_RAW_INT.lat`, `.lon` | 1 Hz |
| | `gps.altitude_m` | mm (MSL) | 5 Hz | `GPS_RAW_INT.alt` | 1 Hz |
| | `gps.vel_suelo_ms` | cm/s | 5 Hz | `GPS_RAW_INT.vel` | 1 Hz |
| | `gps.cog_deg` | cdeg (65535 = sin dato) | 5 Hz | `GPS_RAW_INT.cog` | 1 Hz |
| | `gps.satelites` | — | 5 Hz | `GPS_RAW_INT.satellites_visible` | 1 Hz |
| | `gps.hdop_x100` | × 100 | 5 Hz | `GPS_RAW_INT.eph`, `.epv` | 1 Hz |
| | `gps.h_acc_m`, `gps.v_acc_m` | mm | 5 Hz | `GPS_RAW_INT.h_acc`, `.v_acc` | 1 Hz |
| | `gps.utc_us` (+ `hora_gps`, `min_gps`, `seg_gps`) | µs desde 1970 | 5 Hz | `GPS_RAW_INT.time_usec`, `GRIFO_TIME_SYNC` | 1 Hz |
| **IMU Yahboom CMP10A** | `imu.yaw`, `imu.pitch`, `imu.roll` | ° (NED, tras la prueba de signos) | 100 Hz | (el yaw crudo, solo log; ver 11.2) | log |
| | `imu.p_dps`, `imu.q_dps`, `imu.r_dps` | °/s (NED) | 100 Hz | `ATTITUDE.rollspeed`, `.pitchspeed`, `.yawspeed` (rad/s) | 5 Hz |
| | `imu.ax_mg`, `imu.ay_mg`, `imu.az_mg` | mg | 100 Hz | — | log |
| **Encoders** | `motores.cuentas_r`, `motores.cuentas_l` | cuentas ×4 (int32) | 100 Hz | — | log |
| | `motores.wr`, `motores.wl` | rad/s | 100 Hz | `UGV_CONTROL_STATUS.wl`, `.wr` | 5 Hz |
| | `motores.err_cuad_r`, `motores.err_cuad_l` | — | 100 Hz | — (aviso por `STATUSTEXT`) | log |
| **Radio Futaba** | `rc.pwm_ch[6]` (CH1 dirección, CH3 acelerador, CH5 modo, CH6 sentido) | µs | 50 Hz | `RC_CHANNELS.chan1_raw`…`chan6_raw` | 1 Hz |
| | `rc.radio_perdida` | 0/1 | 50 Hz | (aviso por `STATUSTEXT`) | log |
| **Batería** | `bateria.v_mv`, `bateria.v_filtrada_mv` | mV | 10 Hz | `SYS_STATUS.voltage_battery` (filtrada) | 1 Hz |
| | `bateria.i_ca` | cA (−1 sin medida) | 10 Hz | `SYS_STATUS.current_battery` | 1 Hz |
| | `bateria.restante_pct` | % (−1 sin estimación) | 10 Hz | `SYS_STATUS.battery_remaining` | 1 Hz |
| | `bateria.celdas`, `bateria.estado` | 3/6 · 0 OK, 1 aviso, 2 crítica, 3 protección | 10 Hz | (aviso por `STATUSTEXT`) | log |
| **RPi4** | `rpi.ultimo_heartbeat_tick` | tick | 1 Hz | `GRIFO_SENSOR_HEALTH.frames_ok[5]`, bit 5 de `status` | 5 Hz |
| **Todos los buses** | `sensor_status` (bit n = sensor n con datos), `sensores_instalados`, `frames_ok[16]`, `frames_err[16]` | 16 bits · contadores | con cada trama | `GRIFO_SENSOR_HEALTH.status`, `.present`, `.frames_ok`, `.frames_err` | 5 Hz |
| **Datalink** | `enlace.*` | contadores | con cada paquete | `GRIFO_LINK_STATS` | 1 Hz |

### 11.1b HEARTBEAT: el latido (1 Hz, en los dos sentidos)

Es el primer mensaje que hay que hacer funcionar: sin HEARTBEAT, GRIFO no reconoce al vehículo y el vehículo no sabe si GRIFO sigue ahí.

**UGV → GRIFO** (sysid 1, compid 1, cada 1 s, en todos los perfiles):

| Campo | Valor | Variable (`EstadoUgv`) | Para qué lo usa GRIFO |
|---|---|---|---|
| `type` | `MAV_TYPE_GROUND_ROVER` (10) | fijo | Elige el perfil de sensores UGV (el quad envía `MAV_TYPE_QUADROTOR`, 2) |
| `autopilot` | `MAV_AUTOPILOT_GENERIC` (0) | fijo | — |
| `base_mode` | `MAV_MODE_FLAG_CUSTOM_MODE_ENABLED` (1) + `MAV_MODE_FLAG_SAFETY_ARMED` (128) si está armado | `estado.armado` | Indicador de armado en Operación |
| `custom_mode` | `GRIFO_MODE`: 0 MANUAL, 1 HOLD, 2 AUTO, 3 RTL, 4 TUNING | `estado.modo` | Modo en la barra de Operación, eco de `DO_SET_MODE`, Checklist |
| `system_status` | `MAV_STATE`: 3 STANDBY (HOLD y desarmado), 4 ACTIVE (en marcha), 5 CRITICAL (failsafe activo o batería crítica), 6 EMERGENCY (batería en protección) | `estado.system_status` | Color del estado general |
| `mavlink_version` | 3 | fijo | — |

Al recibirlo, GRIFO pone el bit 0 (XBEE) en verde; si pasan 3 s sin él, muestra «Sin enlace».

**GRIFO → UGV** (sysid 255, compid 190, cada 1 s): `type` = `MAV_TYPE_GCS` (6), `autopilot` = `MAV_AUTOPILOT_INVALID` (8), el resto a 0. La Zynq guarda el tick de llegada en `enlace.ultimo_heartbeat_gcs_tick`: pone el bit 0 (XBEE) de SENSOR STATUS y vigila el failsafe de enlace (`FSDATALINK`, sección 5).

**RPi4 → Zynq** (por su UART, cada 1 s): `type` = `MAV_TYPE_ONBOARD_CONTROLLER` (18), compid 191. La Zynq no lo reenvía: solo pone el bit 5 (RPI) y cuenta `frames_ok[5]` (10.8).

### 11.2 Bajada: variables calculadas por la Zynq

| Bloque | Variable (`EstadoUgv`) | Unidad | Se calcula | Mensaje → campo | A tierra |
|---|---|---|---|---|---|
| **Fusión** (10.2) | `fusion.rumbo_fusionado` (ψ̂) | ° 0–360, NED | 100 Hz | `ATTITUDE.yaw` (rad), `GLOBAL_POSITION_INT.hdg` (cdeg), `VFR_HUD.heading` | 5 Hz |
| | `fusion.sesgo_gyro_dps` (b̂) | °/s | 100 Hz | — | log |
| | `fusion.rumbo_valido` | 0/1 | 100 Hz | (el Checklist lo exige) | log |
| **Origen** (4.2b) | `origen.lat_e7`, `origen.lon_e7`, `origen.alt_m`, `origen.valido` | grados × 10⁷, m | una vez | `GPS_GLOBAL_ORIGIN` | cada 5 s |
| **Posición** | `gps.latitude_e7`, `gps.longitude_e7` (del GPS en uso) | grados × 10⁷ | 5 Hz (del GPS en uso) | `GLOBAL_POSITION_INT.lat`, `.lon` | 5 Hz |
| | de `gps.vel_suelo_ms` y `gps.cog_deg` | cm/s (norte, este) | 5 Hz | `GLOBAL_POSITION_INT.vx`, `.vy` | 5 Hz |
| | `motores.v` | m/s (de los encoders) | 100 Hz | `VFR_HUD.groundspeed` | 1 Hz |
| | GPS en uso | `GRIFO_GNSS_SOURCE` | 1 Hz | `GRIFO_GNSS_SELECT.source` | 1 Hz |
| **Guiado** | `guiado.wp_actual` | índice | al llegar a cada WP | `MISSION_CURRENT.seq` | 1 Hz |
| | `guiado.dist_wp_m` | m | 100 Hz | `NAV_CONTROLLER_OUTPUT.wp_dist` | 1 Hz |
| | `guiado.rumbo_wp_deg` | ° | 100 Hz | `NAV_CONTROLLER_OUTPUT.target_bearing` | 1 Hz |
| | `guiado.xte_m` | m (error transversal) | 100 Hz | `NAV_CONTROLLER_OUTPUT.xtrack_error` | 1 Hz |
| | WP alcanzado | — | al llegar | `MISSION_ITEM_REACHED.seq` | cuando ocurre |
| **Referencias (comandadas)** | `guiado.guiado_vel_ref_out` → con `motores.v` | m/s | 100 Hz | `UGV_CONTROL_STATUS.v_ref`, `.v` | 5 Hz |
| | `guiado.guiado_heading_ref_out` (GUIADO_HEADING_REF_OUT) → con `fusion.rumbo_fusionado` | ° 0–360, NED | 100 Hz | `UGV_CONTROL_STATUS.psi_ref`, `.psi`; también `NAV_CONTROLLER_OUTPUT.nav_bearing` (1 Hz, entero) | 5 Hz |
| | `guiado.guiado_r_ref_out` → con `imu.r_dps` | °/s | 100 Hz | `UGV_CONTROL_STATUS.r_ref`, `.r` | 5 Hz |
| | `guiado.guiado_kappa_ref_out`, `control.delta_ref` | 1/m · ° | 100 Hz | `UGV_CONTROL_STATUS.kappa_ref`, `.delta_ref` | 5 Hz |
| | `guiado.fuente_ref` | `GRIFO_REF_SOURCE`: 0 ninguna (HOLD), 1 guiado, 2 radio, 3 sintonización | al cambiar | `UGV_CONTROL_STATUS.ref_source` | 5 Hz |
| | `guiado.guiado_ruedaL_ref_out`, `guiado.guiado_ruedaR_ref_out` (GUIADO_RUEDAL/R_REF_OUT) | rad/s (tras el diferencial) | 100 Hz | `UGV_CONTROL_STATUS.wl_ref`, `.wr_ref` | 5 Hz |
| | `control.control_ruedaL_pwm_out`, `control.control_ruedaR_pwm_out` (CONTROL_RUEDA_L/R_PWM_OUT) | % (−100..100) | 100 Hz | `UGV_CONTROL_STATUS.u_l`, `.u_r` (× 10) | 5 Hz |
| | `control.control_heading_pwm_out` (CONTROL_HEADING_PWM_OUT) | µs · % | 100 Hz | `UGV_CONTROL_STATUS.servo_pwm`, `SERVO_OUTPUT_RAW` | 5 Hz · 1 Hz |
| **Estado** | `estado.modo` | `GRIFO_MODE` | al cambiar | `HEARTBEAT.custom_mode` | 1 Hz |
| | `estado.armado` | 0/1 | al cambiar | `HEARTBEAT.base_mode` (bit `SAFETY_ARMED`) | 1 Hz |
| | `estado.bloqueo_ganancias`, `estado.crc_ganancias` | `GRIFO_GAIN_LOCK_STATE` · CRC-32 | al cambiar | `GRIFO_GAIN_LOCK_STATUS` | 1 Hz |
| | `estado.tick` | ticks de 100 Hz | 100 Hz | `time_boot_ms` = tick × 10 en todos los mensajes | — |

**Por qué la referencia y la medida van en el mismo mensaje:** se toman en el **mismo tick**, así GRIFO (Gráficas, Sintonización) y MATLAB las comparan sin desfase. `ATTITUDE` y `GLOBAL_POSITION_INT` siguen llevando el rumbo para la Operación y para otras herramientas MAVLink.

**Quadcopter:** las referencias de actitud y de velocidad angular (roll, pitch y **yaw de referencia**) ya van en `UAV_ATTITUDE_CONTROL_STATUS.att_ref` y `.rate_ref`. Las de posición, velocidad y altura se definirán con su autopiloto.

### 11.3 Subida: paquetes especiales de GRIFO al UGV

Todo lo que cambia el comportamiento del vehículo va **con eco** (sección 4): GRIFO no da nada por hecho hasta ver la respuesta.

| Paquete | Mensajes (GRIFO → UGV) | Eco / respuesta (UGV → GRIFO) | Qué lleva | Dónde lo guarda la Zynq |
|---|---|---|---|---|
| **Misión (waypoints)** | `MISSION_COUNT` + `MISSION_ITEM_INT` (uno por WP, a petición del UGV) | `MISSION_REQUEST_INT`, `MISSION_ACK`; relectura con `MISSION_REQUEST_LIST` | `seq` (0 = Home), `x` = lat × 10⁷, `y` = lon × 10⁷, `z` = 0, `param2` = radio de llegada | `mision.wp[]` (máx. `MAX_WP` = 100) + CRC en Flash/SD |
| **Home** | `MISSION_ITEM_INT` con `seq` = 0 | (dentro de la misión) | lat/lon del punto de inicio y de vuelta (RTL, batería crítica) | `mision.wp[0]` |
| **Configuración de la plataforma (Ackermann)** | `UGV_CONFIG_GEOMETRY`, `_STEERING`, `_DRIVE`, `_SAFETY` (4 bloques) | los mismos 4 como eco con `result` | geometría · dirección · tracción y navegación · failsafe y batería (4.11) | `config` + CRC en Flash/SD |
| **Configuración del Quadcopter** | `QUADROTOR_CONFIG_PLATFORM` | `QUADROTOR_CONFIG_PLATFORM` (eco) | masa, geometría, motores, límites, failsafe (4.11) | ídem |
| **Un parámetro suelto** | `PARAM_SET` | `PARAM_VALUE` con el valor que quedó | `param_id` (16 caracteres), valor float32 | `config` / `ganancias` + CRC |
| **Ganancias de los PID** | `PARAM_SET` (`PIDL*`, `PIDR*`, `DIR*`) | `PARAM_VALUE` | Kp, Ki, Kd, límites del integral y de la salida | `param[]` → variables globales del controlador de Simulink (10.4) |
| **Bloqueo de ganancias** | `GRIFO_GAIN_LOCK` (UNLOCK / LOCK + CRC / QUERY) | `GRIFO_GAIN_LOCK_STATUS` | CRC-32 de las ganancias validadas e identificador de la plataforma | `estado.bloqueo_ganancias` + CRC en Flash/SD |
| **Límites y failsafe** | `PARAM_SET` (`VELMAX`, `FSDATALINK`, `VCELDA*`…) | `PARAM_VALUE` | valor float32 | `param[]` |
| **Leer todo del UGV** | `PARAM_REQUEST_LIST` | todos los `PARAM_VALUE` | — | — |
| **Modo** | `COMMAND_LONG` `MAV_CMD_DO_SET_MODE` (param2 = `GRIFO_MODE`) | `COMMAND_ACK` + `HEARTBEAT` | MANUAL / HOLD / AUTO / RTL / TUNING | `estado.modo` (la radio en MANUAL siempre gana) |
| **Armar / desarmar** | `COMMAND_LONG` `MAV_CMD_COMPONENT_ARM_DISARM` | `COMMAND_ACK` | 1 / 0 | `estado.armado` |
| **Iniciar / pausar misión** | `COMMAND_LONG` `MAV_CMD_MISSION_START`, `MAV_CMD_DO_PAUSE_CONTINUE` | `COMMAND_ACK` | — | `guiado.*` |
| **Mover el servo** (calibración, 10.5) | `COMMAND_LONG` `MAV_CMD_DO_SET_SERVO` | `COMMAND_ACK` | salida y pulso en µs (solo en HOLD) | — |
| **Consigna de sintonización** | `GRIFO_TUNING_SETPOINT` (5 Hz) | `GRIFO_TUNING_STATUS` (5 Hz, con `seq` de eco) | lazo, consigna, velocidad de avance, número de prueba | `guiado.*` (bypass del guiado) |
| **Latido de GRIFO** | `HEARTBEAT` (1 Hz) | — | GRIFO sigue conectado | `enlace.ultimo_heartbeat_gcs_tick` (failsafe de enlace) |
| **Sincronización** | `TIMESYNC` (cada 5 s) | `TIMESYNC` | marca de tiempo de ida | — |
| **Perfil de telemetría** | `PARAM_SET` `TELEMPROFILE` | `PARAM_VALUE` | MÍNIMO / NORMAL / AJUSTE EN MESA | contadores de envío |
| **Correcciones RTK** (futuro) | `GPS_RTCM_DATA` | — (se ve en el `fix_type` del GPS2) | trozos de RTCM3 de hasta 180 B | se pasan tal cual a la UART del F9P |

**Regla para la Zynq:** cada `PARAM_SET`, ítem de misión o comando se **valida** (existe, está en rango, el modo lo permite) antes de aplicarlo, y la respuesta dice siempre lo que quedó. Si se rechaza, además va un `STATUSTEXT` con el motivo.

## 12. Historial de cambios

| Fecha | Cambio |
|---|---|
| Dic. 2026 | **Origen WP0 (4.2b), GRIFO v0.20.5:** el UGV fija WP0 con la media de 10 épocas GPS válidas seguidas (fix 3D, 6 satélites, HDOP ≤ 2) y lo envía con `GPS_GLOBAL_ORIGIN` cada 5 s; evento `$GUEVT` 21; AUTO y RTL lo exigen; punto nuevo en el Checklist y cruz WP0 en el mapa |
| Dic. 2026 | **Guiado (7, 10.4), GRIFO v0.20.4:** `RADIOWP` 2 → 1 m, `LOOKAHEAD` 2 → 1,5 m y `DIFERENCIAL` encendido por defecto (fila nueva en la tabla 7). Barrido en grifo_MATLAB con sensores realistas y EKF: la distancia media a la ruta baja de 0,24 a 0,11 m sin deriva del GPS, pasa a 0,44 m de las esquinas (antes 0,83) y para a 0,7 m del final (antes 1,7). No son ganancias: el CRC del bloqueo no cambia |
| Dic. 2026 | **PID de dirección (7):** `DIRKI` pasa de 0.2 a **0.5** y `DIRIMAX` de 10 a **3°** por defecto. En la simulación (grifo_MATLAB, `ugv_pid_direccion.slx`, escalones de rumbo de 90° a 1 m/s) la integral se cargaba con el servo al tope y dejaba una cola de ~5° durante más de 6 s; con los valores nuevos llega sin cola y compensa un servo descentrado ~40 µs. Nuevo vector de prueba del CRC de ganancias (4.3): `0xA2D0C657`. |
| Dic. 2026 | **Límite integral de los PID de las ruedas (7):** `PIDLIMAX` y `PIDRIMAX` pasan de 50 a **100 %** por defecto. En la simulación en lazo cerrado (grifo_MATLAB, `ugv_pid_ruedas.slx`) el motor necesita ~72 % de PWM para 2 m/s y con la integral al 50 % la rueda no pasaba de 1,76 m/s. Nuevo vector de prueba del CRC de ganancias (4.3): `0xA3A8F8E3`. |
| Dic. 2026 | **Driver MDD10A (10.4, 10.7):** salida de motores nativa PWM + DIR a 20 kHz (sin el par F/R del L298N), inversiones de motor y servo aplicadas en la CPU0; rango de voltaje del MDD10A según su revisión |
| Dic. 2026 | **Configuración y ganancias (4.1, 4.3, 4.11):** en la CPU0, 55 parámetros con eco y rango, bloqueo de ganancias con CRC propio (vector 0xD3A3470D comprobado), bloques UGV_CONFIG_* todo o nada y REQUEST_MESSAGE; nuevo campo `crc_ganancias_actual` |
| Dic. 2026 | **Telemetría del UGV (2b):** la CPU1 envía los 16 mensajes periódicos y responde TIMESYNC; salida por anillo con interrupción; ≈ 1,3 kB/s medidos |
| Dic. 2026 | **Umbrales de batería (10.7):** en la CPU0, filtro de 2 s, celdas 3S/6S, aviso / crítica (AUTO → RTL) / protección (HOLD), evento 7, % restante, compensación de voltaje; MANUAL tras la protección solo rebajando CH5 |
| Dic. 2026 | **Fusión del rumbo (10.2):** filtro complementario en la CPU0, arranque con 3 épocas del GPS, sesgo estimado también parado; AUTO y RTL exigen rumbo válido |
| Dic. 2026 | **Parser NMEA del M9N (10.1):** lector por interrupciones en la CPU0 (GGA, RMC, GST, GSA), época GGA + RMC, `cog` = -1 parado, bit 1 de SENSOR STATUS y `GPS_RAW_INT` a 1 Hz desde la CPU1 |
| Dic. 2026 | **Guiado del UGV (10.4):** persecución pura sobre los tramos de la misión, RTL a Home, MANUAL desde la radio, rampa de velocidad y diferencial; eventos `$GUEVT` 19 (llegada a Home) y 20 (sin posición GPS) |
| Dic. 2026 | **Carga de la misión en el UGV (4.2):** subida todo o nada con reintentos (1 s, 3 veces), relectura, borrado y rechazos con `MISSION_ACK`; el log graba `$GUMIS` solo en las subidas, no en la relectura |
| Dic. 2026 | **FSM de modo (10.4):** interruptor CH5 con histéresis, comandos de modo y armado con `COMMAND_ACK`, condiciones de cada modo y evento `$GUEVT` 18 (cambio rechazado, con el motivo) |
| Dic. 2026 | **`GRIFO_TUNING_STATUS` (4.10):** la CPU0 lo rellena (`EstadoUgv.sint`, nuevo struct `Sintonizacion`) y la CPU1 lo envía a 5 Hz en TUNING, al salir y al cambiar de estado; rumbo relativo al de inicio |
| Dic. 2026 | **Eventos de la CPU0 (4.10, 4.12):** la CPU0 aplica los failsafes de enlace y radio, el watchdog de las pruebas de sintonización y pone `test_id`; avisa con `STATUSTEXT "E<código> <texto>"`. Nuevos códigos `$GUEVT` 16 (watchdog de prueba) y 17 (consigna rechazada) |
| Dic. 2026 | **Log de la SD en tramas `$GU` (4.12):** sustituye al CSV. 8 tramas periódicas (control, ruedas e IMU a 20 Hz y a 100 Hz en TUNING; guiado y radio a 10 Hz; GNSS a 5 Hz; batería y salud a 1 Hz) y 7 asíncronas (cabecera, parámetros, misión, waypoints, comandos, consignas y eventos), con checksum NMEA. Nuevo parámetro `LOG_HZ` |
| Dic. 2026 | **Reporte, trayectoria y KML (4.12):** la pestaña Log genera el reporte por sistemas en PDF, dibuja la trayectoria y la exporta a KML; abre también logs por tramas con etiqueta (`ETIQ:t,…*hh`), descartando solo las tramas dañadas. Formato de los nombres de campos en `formatos/LEEME.md` |
| Dic. 2026 | **Log de la SD (4.12):** formato CSV del archivo de control a 100 Hz (columnas con nombre, `tick`, `test_id`, referencias y medidas). GRIFO lo abre en **Análisis → Log** para la sintonización fina |
| Dic. 2026 | **Integración de tus IP** (proyecto en Drive): `GEARMOTOR_DECODER` (encoders, 679,2 cuentas por vuelta de rueda), `RX_RCV` ×5 (CH1–CH5; el cable RX4 pasa a CH6), `PWM_2KHZ_PULSE` + pines F/R, `STD_SERVO` y `MAINLOOP_COUNTER` (base de tiempo). Pinout en GRIFO_Zynq `constraints/grifo_zybo.xdc` |
| Dic. 2026 | **Timers por CPU:** las interrupciones periódicas pasan a ser IP **`fit_timer`** de Xilinx (como ASM_TEST1, reloj FCLK_CLK1 = 1 MHz): CPU0 100/50/10 Hz → GIC (IDs 61–63; GPS 64, IMU 65, F9P 66); CPU1 100/5/1 Hz → `axi_intc_0` bits 0–2 (XBee 3, RPi4 4, BAT 5). La base de tiempo (ticks de 10 ms) es el IP **`MAINLOOP_COUNTER`**. Sustituyen al bloque propio `ticks_grifo` |
| Dic. 2026 | **Reparto de los dos ARM:** la **CPU0 (ARM0)** lee IMU, GPS M9N, DGPS ZED-F9P (futuro), encoders y radio Futaba, calcula guiado y control y escribe los PWM de motores y del servo S3102; la **CPU1 (ARM1)** lleva MAVLink por el XBee, la RPi4 (y el lidar en el futuro), el log en la SD y la lectura de la batería (que publica a la CPU0). Detalle en GRIFO_Zynq `sdk/LEEME_AMP.md` |
| Dic. 2026 | **SENSOR STATUS pasa a 16 bits** (`status`, `present` y arrays de 16 en `GRIFO_SENSOR_HEALTH`, 50 → 69 B); bit 8 = **BAT** (Pico + INA226). Bits 9–15 libres |
| Dic. 2026 | Batería: medida con **INA226 + Raspberry Pi Pico** por UART (trama `$BAT` a 10 Hz, ficha 10.7); la Zynq no usa I²C. Sexta AXI UART Lite (la lee la CPU1) |
| Dic. 2026 | IMU: la **Yahboom de 10 ejes (CMP10A)** sustituye a la BNO085 (ficha 10.2). La fusión del rumbo usa su giróscopo desde el principio; desaparecen la fase SH-2 a 3 Mbaud y el Clocking Wizard. Cambian `estado_ugv.h` (struct `Imu`), las descripciones de `grifo.xml` (sin cambios en el formato de los mensajes), el Excel y el resumen |