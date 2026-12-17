/*
 * estado_ugv.h — "Pizarra" común del software del UGV en la Zynq (PS).
 *
 * Los parsers de los sensores ESCRIBEN aquí; el guiado y el control la LEEN y escriben sus
 * salidas; los emisores de MAVLink (XBee) y el log de la SD la LEEN.
 * Los bloques siguen la lista de variables del proyecto (SENSOR STATUS, GPS, IMU, MOTORES,
 * RADIO CONTROL, GUIADO Y CONTROL) más BATERÍA, ESTADO, CONFIGURACIÓN y MISIÓN.
 * Cada campo dice su unidad y el mensaje MAVLink donde viaja (ICD sección 11 y el cuadro
 * GRIFO_mensajes.xlsx).
 *
 * Una sola instancia global:  extern EstadoUgv g_ugv;
 * Si una interrupción escribe un bloque, copiarlo con las interrupciones desactivadas
 * (o con doble buffer) antes de usarlo, para no leer datos a medias.
 */
#ifndef ESTADO_UGV_H
#define ESTADO_UGV_H

#include <stdint.h>

#define UGV_MAX_WP        100   /* waypoints de la misión, con Home en el 0 */
#define UGV_CANALES_RC      6   /* CH1..CH6 de la Futaba */

/* Índice de cada canal en rc.pwm_ch[] (T14SG + R7008SB) */
#define RC_CH_DIRECCION     0   /* CH1 · stick STEER */
#define RC_CH_ACELERADOR    2   /* CH3 · stick THROTTLE · canal de failsafe */
#define RC_CH_MODO          4   /* CH5 · AUX1 · SA: MANUAL / HOLD / AUTO */
#define RC_CH_SENTIDO       5   /* CH6 · AUX2 · SC: adelante / neutro / atrás */
#define UGV_SENSORES        9   /* bits en uso de SENSOR STATUS (0..8) */
#define SENSORES_MAX       16   /* ancho de SENSOR STATUS y de los arrays de GRIFO_SENSOR_HEALTH */

/* ============================== SENSOR STATUS (16 bits) =============================
 * bit n = 1 si el sensor n recibió datos válidos dentro de su timeout.
 * Mismo orden en GRIFO_SENSOR_HEALTH.status / .present / .frames_ok[n] / .frames_err[n]. */
enum {
    SENSOR_BIT_XBEE  = 0,   /* BIT0 - RECEPCION DATOS XBEE (paquetes de GRIFO)      timeout FSDATALINK */
    SENSOR_BIT_GPS   = 1,   /* BIT1 - RECEPCION UART DE GPS (M9N, NMEA)             timeout 1.5 s      */
    SENSOR_BIT_IMU   = 2,   /* BIT2 - RECEPCION UART IMU (Yahboom CMP10A)           timeout 1.0 s      */
    SENSOR_BIT_RC    = 3,   /* BIT3 - RECEPCION CANAL MODO RADIOCONTROL             timeout FSRC       */
    SENSOR_BIT_DGPS  = 4,   /* BIT4 - RECEPCION UART DGPS (ZED-F9P, opcional)       timeout 1.5 s      */
    SENSOR_BIT_RPI   = 5,   /* BIT5 - RECEPCION UART RASPBERRY (HEARTBEAT)          timeout 2.0 s      */
    SENSOR_BIT_ENC_R = 6,   /* BIT6 - RECEPCION DATOS ENCODER R                     timeout 0.5 s      */
    SENSOR_BIT_ENC_L = 7,   /* BIT7 - RECEPCION DATOS ENCODER L                     timeout 0.5 s      */
    SENSOR_BIT_BAT   = 8    /* BIT8 - RECEPCION UART BATERIA (Pico + INA226, $BAT)  timeout 1.0 s      */
                            /* BIT9..BIT15 libres (lidar, F9P base, ...)                               */
};

typedef struct {                                  /* ---------- GRIFO_SENSOR_HEALTH (5 Hz) */
    uint16_t sensor_status;                       /* .status    : bit n = sensor n con datos */
    uint16_t sensores_instalados;                 /* .present   : bit n = sensor n instalado */
    uint16_t frames_ok[SENSORES_MAX];             /* .frames_ok : tramas válidas por sensor  */
    uint16_t frames_err[SENSORES_MAX];            /* .frames_err: tramas con error           */
    uint32_t ultimo_tick[UGV_SENSORES];           /* tick del último dato válido (para el timeout) */
} SensorStatus;

