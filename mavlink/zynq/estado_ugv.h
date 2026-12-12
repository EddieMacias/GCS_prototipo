/*
 * estado_ugv.h — "Pizarra" común del software del UGV en la Zynq (PS).
 *
 * Los parsers de los sensores ESCRIBEN aquí; el control (fusión, guiado, PID) la LEE y escribe
 * sus resultados; los emisores de MAVLink (XBee) y el log de la SD la LEEN.
 * Cada campo dice su unidad y el mensaje MAVLink en el que viaja (ver ICD sección 11).
 *
 * Una sola instancia global:  extern EstadoUgv g_ugv;
 * Si las interrupciones escriben en ella, copiar los campos que se usan juntos
 * con las interrupciones desactivadas (o con doble buffer) para no leer datos a medias.
 */
#ifndef ESTADO_UGV_H
#define ESTADO_UGV_H

#include <stdint.h>

#define UGV_MAX_WP        100   /* waypoints de la misión, con Home en el 0 */
#define UGV_CANALES_RC      7   /* CH1..CH7 de la Futaba */
#define UGV_SENSORES        8   /* índices de GRIFO_SENSOR_HEALTH */

/* Índices de System Health (GRIFO_UGV_SENSOR) */
enum { SENSOR_GPS = 0, SENSOR_IMU = 1, SENSOR_RC = 2, SENSOR_RPI = 3, SENSOR_GPS2 = 4 };

/* --- GPS (M9N = gps1; ZED-F9P = gps2, futuro) ---------------- GPS_RAW_INT / GPS2_RAW --- */
typedef struct {
    uint8_t  fix;              /* 0..6, igual que GPS_FIX_TYPE de MAVLink (3 = 3D, 6 = RTK fixed) */
    int32_t  lat_e7, lon_e7;   /* grados x 1e7 */
    int32_t  alt_mm;           /* altitud MSL, mm */
    int32_t  alt_elip_mm;      /* altitud sobre el elipsoide, mm */
    uint16_t vel_cms;          /* velocidad sobre el suelo, cm/s */
    uint16_t cog_cdeg;         /* rumbo de avance, cdeg; 65535 = sin dato (parado) */
    uint8_t  sats;             /* satélites usados */
    uint16_t hdop_x100, vdop_x100;
    uint32_t h_acc_mm, v_acc_mm;   /* de la frase GST */
    uint64_t utc_us;           /* hora UTC de la época, µs desde 1970 */
    uint32_t tick_epoca;       /* tick de la PL capturado en el '$' de la primera frase */
    uint8_t  epoca_nueva;      /* 1 = hay una época completa sin usar (el guiado la pone a 0) */
} GpsEstado;

/* --- IMU BNO085 -------------------------------------------------------------- ATTITUDE --- */
typedef struct {
    float    roll_deg, pitch_deg, yaw_deg;   /* NED, tras la prueba de signos (ICD 10.2) */
    float    p_dps, q_dps, r_dps;            /* giróscopo, °/s (fase 2; 0 en UART-RVC) */
    int16_t  ax_mg, ay_mg, az_mg;            /* aceleración, mg (solo log) */
    uint8_t  indice;                         /* índice de la trama RVC, para detectar pérdidas */
    uint32_t tick;                           /* tick de la última trama válida */
} ImuEstado;

/* --- Encoders ---------------------------------------------------- UGV_CONTROL_STATUS --- */
typedef struct {
    int32_t  cuentas_izq, cuentas_der;       /* contadores x4 copiados por la PL en cada tick */
    float    w_izq, w_der;                   /* velocidad de cada rueda, rad/s (con su signo) */
    uint32_t err_cuad_izq, err_cuad_der;     /* errores de cuadratura acumulados */
} EncoderEstado;

/* --- Radio Futaba ------------------------------------------------------ RC_CHANNELS --- */
typedef struct {
    uint16_t canal_us[UGV_CANALES_RC];       /* ancho de pulso de CH1..CH7, µs (0 = sin pulso) */
    uint8_t  perdida;                        /* 1 = CH3 < 1000 µs o sin pulsos (failsafe) */
    uint8_t  modo_interruptor;               /* GRIFO_MODE pedido por el interruptor (con histéresis) */
} RcEstado;

/* --- Batería ------------------------------------------------------------- SYS_STATUS --- */
typedef struct {
    uint16_t v_mv, v_filtrada_mv;            /* voltaje sin filtrar y filtrado (paso bajo de 2 s) */
    int16_t  i_ca;                           /* corriente, cA; -1 = sin medida */
    int8_t   restante_pct;                   /* %; -1 = sin estimación */
    float    consumido_mah;
    uint8_t  celdas;                         /* 3 o 6 (detectado al arrancar si CELDAS = 0) */
    uint8_t  estado;                         /* 0 OK, 1 aviso, 2 crítica, 3 protección */
} BateriaEstado;