/* ===================================== GPS ======================================== */
typedef struct {                                  /* ---------- GPS_RAW_INT (1 Hz) / GPS2_RAW */
    int32_t  latitude_e7;                         /* .lat  grados x 1e7 (NO float: perdería ~1 m) */
    int32_t  longitude_e7;                        /* .lon  grados x 1e7 */
    float    altitude_m;                          /* .alt  (en mm) altitud MSL */
    uint8_t  hora_gps, min_gps;                   /* UTC */
    float    seg_gps;                             /* UTC, con decimales (a 5 Hz cambia cada 0.2 s) */
    uint8_t  dia_gps, mes_gps; uint16_t anio_gps; /* de la frase RMC */
    uint64_t utc_us;                              /* .time_usec  hora UTC completa, µs desde 1970 */
    uint8_t  satelites;                           /* .satellites_visible */
    uint8_t  gps_fix;                             /* .fix_type  1 sin fix, 2 2D, 3 3D, 4 DGPS, 5 RTK float, 6 RTK fixed */
    float    vel_suelo_ms;                        /* .vel  (en cm/s) */
    float    cog_deg;                             /* .cog  (en cdeg; 65535 = sin dato) rumbo de avance */
    float    h_acc_m, v_acc_m;                    /* .h_acc, .v_acc  (en mm) precisión, frase GST */
    uint16_t hdop_x100;                           /* .eph */
    uint32_t tick_epoca;                          /* tick capturado en el '$' de la primera frase */
    uint8_t  epoca_nueva;                         /* 1 = hay una época completa sin usar */
} Gps;

/* ===================================== IMU ======================================== */
typedef struct {                                  /* ---------- ATTITUDE (5 Hz) */
    float    yaw, pitch, roll;                    /* °, NED, tras la prueba de signos (yaw del módulo: solo log) */
    float    p_dps, q_dps, r_dps;                 /* °/s NED → .rollspeed/.pitchspeed/.yawspeed (rad/s) */
    int16_t  ax_mg, ay_mg, az_mg;                 /* solo log */
    int16_t  temp_cc;                             /* temperatura del módulo, centésimas de °C (log) */
    uint32_t tick_medida;                         /* tick capturado en el 0x55 de la trama 0x51 */
    uint8_t  medida_nueva;                        /* 1 = hay un conjunto 0x51+0x52+0x53 sin usar */
} Imu;

/* ================================ FUSIÓN (rumbo) ================================== */
typedef struct {                                  /* ---------- ATTITUDE.yaw, GLOBAL_POSITION_INT.hdg */
    float    rumbo_fusionado;                     /* ψ̂, ° 0..360 NED: el que usa el control */
    float    sesgo_gyro_dps;                      /* b̂, sesgo del giróscopo estimado por la fusión */
    uint8_t  rumbo_valido;                        /* 0 hasta inicializarlo (el Checklist lo exige) */
} Fusion;

/* =================================== MOTORES ====================================== */
typedef struct {                                  /* ---------- UGV_CONTROL_STATUS (5 Hz) */
    float    wr, wl;                              /* .wr, .wl  velocidad medida de cada rueda, rad/s */
    float    v;                                   /* .v  velocidad lineal medida = (wr+wl)/2 · radio, m/s */
    int32_t  cuentas_r, cuentas_l;                /* contadores x4 de la PL (solo log) */
    uint32_t err_cuad_r, err_cuad_l;              /* errores de cuadratura (frames_err[6], [7]) */
} Motores;
/* VEL R / VEL L (m/s) = wr·radio / wl·radio: GRIFO las calcula. PWM_R, PWM_L y PWM_servo están
 * en CONTROL (CONTROL_RUEDA_R/L_PWM_OUT, CONTROL_HEADING_PWM_OUT). */

/* ================================ RADIO CONTROL =================================== */
typedef struct {                                  /* ---------- RC_CHANNELS (1 Hz) */
    uint16_t pwm_ch[UGV_CANALES_RC];              /* PWM CH1..CH6, µs (0 = sin pulso); CH2 y CH4 sin uso */
    uint8_t  radio_perdida;                       /* 1 = CH3 < 1000 µs o sin pulsos (failsafe) */
    uint8_t  modo_pedido;                         /* GRIFO_MODE pedido por el interruptor (con histéresis) */
    int8_t   sentido;                             /* CH6: +1 adelante, 0 neutro, -1 atrás (con histéresis) */
} RadioControl;