/* --- Fusión y navegación ------------------ ATTITUDE, GLOBAL_POSITION_INT, VFR_HUD --- */
typedef struct {
    float    rumbo_deg;                      /* ψ̂ fusionado IMU + GPS, 0..360, NED */
    float    sesgo_gyro_dps;                 /* b̂ (fase 2) */
    uint8_t  rumbo_valido;                   /* 0 hasta inicializarlo (Checklist) */
    int32_t  lat_e7, lon_e7;                 /* posición del GPS en uso */
    int16_t  vn_cms, ve_cms;                 /* velocidad norte / este, cm/s */
    float    vel_ms;                         /* velocidad de avance (encoders), m/s */
    uint8_t  gnss_en_uso;                    /* GRIFO_GNSS_SOURCE */
} NavEstado;

/* --- Guiado ------------------------- MISSION_CURRENT, NAV_CONTROLLER_OUTPUT --- */
typedef struct {
    uint16_t wp_actual;                      /* índice del WP objetivo (1..n; 0 = Home) */
    float    dist_wp_m;
    float    rumbo_wp_deg;
    float    xte_m;                          /* error transversal a la ruta, m (+ = a la derecha) */
} GuiaEstado;

/* --- Control ---------------------------------- UGV_CONTROL_STATUS, SERVO_OUTPUT_RAW --- */
typedef struct {
    uint8_t  fuente_ref;                     /* GRIFO_REF_SOURCE: 0 ninguna (HOLD), 1 guiado, 2 radio, 3 sintonización */
    float    v_ref;                          /* velocidad lineal de referencia, m/s */
    float    v;                              /* velocidad lineal medida (media de las ruedas), m/s */
    float    psi_ref;                        /* rumbo (heading) de referencia, ° 0..360 NED */
    float    r_ref;                          /* guiñada de referencia (cascada), °/s; 0 si no se usa */
    float    kappa_ref;                      /* 1/m */
    float    delta_ref;                      /* ángulo de dirección pedido, ° (+ = derecha) */
    float    delta_estimado;                 /* ángulo que el servo ya alcanzó (limitado por VELGIRO) */
    float    w_ref_izq, w_ref_der;           /* rad/s, tras el diferencial electrónico */
    float    u_izq, u_der;                   /* salida de los PID, % (-100..100) */
    uint16_t servo_us;                       /* pulso escrito en la PL */
} ControlEstado;

/* --- Estado general ------------------------------- HEARTBEAT, GRIFO_GAIN_LOCK_STATUS --- */
typedef struct {
    uint8_t  modo;                           /* GRIFO_MODE: 0 MANUAL, 1 HOLD, 2 AUTO, 3 RTL, 4 TUNING */
    uint8_t  armado;
    uint8_t  bloqueo_ganancias;              /* GRIFO_GAIN_LOCK_STATE */
    uint32_t crc_ganancias;                  /* CRC-32 actual de las ganancias (ICD 4.3) */
    uint32_t tick;                           /* tick de la PL a 100 Hz; time_boot_ms = tick * 10 */
} EstadoGeneral;

/* --- System Health y enlace ------------------------ GRIFO_SENSOR_HEALTH, GRIFO_LINK_STATS --- */
typedef struct {
    uint16_t frames_ok[UGV_SENSORES];
    uint16_t frames_err[UGV_SENSORES];
    uint8_t  presentes;                      /* bit n = sensor n instalado */
} SaludEstado;

typedef struct {
    uint32_t ultimo_heartbeat_gcs_tick;      /* para el failsafe de enlace (FSDATALINK) */
    uint32_t rx_paquetes, rx_perdidos;
    uint16_t rx_errores_crc, uart_desbordes, tx_descartados;
    uint8_t  ultima_seq_gcs;
} EnlaceEstado;

/* --- Misión ------------------------------------------------------------ MISSION_ITEM_INT --- */
typedef struct {
    int32_t  lat_e7, lon_e7;
    float    radio_llegada_m;                /* param2 */
} Waypoint;

typedef struct {
    uint16_t n;                              /* número de ítems, con Home */
    Waypoint wp[UGV_MAX_WP];                 /* wp[0] = Home */
    uint32_t crc;                            /* para guardarla en Flash/SD y verificarla al arrancar */
} MisionEstado;

/* --- La pizarra completa --- */
typedef struct {
    GpsEstado      gps1, gps2;
    ImuEstado      imu;
    EncoderEstado  enc;
    RcEstado       rc;
    BateriaEstado  bat;
    NavEstado      nav;
    GuiaEstado     guia;
    ControlEstado  ctrl;
    EstadoGeneral  est;
    SaludEstado    salud;
    EnlaceEstado   enlace;
    MisionEstado   mision;
} EstadoUgv;

extern EstadoUgv g_ugv;

#endif /* ESTADO_UGV_H */