/* =============================== GUIADO Y CONTROL ================================= */
typedef struct {                                  /* ---------- salidas del GUIADO = referencias */
    float    guiado_ruedaR_ref_out;               /* GUIADO_RUEDAR_REF_OUT   rad/s → UGV_CONTROL_STATUS.wr_ref */
    float    guiado_ruedaL_ref_out;               /* GUIADO_RUEDAL_REF_OUT   rad/s → .wl_ref */
    float    guiado_heading_ref_out;              /* GUIADO_HEADING_REF_OUT  ° 0..360 → .psi_ref */
    float    guiado_vel_ref_out;                  /* velocidad lineal de referencia, m/s → .v_ref */
    float    guiado_r_ref_out;                    /* guiñada de referencia (cascada), °/s → .r_ref */
    float    guiado_kappa_ref_out;                /* curvatura, 1/m → .kappa_ref */
    uint16_t wp_actual;                           /* → MISSION_CURRENT.seq */
    float    dist_wp_m;                           /* → NAV_CONTROLLER_OUTPUT.wp_dist */
    float    rumbo_wp_deg;                        /* → NAV_CONTROLLER_OUTPUT.target_bearing */
    float    xte_m;                               /* → NAV_CONTROLLER_OUTPUT.xtrack_error */
    uint8_t  fuente_ref;                          /* GRIFO_REF_SOURCE: 0 HOLD, 1 guiado, 2 radio, 3 sintonización */
} Guiado;

typedef struct {                                  /* ---------- salidas del CONTROL = actuadores */
    float    control_ruedaR_pwm_out;              /* CONTROL_RUEDA_R_PWM_OUT  % con signo (-100..100) → .u_r */
    float    control_ruedaL_pwm_out;              /* CONTROL_RUEDA_L_PWM_OUT  % con signo → .u_l */
    uint16_t control_heading_pwm_out;             /* CONTROL_HEADING_PWM_OUT  µs del servo → .servo_pwm */
    float    delta_ref;                           /* ángulo de dirección pedido, ° (+ = derecha) → .delta_ref */
    float    delta_estimado;                      /* ángulo que el servo ya alcanzó (VELSERVO) */
} Control;

/* ======================= SINTONIZACIÓN (bypass del guiado, ICD 4.10) ================ */
typedef struct {                                  /* ---------- GRIFO_TUNING_STATUS (5 Hz en TUNING) */
    uint16_t test_id;                             /* .test_id  de la última consigna aplicada (se queda al terminar) */
    uint16_t seq;                                 /* .seq  eco de la última consigna aplicada */
    uint8_t  lazo;                                /* .loop GRIFO_TUNING_LOOP (255 = ninguno) */
    uint8_t  estado;                              /* .state GRIFO_TUNING_STATE: 0 IDLE, 1 ACTIVE, 2 STOPPED_WATCHDOG, 3 STOPPED_RC, 4 REJECTED */
    float    referencia;                          /* .reference  consigna aplicada (ya recortada) */
    float    medida, medida2;                     /* .measured / .measured2 (rueda izq./der. en UGV_SPEED) */
    float    salida, salida2;                     /* .output / .output2  salida del PID (% PWM o ° de rueda) */
} Sintonizacion;

/* =================================== BATERÍA ====================================== */
typedef struct {                                  /* ---------- SYS_STATUS (1 Hz) */
    uint16_t v_mv, v_filtrada_mv;                 /* .voltage_battery (filtrada) */
    int16_t  i_ca;                                /* .current_battery, cA; -1 = sin medida */
    int8_t   restante_pct;                        /* .battery_remaining; -1 = sin estimación */
    float    consumido_mah;
    uint8_t  celdas;                              /* 3 o 6 */
    uint8_t  estado;                              /* 0 OK, 1 aviso, 2 crítica, 3 protección */
    /* --- de la Pico (trama $BAT a 10 Hz, ICD 10.7) --- */
    uint16_t pico_seq;                            /* último seq recibido */
    uint8_t  pico_estado;                         /* 0 bien, 1 INA226 sin respuesta, 2 shunt saturado */
    uint8_t  sin_medida;                          /* 1 = más de 1 s sin tramas $BAT */
    uint32_t tick_ultima;                         /* tick de la última trama válida */
    uint32_t tramas_ok, tramas_err;               /* solo log (la batería no tiene bit en SENSOR STATUS) */
} Bateria;

/* =================================== ESTADO ======================================= */
typedef struct {                                  /* ---------- HEARTBEAT (1 Hz), GRIFO_GAIN_LOCK_STATUS */
    uint8_t  modo;                                /* HEARTBEAT.custom_mode = GRIFO_MODE: 0 MANUAL, 1 HOLD, 2 AUTO, 3 RTL, 4 TUNING */
    uint8_t  armado;                              /* HEARTBEAT.base_mode bit SAFETY_ARMED */
    uint8_t  system_status;                       /* HEARTBEAT.system_status (MAV_STATE): 3 STANDBY, 4 ACTIVE, 5 CRITICAL, 6 EMERGENCY */
    uint8_t  bloqueo_ganancias;                   /* GRIFO_GAIN_LOCK_STATE */
    uint32_t crc_ganancias;                       /* CRC guardado al bloquear (crc32_locked) */
    uint32_t crc_ganancias_actual;                /* CRC de las ganancias actuales (crc32_current) */
    uint32_t tick;                                /* tick de la PL a 100 Hz; time_boot_ms = tick * 10 */
    uint16_t test_id;                             /* prueba de Sintonización en curso (GRIFO_TUNING_SETPOINT.test_id); 0 = ninguna. Va al log ($GUCTL) */
} Estado;

/* =========================== ENLACE (XBee, lado del UGV) =========================== */
typedef struct {                                  /* ---------- GRIFO_LINK_STATS (1 Hz) */
    uint32_t ultimo_heartbeat_gcs_tick;           /* failsafe de enlace (FSDATALINK) */
    uint32_t rx_paquetes, rx_perdidos;
    uint16_t rx_errores_crc, uart_desbordes, tx_descartados;
    uint8_t  ultima_seq_gcs;
} Enlace;

/* ============================ CONFIGURACIÓN (subida) =============================== */
typedef struct {                                  /* ---------- UGV_CONFIG_GEOMETRY / _STEERING / _DRIVE / _SAFETY (con eco) */
    uint16_t largo_mm, ancho_mm, alto_mm;
    float    radio_rueda, batalla, via;           /* m */
    uint32_t encoder_cpr;
    float    reduccion;
    float    angulo_max, angulo_izq, angulo_der, bias, vel_servo;   /* °, °/s */
    uint16_t pwm_min, pwm_centro, pwm_max;        /* µs */
    float    vel_max, acel_max, frenado_max, vel_crucero;           /* m/s, m/s² */
    float    radio_wp, lookahead, declinacion;    /* m, m, ° */
    float    fs_datalink, fs_rc;                  /* s */
    uint8_t  celdas; uint16_t capacidad_mah;
    float    vcelda_aviso, vcelda_crit, vcelda_hold, motor_vnom;    /* V */
    uint8_t  manual_max;                          /* % */
    uint8_t  flags;                               /* GRIFO_UGV_CONFIG_FLAGS */
} ConfigUgv;

typedef struct {                                  /* ---------- PARAM_SET (con eco) + bloqueo CRC */
    float kp, ki, kd, imax, omax;
} GananciasPid;

typedef struct {
    GananciasPid rueda_l, rueda_r, direccion;     /* PIDL*, PIDR*, DIR* */
    uint8_t      dir_variable;                    /* DIRVARIABLE: 0 rumbo, 1 guiñada, 2 ángulo de ruedas */
} Ganancias;

/* ============================== MISIÓN (subida) ==================================== */
typedef struct {                                  /* ---------- MISSION_ITEM_INT (con relectura) */
    int32_t  lat_e7, lon_e7;
    float    radio_llegada_m;                     /* param2 */
} Waypoint;

typedef struct {
    uint16_t n;                                   /* ítems, con Home */
    Waypoint wp[UGV_MAX_WP];                      /* wp[0] = Home */
    uint32_t crc;                                 /* para guardarla y verificarla al arrancar */
} Mision;

/* ============================== ORIGEN WP0 (tierra plana) ========================= */
typedef struct {                                  /* ---------- GPS_GLOBAL_ORIGIN (ICD 4.2b) */
    int32_t  lat_e7, lon_e7;                      /* origen de x = norte, y = este del guiado */
    float    alt_m;                               /* altitud MSL media de las épocas usadas */
    uint8_t  valido;                              /* 1 = fijado (queda así hasta reiniciar) */
    uint8_t  fuente;                              /* 1 = GPS1 (M9N), 2 = GPS2 (F9P) */
    uint32_t tick;                                /* tick en que se fijó */
    uint64_t utc_us;                              /* hora UTC de la última época usada */
} Origen;

/* ============================== LA PIZARRA COMPLETA ================================ */
typedef struct {
    SensorStatus salud;
    Gps          gps;          /* M9N  */
    Gps          dgps;         /* ZED-F9P (futuro) */
    Imu          imu;
    Fusion       fusion;
    Motores      motores;
    RadioControl rc;
    Guiado       guiado;
    Control      control;
    Sintonizacion sint;
    Bateria      bateria;
    Estado       estado;
    Enlace       enlace;
    ConfigUgv    config;
    Ganancias    ganancias;
    Mision       mision;
    Origen       origen;     /* WP0: primera posición GPS válida y estable */
} EstadoUgv;

extern EstadoUgv g_ugv;

#endif /* ESTADO_UGV_H */
