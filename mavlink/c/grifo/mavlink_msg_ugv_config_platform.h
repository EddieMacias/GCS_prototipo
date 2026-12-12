#pragma once
// MESSAGE UGV_CONFIG_PLATFORM PACKING

#include <stdint.h>

#define MAVLINK_MSG_ID_UGV_CONFIG_PLATFORM 42510


typedef struct __mavlink_ugv_config_platform_t {
 float radio_rueda; /*< [m] Radio de las ruedas de tracción (RADIORUEDA).*/
 float batalla; /*< [m] Batalla: distancia entre ejes (BATALLA).*/
 float via; /*< [m] Ancho de vía trasero (VIA).*/
 uint32_t encoder_cpr; /*<  Pulsos por vuelta del eje del motor, por canal (ENCODERCPR).*/
 float reduccion; /*<  Reducción motor:rueda (REDUCCION).*/
 float angulo_max; /*< [deg] Ángulo de dirección máximo que puede pedir el guiado (ANGULOMAX).*/
 float angulo_izq; /*< [deg] Ángulo de las ruedas con PWMMIN (ANGIZQ).*/
 float angulo_der; /*< [deg] Ángulo de las ruedas con PWMMAX (ANGDER).*/
 float bias; /*< [deg] Trim de la dirección (BIAS).*/
 float vel_servo; /*< [deg/s] Velocidad de giro del servo (VELSERVO).*/
 float vel_max; /*< [m/s] Velocidad máxima (VELMAX).*/
 float acel_max; /*< [m/s/s] Aceleración máxima (ACELMAX).*/
 float frenado_max; /*< [m/s/s] Frenado máximo (FRENADOMAX).*/
 float vel_crucero; /*< [m/s] Velocidad de crucero en AUTO (VELCRUCERO).*/
 float radio_wp; /*< [m] Radio de llegada al waypoint (RADIOWP).*/
 float lookahead; /*< [m] Distancia de anticipación del guiado (LOOKAHEAD).*/
 float declinacion; /*< [deg] Declinación magnética (DECLINACION).*/
 float fs_datalink; /*< [s] Sin datalink → HOLD tras (FSDATALINK).*/
 float fs_rc; /*< [s] Sin radio → acción tras (FSRC).*/
 float vcelda_aviso; /*< [V] Aviso de batería, por celda (VCELDAAVISO).*/
 float vcelda_crit; /*< [V] Batería crítica → volver a Home, por celda (VCELDACRIT).*/
 float vcelda_hold; /*< [V] Protección → HOLD, por celda (VCELDAHOLD).*/
 float motor_vnom; /*< [V] Voltaje nominal de los motores, compensación de voltaje (MOTORVNOM).*/
 uint16_t largo; /*< [mm] Largo total (LARGO).*/
 uint16_t ancho; /*< [mm] Ancho total (ANCHO).*/
 uint16_t alto; /*< [mm] Alto total (ALTO).*/
 uint16_t pwm_min; /*< [us] Pulso del servo a tope izquierdo (PWMMIN).*/
 uint16_t pwm_centro; /*< [us] Pulso del servo recto (PWMCENTRO).*/
 uint16_t pwm_max; /*< [us] Pulso del servo a tope derecho (PWMMAX).*/
 uint16_t capacidad; /*< [mAh] Capacidad de la batería (CAPACIDAD).*/
 uint8_t target_system; /*<  Destino: ID de sistema (vehículo, o 255 = GCS en el eco).*/
 uint8_t target_component; /*<  Destino: ID de componente.*/
 uint8_t result; /*<  Solo en el eco. La GCS envía 3 (se ignora).*/
 uint8_t celdas; /*<  Celdas de la batería: 0 = detectar al arrancar, 3 o 6 (CELDAS).*/
 uint8_t manual_max; /*< [%] PWM máximo en MANUAL directo (MANUALMAX).*/
 uint8_t flags; /*<  Inversiones, diferencial y MANUAL con PID.*/
} mavlink_ugv_config_platform_t;

#define MAVLINK_MSG_ID_UGV_CONFIG_PLATFORM_LEN 112
#define MAVLINK_MSG_ID_UGV_CONFIG_PLATFORM_MIN_LEN 112
#define MAVLINK_MSG_ID_42510_LEN 112
#define MAVLINK_MSG_ID_42510_MIN_LEN 112

#define MAVLINK_MSG_ID_UGV_CONFIG_PLATFORM_CRC 133
#define MAVLINK_MSG_ID_42510_CRC 133



#if MAVLINK_COMMAND_24BIT
#define MAVLINK_MESSAGE_INFO_UGV_CONFIG_PLATFORM { \
    42510, \
    "UGV_CONFIG_PLATFORM", \
    36, \
    {  { "target_system", NULL, MAVLINK_TYPE_UINT8_T, 0, 106, offsetof(mavlink_ugv_config_platform_t, target_system) }, \
         { "target_component", NULL, MAVLINK_TYPE_UINT8_T, 0, 107, offsetof(mavlink_ugv_config_platform_t, target_component) }, \
         { "result", NULL, MAVLINK_TYPE_UINT8_T, 0, 108, offsetof(mavlink_ugv_config_platform_t, result) }, \
         { "largo", NULL, MAVLINK_TYPE_UINT16_T, 0, 92, offsetof(mavlink_ugv_config_platform_t, largo) }, \
         { "ancho", NULL, MAVLINK_TYPE_UINT16_T, 0, 94, offsetof(mavlink_ugv_config_platform_t, ancho) }, \
         { "alto", NULL, MAVLINK_TYPE_UINT16_T, 0, 96, offsetof(mavlink_ugv_config_platform_t, alto) }, \
         { "radio_rueda", NULL, MAVLINK_TYPE_FLOAT, 0, 0, offsetof(mavlink_ugv_config_platform_t, radio_rueda) }, \
         { "batalla", NULL, MAVLINK_TYPE_FLOAT, 0, 4, offsetof(mavlink_ugv_config_platform_t, batalla) }, \
         { "via", NULL, MAVLINK_TYPE_FLOAT, 0, 8, offsetof(mavlink_ugv_config_platform_t, via) }, \
         { "encoder_cpr", NULL, MAVLINK_TYPE_UINT32_T, 0, 12, offsetof(mavlink_ugv_config_platform_t, encoder_cpr) }, \
         { "reduccion", NULL, MAVLINK_TYPE_FLOAT, 0, 16, offsetof(mavlink_ugv_config_platform_t, reduccion) }, \
         { "angulo_max", NULL, MAVLINK_TYPE_FLOAT, 0, 20, offsetof(mavlink_ugv_config_platform_t, angulo_max) }, \
         { "angulo_izq", NULL, MAVLINK_TYPE_FLOAT, 0, 24, offsetof(mavlink_ugv_config_platform_t, angulo_izq) }, \
         { "angulo_der", NULL, MAVLINK_TYPE_FLOAT, 0, 28, offsetof(mavlink_ugv_config_platform_t, angulo_der) }, \
         { "bias", NULL, MAVLINK_TYPE_FLOAT, 0, 32, offsetof(mavlink_ugv_config_platform_t, bias) }, \
         { "vel_servo", NULL, MAVLINK_TYPE_FLOAT, 0, 36, offsetof(mavlink_ugv_config_platform_t, vel_servo) }, \
         { "pwm_min", NULL, MAVLINK_TYPE_UINT16_T, 0, 98, offsetof(mavlink_ugv_config_platform_t, pwm_min) }, \
         { "pwm_centro", NULL, MAVLINK_TYPE_UINT16_T, 0, 100, offsetof(mavlink_ugv_config_platform_t, pwm_centro) }, \
         { "pwm_max", NULL, MAVLINK_TYPE_UINT16_T, 0, 102, offsetof(mavlink_ugv_config_platform_t, pwm_max) }, \
         { "vel_max", NULL, MAVLINK_TYPE_FLOAT, 0, 40, offsetof(mavlink_ugv_config_platform_t, vel_max) }, \
         { "acel_max", NULL, MAVLINK_TYPE_FLOAT, 0, 44, offsetof(mavlink_ugv_config_platform_t, acel_max) }, \
         { "frenado_max", NULL, MAVLINK_TYPE_FLOAT, 0, 48, offsetof(mavlink_ugv_config_platform_t, frenado_max) }, \
         { "vel_crucero", NULL, MAVLINK_TYPE_FLOAT, 0, 52, offsetof(mavlink_ugv_config_platform_t, vel_crucero) }, \
         { "radio_wp", NULL, MAVLINK_TYPE_FLOAT, 0, 56, offsetof(mavlink_ugv_config_platform_t, radio_wp) }, \
         { "lookahead", NULL, MAVLINK_TYPE_FLOAT, 0, 60, offsetof(mavlink_ugv_config_platform_t, lookahead) }, \
         { "declinacion", NULL, MAVLINK_TYPE_FLOAT, 0, 64, offsetof(mavlink_ugv_config_platform_t, declinacion) }, \
         { "fs_datalink", NULL, MAVLINK_TYPE_FLOAT, 0, 68, offsetof(mavlink_ugv_config_platform_t, fs_datalink) }, \
         { "fs_rc", NULL, MAVLINK_TYPE_FLOAT, 0, 72, offsetof(mavlink_ugv_config_platform_t, fs_rc) }, \
         { "celdas", NULL, MAVLINK_TYPE_UINT8_T, 0, 109, offsetof(mavlink_ugv_config_platform_t, celdas) }, \
         { "capacidad", NULL, MAVLINK_TYPE_UINT16_T, 0, 104, offsetof(mavlink_ugv_config_platform_t, capacidad) }, \
         { "vcelda_aviso", NULL, MAVLINK_TYPE_FLOAT, 0, 76, offsetof(mavlink_ugv_config_platform_t, vcelda_aviso) }, \
         { "vcelda_crit", NULL, MAVLINK_TYPE_FLOAT, 0, 80, offsetof(mavlink_ugv_config_platform_t, vcelda_crit) }, \
         { "vcelda_hold", NULL, MAVLINK_TYPE_FLOAT, 0, 84, offsetof(mavlink_ugv_config_platform_t, vcelda_hold) }, \
         { "motor_vnom", NULL, MAVLINK_TYPE_FLOAT, 0, 88, offsetof(mavlink_ugv_config_platform_t, motor_vnom) }, \
         { "manual_max", NULL, MAVLINK_TYPE_UINT8_T, 0, 110, offsetof(mavlink_ugv_config_platform_t, manual_max) }, \
         { "flags", NULL, MAVLINK_TYPE_UINT8_T, 0, 111, offsetof(mavlink_ugv_config_platform_t, flags) }, \
         } \
}
#else
#define MAVLINK_MESSAGE_INFO_UGV_CONFIG_PLATFORM { \
    "UGV_CONFIG_PLATFORM", \
    36, \
    {  { "target_system", NULL, MAVLINK_TYPE_UINT8_T, 0, 106, offsetof(mavlink_ugv_config_platform_t, target_system) }, \
         { "target_component", NULL, MAVLINK_TYPE_UINT8_T, 0, 107, offsetof(mavlink_ugv_config_platform_t, target_component) }, \
         { "result", NULL, MAVLINK_TYPE_UINT8_T, 0, 108, offsetof(mavlink_ugv_config_platform_t, result) }, \
         { "largo", NULL, MAVLINK_TYPE_UINT16_T, 0, 92, offsetof(mavlink_ugv_config_platform_t, largo) }, \
         { "ancho", NULL, MAVLINK_TYPE_UINT16_T, 0, 94, offsetof(mavlink_ugv_config_platform_t, ancho) }, \
         { "alto", NULL, MAVLINK_TYPE_UINT16_T, 0, 96, offsetof(mavlink_ugv_config_platform_t, alto) }, \
         { "radio_rueda", NULL, MAVLINK_TYPE_FLOAT, 0, 0, offsetof(mavlink_ugv_config_platform_t, radio_rueda) }, \
         { "batalla", NULL, MAVLINK_TYPE_FLOAT, 0, 4, offsetof(mavlink_ugv_config_platform_t, batalla) }, \
         { "via", NULL, MAVLINK_TYPE_FLOAT, 0, 8, offsetof(mavlink_ugv_config_platform_t, via) }, \
         { "encoder_cpr", NULL, MAVLINK_TYPE_UINT32_T, 0, 12, offsetof(mavlink_ugv_config_platform_t, encoder_cpr) }, \
         { "reduccion", NULL, MAVLINK_TYPE_FLOAT, 0, 16, offsetof(mavlink_ugv_config_platform_t, reduccion) }, \
         { "angulo_max", NULL, MAVLINK_TYPE_FLOAT, 0, 20, offsetof(mavlink_ugv_config_platform_t, angulo_max) }, \
         { "angulo_izq", NULL, MAVLINK_TYPE_FLOAT, 0, 24, offsetof(mavlink_ugv_config_platform_t, angulo_izq) }, \
         { "angulo_der", NULL, MAVLINK_TYPE_FLOAT, 0, 28, offsetof(mavlink_ugv_config_platform_t, angulo_der) }, \
         { "bias", NULL, MAVLINK_TYPE_FLOAT, 0, 32, offsetof(mavlink_ugv_config_platform_t, bias) }, \
         { "vel_servo", NULL, MAVLINK_TYPE_FLOAT, 0, 36, offsetof(mavlink_ugv_config_platform_t, vel_servo) }, \
         { "pwm_min", NULL, MAVLINK_TYPE_UINT16_T, 0, 98, offsetof(mavlink_ugv_config_platform_t, pwm_min) }, \
         { "pwm_centro", NULL, MAVLINK_TYPE_UINT16_T, 0, 100, offsetof(mavlink_ugv_config_platform_t, pwm_centro) }, \
         { "pwm_max", NULL, MAVLINK_TYPE_UINT16_T, 0, 102, offsetof(mavlink_ugv_config_platform_t, pwm_max) }, \
         { "vel_max", NULL, MAVLINK_TYPE_FLOAT, 0, 40, offsetof(mavlink_ugv_config_platform_t, vel_max) }, \
         { "acel_max", NULL, MAVLINK_TYPE_FLOAT, 0, 44, offsetof(mavlink_ugv_config_platform_t, acel_max) }, \
         { "frenado_max", NULL, MAVLINK_TYPE_FLOAT, 0, 48, offsetof(mavlink_ugv_config_platform_t, frenado_max) }, \
         { "vel_crucero", NULL, MAVLINK_TYPE_FLOAT, 0, 52, offsetof(mavlink_ugv_config_platform_t, vel_crucero) }, \
         { "radio_wp", NULL, MAVLINK_TYPE_FLOAT, 0, 56, offsetof(mavlink_ugv_config_platform_t, radio_wp) }, \
         { "lookahead", NULL, MAVLINK_TYPE_FLOAT, 0, 60, offsetof(mavlink_ugv_config_platform_t, lookahead) }, \
         { "declinacion", NULL, MAVLINK_TYPE_FLOAT, 0, 64, offsetof(mavlink_ugv_config_platform_t, declinacion) }, \
         { "fs_datalink", NULL, MAVLINK_TYPE_FLOAT, 0, 68, offsetof(mavlink_ugv_config_platform_t, fs_datalink) }, \
         { "fs_rc", NULL, MAVLINK_TYPE_FLOAT, 0, 72, offsetof(mavlink_ugv_config_platform_t, fs_rc) }, \
         { "celdas", NULL, MAVLINK_TYPE_UINT8_T, 0, 109, offsetof(mavlink_ugv_config_platform_t, celdas) }, \
         { "capacidad", NULL, MAVLINK_TYPE_UINT16_T, 0, 104, offsetof(mavlink_ugv_config_platform_t, capacidad) }, \
         { "vcelda_aviso", NULL, MAVLINK_TYPE_FLOAT, 0, 76, offsetof(mavlink_ugv_config_platform_t, vcelda_aviso) }, \
         { "vcelda_crit", NULL, MAVLINK_TYPE_FLOAT, 0, 80, offsetof(mavlink_ugv_config_platform_t, vcelda_crit) }, \
         { "vcelda_hold", NULL, MAVLINK_TYPE_FLOAT, 0, 84, offsetof(mavlink_ugv_config_platform_t, vcelda_hold) }, \
         { "motor_vnom", NULL, MAVLINK_TYPE_FLOAT, 0, 88, offsetof(mavlink_ugv_config_platform_t, motor_vnom) }, \
         { "manual_max", NULL, MAVLINK_TYPE_UINT8_T, 0, 110, offsetof(mavlink_ugv_config_platform_t, manual_max) }, \
         { "flags", NULL, MAVLINK_TYPE_UINT8_T, 0, 111, offsetof(mavlink_ugv_config_platform_t, flags) }, \
         } \
}
#endif

/**
 * @brief Pack a ugv_config_platform message
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param msg The MAVLink message to compress the data into
 *
 * @param target_system  Destino: ID de sistema (vehículo, o 255 = GCS en el eco).
 * @param target_component  Destino: ID de componente.
 * @param result  Solo en el eco. La GCS envía 3 (se ignora).
 * @param largo [mm] Largo total (LARGO).
 * @param ancho [mm] Ancho total (ANCHO).
 * @param alto [mm] Alto total (ALTO).
 * @param radio_rueda [m] Radio de las ruedas de tracción (RADIORUEDA).
 * @param batalla [m] Batalla: distancia entre ejes (BATALLA).
 * @param via [m] Ancho de vía trasero (VIA).
 * @param encoder_cpr  Pulsos por vuelta del eje del motor, por canal (ENCODERCPR).
 * @param reduccion  Reducción motor:rueda (REDUCCION).
 * @param angulo_max [deg] Ángulo de dirección máximo que puede pedir el guiado (ANGULOMAX).
 * @param angulo_izq [deg] Ángulo de las ruedas con PWMMIN (ANGIZQ).
 * @param angulo_der [deg] Ángulo de las ruedas con PWMMAX (ANGDER).
 * @param bias [deg] Trim de la dirección (BIAS).
 * @param vel_servo [deg/s] Velocidad de giro del servo (VELSERVO).
 * @param pwm_min [us] Pulso del servo a tope izquierdo (PWMMIN).
 * @param pwm_centro [us] Pulso del servo recto (PWMCENTRO).
 * @param pwm_max [us] Pulso del servo a tope derecho (PWMMAX).
 * @param vel_max [m/s] Velocidad máxima (VELMAX).
 * @param acel_max [m/s/s] Aceleración máxima (ACELMAX).
 * @param frenado_max [m/s/s] Frenado máximo (FRENADOMAX).
 * @param vel_crucero [m/s] Velocidad de crucero en AUTO (VELCRUCERO).
 * @param radio_wp [m] Radio de llegada al waypoint (RADIOWP).
 * @param lookahead [m] Distancia de anticipación del guiado (LOOKAHEAD).
 * @param declinacion [deg] Declinación magnética (DECLINACION).
 * @param fs_datalink [s] Sin datalink → HOLD tras (FSDATALINK).
 * @param fs_rc [s] Sin radio → acción tras (FSRC).
 * @param celdas  Celdas de la batería: 0 = detectar al arrancar, 3 o 6 (CELDAS).
 * @param capacidad [mAh] Capacidad de la batería (CAPACIDAD).
 * @param vcelda_aviso [V] Aviso de batería, por celda (VCELDAAVISO).
 * @param vcelda_crit [V] Batería crítica → volver a Home, por celda (VCELDACRIT).
 * @param vcelda_hold [V] Protección → HOLD, por celda (VCELDAHOLD).
 * @param motor_vnom [V] Voltaje nominal de los motores, compensación de voltaje (MOTORVNOM).
 * @param manual_max [%] PWM máximo en MANUAL directo (MANUALMAX).
 * @param flags  Inversiones, diferencial y MANUAL con PID.
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_ugv_config_platform_pack(uint8_t system_id, uint8_t component_id, mavlink_message_t* msg,
                               uint8_t target_system, uint8_t target_component, uint8_t result, uint16_t largo, uint16_t ancho, uint16_t alto, float radio_rueda, float batalla, float via, uint32_t encoder_cpr, float reduccion, float angulo_max, float angulo_izq, float angulo_der, float bias, float vel_servo, uint16_t pwm_min, uint16_t pwm_centro, uint16_t pwm_max, float vel_max, float acel_max, float frenado_max, float vel_crucero, float radio_wp, float lookahead, float declinacion, float fs_datalink, float fs_rc, uint8_t celdas, uint16_t capacidad, float vcelda_aviso, float vcelda_crit, float vcelda_hold, float motor_vnom, uint8_t manual_max, uint8_t flags)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_UGV_CONFIG_PLATFORM_LEN];
    _mav_put_float(buf, 0, radio_rueda);
    _mav_put_float(buf, 4, batalla);
    _mav_put_float(buf, 8, via);
    _mav_put_uint32_t(buf, 12, encoder_cpr);
    _mav_put_float(buf, 16, reduccion);
    _mav_put_float(buf, 20, angulo_max);
    _mav_put_float(buf, 24, angulo_izq);
    _mav_put_float(buf, 28, angulo_der);
    _mav_put_float(buf, 32, bias);
    _mav_put_float(buf, 36, vel_servo);
    _mav_put_float(buf, 40, vel_max);
    _mav_put_float(buf, 44, acel_max);
    _mav_put_float(buf, 48, frenado_max);
    _mav_put_float(buf, 52, vel_crucero);
    _mav_put_float(buf, 56, radio_wp);
    _mav_put_float(buf, 60, lookahead);
    _mav_put_float(buf, 64, declinacion);
    _mav_put_float(buf, 68, fs_datalink);
    _mav_put_float(buf, 72, fs_rc);
    _mav_put_float(buf, 76, vcelda_aviso);
    _mav_put_float(buf, 80, vcelda_crit);
    _mav_put_float(buf, 84, vcelda_hold);
    _mav_put_float(buf, 88, motor_vnom);
    _mav_put_uint16_t(buf, 92, largo);
    _mav_put_uint16_t(buf, 94, ancho);
    _mav_put_uint16_t(buf, 96, alto);
    _mav_put_uint16_t(buf, 98, pwm_min);
    _mav_put_uint16_t(buf, 100, pwm_centro);
    _mav_put_uint16_t(buf, 102, pwm_max);
    _mav_put_uint16_t(buf, 104, capacidad);
    _mav_put_uint8_t(buf, 106, target_system);
    _mav_put_uint8_t(buf, 107, target_component);
    _mav_put_uint8_t(buf, 108, result);
    _mav_put_uint8_t(buf, 109, celdas);
    _mav_put_uint8_t(buf, 110, manual_max);
    _mav_put_uint8_t(buf, 111, flags);

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_UGV_CONFIG_PLATFORM_LEN);
#else
    mavlink_ugv_config_platform_t packet;
    packet.radio_rueda = radio_rueda;
    packet.batalla = batalla;
    packet.via = via;
    packet.encoder_cpr = encoder_cpr;
    packet.reduccion = reduccion;
    packet.angulo_max = angulo_max;
    packet.angulo_izq = angulo_izq;
    packet.angulo_der = angulo_der;
    packet.bias = bias;
    packet.vel_servo = vel_servo;
    packet.vel_max = vel_max;
    packet.acel_max = acel_max;
    packet.frenado_max = frenado_max;
    packet.vel_crucero = vel_crucero;
    packet.radio_wp = radio_wp;
    packet.lookahead = lookahead;
    packet.declinacion = declinacion;
    packet.fs_datalink = fs_datalink;
    packet.fs_rc = fs_rc;
    packet.vcelda_aviso = vcelda_aviso;
    packet.vcelda_crit = vcelda_crit;
    packet.vcelda_hold = vcelda_hold;
    packet.motor_vnom = motor_vnom;
    packet.largo = largo;
    packet.ancho = ancho;
    packet.alto = alto;
    packet.pwm_min = pwm_min;
    packet.pwm_centro = pwm_centro;
    packet.pwm_max = pwm_max;
    packet.capacidad = capacidad;
    packet.target_system = target_system;
    packet.target_component = target_component;
    packet.result = result;
    packet.celdas = celdas;
    packet.manual_max = manual_max;
    packet.flags = flags;

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_UGV_CONFIG_PLATFORM_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_UGV_CONFIG_PLATFORM;
    return mavlink_finalize_message(msg, system_id, component_id, MAVLINK_MSG_ID_UGV_CONFIG_PLATFORM_MIN_LEN, MAVLINK_MSG_ID_UGV_CONFIG_PLATFORM_LEN, MAVLINK_MSG_ID_UGV_CONFIG_PLATFORM_CRC);
}

/**
 * @brief Pack a ugv_config_platform message
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param status MAVLink status structure
 * @param msg The MAVLink message to compress the data into
 *
 * @param target_system  Destino: ID de sistema (vehículo, o 255 = GCS en el eco).
 * @param target_component  Destino: ID de componente.
 * @param result  Solo en el eco. La GCS envía 3 (se ignora).
 * @param largo [mm] Largo total (LARGO).
 * @param ancho [mm] Ancho total (ANCHO).
 * @param alto [mm] Alto total (ALTO).
 * @param radio_rueda [m] Radio de las ruedas de tracción (RADIORUEDA).
 * @param batalla [m] Batalla: distancia entre ejes (BATALLA).
 * @param via [m] Ancho de vía trasero (VIA).
 * @param encoder_cpr  Pulsos por vuelta del eje del motor, por canal (ENCODERCPR).
 * @param reduccion  Reducción motor:rueda (REDUCCION).
 * @param angulo_max [deg] Ángulo de dirección máximo que puede pedir el guiado (ANGULOMAX).
 * @param angulo_izq [deg] Ángulo de las ruedas con PWMMIN (ANGIZQ).
 * @param angulo_der [deg] Ángulo de las ruedas con PWMMAX (ANGDER).
 * @param bias [deg] Trim de la dirección (BIAS).
 * @param vel_servo [deg/s] Velocidad de giro del servo (VELSERVO).
 * @param pwm_min [us] Pulso del servo a tope izquierdo (PWMMIN).
 * @param pwm_centro [us] Pulso del servo recto (PWMCENTRO).
 * @param pwm_max [us] Pulso del servo a tope derecho (PWMMAX).
 * @param vel_max [m/s] Velocidad máxima (VELMAX).
 * @param acel_max [m/s/s] Aceleración máxima (ACELMAX).
 * @param frenado_max [m/s/s] Frenado máximo (FRENADOMAX).
 * @param vel_crucero [m/s] Velocidad de crucero en AUTO (VELCRUCERO).
 * @param radio_wp [m] Radio de llegada al waypoint (RADIOWP).
 * @param lookahead [m] Distancia de anticipación del guiado (LOOKAHEAD).
 * @param declinacion [deg] Declinación magnética (DECLINACION).
 * @param fs_datalink [s] Sin datalink → HOLD tras (FSDATALINK).
 * @param fs_rc [s] Sin radio → acción tras (FSRC).
 * @param celdas  Celdas de la batería: 0 = detectar al arrancar, 3 o 6 (CELDAS).
 * @param capacidad [mAh] Capacidad de la batería (CAPACIDAD).
 * @param vcelda_aviso [V] Aviso de batería, por celda (VCELDAAVISO).
 * @param vcelda_crit [V] Batería crítica → volver a Home, por celda (VCELDACRIT).
 * @param vcelda_hold [V] Protección → HOLD, por celda (VCELDAHOLD).
 * @param motor_vnom [V] Voltaje nominal de los motores, compensación de voltaje (MOTORVNOM).
 * @param manual_max [%] PWM máximo en MANUAL directo (MANUALMAX).
 * @param flags  Inversiones, diferencial y MANUAL con PID.
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_ugv_config_platform_pack_status(uint8_t system_id, uint8_t component_id, mavlink_status_t *_status, mavlink_message_t* msg,
                               uint8_t target_system, uint8_t target_component, uint8_t result, uint16_t largo, uint16_t ancho, uint16_t alto, float radio_rueda, float batalla, float via, uint32_t encoder_cpr, float reduccion, float angulo_max, float angulo_izq, float angulo_der, float bias, float vel_servo, uint16_t pwm_min, uint16_t pwm_centro, uint16_t pwm_max, float vel_max, float acel_max, float frenado_max, float vel_crucero, float radio_wp, float lookahead, float declinacion, float fs_datalink, float fs_rc, uint8_t celdas, uint16_t capacidad, float vcelda_aviso, float vcelda_crit, float vcelda_hold, float motor_vnom, uint8_t manual_max, uint8_t flags)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_UGV_CONFIG_PLATFORM_LEN];
    _mav_put_float(buf, 0, radio_rueda);
    _mav_put_float(buf, 4, batalla);
    _mav_put_float(buf, 8, via);
    _mav_put_uint32_t(buf, 12, encoder_cpr);
    _mav_put_float(buf, 16, reduccion);
    _mav_put_float(buf, 20, angulo_max);
    _mav_put_float(buf, 24, angulo_izq);
    _mav_put_float(buf, 28, angulo_der);
    _mav_put_float(buf, 32, bias);
    _mav_put_float(buf, 36, vel_servo);
    _mav_put_float(buf, 40, vel_max);
    _mav_put_float(buf, 44, acel_max);
    _mav_put_float(buf, 48, frenado_max);
    _mav_put_float(buf, 52, vel_crucero);
    _mav_put_float(buf, 56, radio_wp);
    _mav_put_float(buf, 60, lookahead);
    _mav_put_float(buf, 64, declinacion);
    _mav_put_float(buf, 68, fs_datalink);
    _mav_put_float(buf, 72, fs_rc);
    _mav_put_float(buf, 76, vcelda_aviso);
    _mav_put_float(buf, 80, vcelda_crit);
    _mav_put_float(buf, 84, vcelda_hold);
    _mav_put_float(buf, 88, motor_vnom);
    _mav_put_uint16_t(buf, 92, largo);
    _mav_put_uint16_t(buf, 94, ancho);
    _mav_put_uint16_t(buf, 96, alto);
    _mav_put_uint16_t(buf, 98, pwm_min);
    _mav_put_uint16_t(buf, 100, pwm_centro);
    _mav_put_uint16_t(buf, 102, pwm_max);
    _mav_put_uint16_t(buf, 104, capacidad);
    _mav_put_uint8_t(buf, 106, target_system);
    _mav_put_uint8_t(buf, 107, target_component);
    _mav_put_uint8_t(buf, 108, result);
    _mav_put_uint8_t(buf, 109, celdas);
    _mav_put_uint8_t(buf, 110, manual_max);
    _mav_put_uint8_t(buf, 111, flags);

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_UGV_CONFIG_PLATFORM_LEN);
#else
    mavlink_ugv_config_platform_t packet;
    packet.radio_rueda = radio_rueda;
    packet.batalla = batalla;
    packet.via = via;
    packet.encoder_cpr = encoder_cpr;
    packet.reduccion = reduccion;
    packet.angulo_max = angulo_max;
    packet.angulo_izq = angulo_izq;
    packet.angulo_der = angulo_der;
    packet.bias = bias;
    packet.vel_servo = vel_servo;
    packet.vel_max = vel_max;
    packet.acel_max = acel_max;
    packet.frenado_max = frenado_max;
    packet.vel_crucero = vel_crucero;
    packet.radio_wp = radio_wp;
    packet.lookahead = lookahead;
    packet.declinacion = declinacion;
    packet.fs_datalink = fs_datalink;
    packet.fs_rc = fs_rc;
    packet.vcelda_aviso = vcelda_aviso;
    packet.vcelda_crit = vcelda_crit;
    packet.vcelda_hold = vcelda_hold;
    packet.motor_vnom = motor_vnom;
    packet.largo = largo;
    packet.ancho = ancho;
    packet.alto = alto;
    packet.pwm_min = pwm_min;
    packet.pwm_centro = pwm_centro;
    packet.pwm_max = pwm_max;
    packet.capacidad = capacidad;
    packet.target_system = target_system;
    packet.target_component = target_component;
    packet.result = result;
    packet.celdas = celdas;
    packet.manual_max = manual_max;
    packet.flags = flags;

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_UGV_CONFIG_PLATFORM_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_UGV_CONFIG_PLATFORM;
#if MAVLINK_CRC_EXTRA
    return mavlink_finalize_message_buffer(msg, system_id, component_id, _status, MAVLINK_MSG_ID_UGV_CONFIG_PLATFORM_MIN_LEN, MAVLINK_MSG_ID_UGV_CONFIG_PLATFORM_LEN, MAVLINK_MSG_ID_UGV_CONFIG_PLATFORM_CRC);
#else
    return mavlink_finalize_message_buffer(msg, system_id, component_id, _status, MAVLINK_MSG_ID_UGV_CONFIG_PLATFORM_MIN_LEN, MAVLINK_MSG_ID_UGV_CONFIG_PLATFORM_LEN);
#endif
}

/**
 * @brief Pack a ugv_config_platform message on a channel
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param chan The MAVLink channel this message will be sent over
 * @param msg The MAVLink message to compress the data into
 * @param target_system  Destino: ID de sistema (vehículo, o 255 = GCS en el eco).
 * @param target_component  Destino: ID de componente.
 * @param result  Solo en el eco. La GCS envía 3 (se ignora).
 * @param largo [mm] Largo total (LARGO).
 * @param ancho [mm] Ancho total (ANCHO).
 * @param alto [mm] Alto total (ALTO).
 * @param radio_rueda [m] Radio de las ruedas de tracción (RADIORUEDA).
 * @param batalla [m] Batalla: distancia entre ejes (BATALLA).
 * @param via [m] Ancho de vía trasero (VIA).
 * @param encoder_cpr  Pulsos por vuelta del eje del motor, por canal (ENCODERCPR).
 * @param reduccion  Reducción motor:rueda (REDUCCION).
 * @param angulo_max [deg] Ángulo de dirección máximo que puede pedir el guiado (ANGULOMAX).
 * @param angulo_izq [deg] Ángulo de las ruedas con PWMMIN (ANGIZQ).
 * @param angulo_der [deg] Ángulo de las ruedas con PWMMAX (ANGDER).
 * @param bias [deg] Trim de la dirección (BIAS).
 * @param vel_servo [deg/s] Velocidad de giro del servo (VELSERVO).
 * @param pwm_min [us] Pulso del servo a tope izquierdo (PWMMIN).
 * @param pwm_centro [us] Pulso del servo recto (PWMCENTRO).
 * @param pwm_max [us] Pulso del servo a tope derecho (PWMMAX).
 * @param vel_max [m/s] Velocidad máxima (VELMAX).
 * @param acel_max [m/s/s] Aceleración máxima (ACELMAX).
 * @param frenado_max [m/s/s] Frenado máximo (FRENADOMAX).
 * @param vel_crucero [m/s] Velocidad de crucero en AUTO (VELCRUCERO).
 * @param radio_wp [m] Radio de llegada al waypoint (RADIOWP).
 * @param lookahead [m] Distancia de anticipación del guiado (LOOKAHEAD).
 * @param declinacion [deg] Declinación magnética (DECLINACION).
 * @param fs_datalink [s] Sin datalink → HOLD tras (FSDATALINK).
 * @param fs_rc [s] Sin radio → acción tras (FSRC).
 * @param celdas  Celdas de la batería: 0 = detectar al arrancar, 3 o 6 (CELDAS).
 * @param capacidad [mAh] Capacidad de la batería (CAPACIDAD).
 * @param vcelda_aviso [V] Aviso de batería, por celda (VCELDAAVISO).
 * @param vcelda_crit [V] Batería crítica → volver a Home, por celda (VCELDACRIT).
 * @param vcelda_hold [V] Protección → HOLD, por celda (VCELDAHOLD).
 * @param motor_vnom [V] Voltaje nominal de los motores, compensación de voltaje (MOTORVNOM).
 * @param manual_max [%] PWM máximo en MANUAL directo (MANUALMAX).
 * @param flags  Inversiones, diferencial y MANUAL con PID.
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_ugv_config_platform_pack_chan(uint8_t system_id, uint8_t component_id, uint8_t chan,
                               mavlink_message_t* msg,
                                   uint8_t target_system,uint8_t target_component,uint8_t result,uint16_t largo,uint16_t ancho,uint16_t alto,float radio_rueda,float batalla,float via,uint32_t encoder_cpr,float reduccion,float angulo_max,float angulo_izq,float angulo_der,float bias,float vel_servo,uint16_t pwm_min,uint16_t pwm_centro,uint16_t pwm_max,float vel_max,float acel_max,float frenado_max,float vel_crucero,float radio_wp,float lookahead,float declinacion,float fs_datalink,float fs_rc,uint8_t celdas,uint16_t capacidad,float vcelda_aviso,float vcelda_crit,float vcelda_hold,float motor_vnom,uint8_t manual_max,uint8_t flags)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_UGV_CONFIG_PLATFORM_LEN];
    _mav_put_float(buf, 0, radio_rueda);
    _mav_put_float(buf, 4, batalla);
    _mav_put_float(buf, 8, via);
    _mav_put_uint32_t(buf, 12, encoder_cpr);
    _mav_put_float(buf, 16, reduccion);
    _mav_put_float(buf, 20, angulo_max);
    _mav_put_float(buf, 24, angulo_izq);
    _mav_put_float(buf, 28, angulo_der);
    _mav_put_float(buf, 32, bias);
    _mav_put_float(buf, 36, vel_servo);
    _mav_put_float(buf, 40, vel_max);
    _mav_put_float(buf, 44, acel_max);
    _mav_put_float(buf, 48, frenado_max);
    _mav_put_float(buf, 52, vel_crucero);
    _mav_put_float(buf, 56, radio_wp);
    _mav_put_float(buf, 60, lookahead);
    _mav_put_float(buf, 64, declinacion);
    _mav_put_float(buf, 68, fs_datalink);
    _mav_put_float(buf, 72, fs_rc);
    _mav_put_float(buf, 76, vcelda_aviso);
    _mav_put_float(buf, 80, vcelda_crit);
    _mav_put_float(buf, 84, vcelda_hold);
    _mav_put_float(buf, 88, motor_vnom);
    _mav_put_uint16_t(buf, 92, largo);
    _mav_put_uint16_t(buf, 94, ancho);
    _mav_put_uint16_t(buf, 96, alto);
    _mav_put_uint16_t(buf, 98, pwm_min);
    _mav_put_uint16_t(buf, 100, pwm_centro);
    _mav_put_uint16_t(buf, 102, pwm_max);
    _mav_put_uint16_t(buf, 104, capacidad);
    _mav_put_uint8_t(buf, 106, target_system);
    _mav_put_uint8_t(buf, 107, target_component);
    _mav_put_uint8_t(buf, 108, result);
    _mav_put_uint8_t(buf, 109, celdas);
    _mav_put_uint8_t(buf, 110, manual_max);
    _mav_put_uint8_t(buf, 111, flags);

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_UGV_CONFIG_PLATFORM_LEN);
#else
    mavlink_ugv_config_platform_t packet;
    packet.radio_rueda = radio_rueda;
    packet.batalla = batalla;
    packet.via = via;
    packet.encoder_cpr = encoder_cpr;
    packet.reduccion = reduccion;
    packet.angulo_max = angulo_max;
    packet.angulo_izq = angulo_izq;
    packet.angulo_der = angulo_der;
    packet.bias = bias;
    packet.vel_servo = vel_servo;
    packet.vel_max = vel_max;
    packet.acel_max = acel_max;
    packet.frenado_max = frenado_max;
    packet.vel_crucero = vel_crucero;
    packet.radio_wp = radio_wp;
    packet.lookahead = lookahead;
    packet.declinacion = declinacion;
    packet.fs_datalink = fs_datalink;
    packet.fs_rc = fs_rc;
    packet.vcelda_aviso = vcelda_aviso;
    packet.vcelda_crit = vcelda_crit;
    packet.vcelda_hold = vcelda_hold;
    packet.motor_vnom = motor_vnom;
    packet.largo = largo;
    packet.ancho = ancho;
    packet.alto = alto;
    packet.pwm_min = pwm_min;
    packet.pwm_centro = pwm_centro;
    packet.pwm_max = pwm_max;
    packet.capacidad = capacidad;
    packet.target_system = target_system;
    packet.target_component = target_component;
    packet.result = result;
    packet.celdas = celdas;
    packet.manual_max = manual_max;
    packet.flags = flags;

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_UGV_CONFIG_PLATFORM_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_UGV_CONFIG_PLATFORM;
    return mavlink_finalize_message_chan(msg, system_id, component_id, chan, MAVLINK_MSG_ID_UGV_CONFIG_PLATFORM_MIN_LEN, MAVLINK_MSG_ID_UGV_CONFIG_PLATFORM_LEN, MAVLINK_MSG_ID_UGV_CONFIG_PLATFORM_CRC);
}

/**
 * @brief Encode a ugv_config_platform struct
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param msg The MAVLink message to compress the data into
 * @param ugv_config_platform C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_ugv_config_platform_encode(uint8_t system_id, uint8_t component_id, mavlink_message_t* msg, const mavlink_ugv_config_platform_t* ugv_config_platform)
{
    return mavlink_msg_ugv_config_platform_pack(system_id, component_id, msg, ugv_config_platform->target_system, ugv_config_platform->target_component, ugv_config_platform->result, ugv_config_platform->largo, ugv_config_platform->ancho, ugv_config_platform->alto, ugv_config_platform->radio_rueda, ugv_config_platform->batalla, ugv_config_platform->via, ugv_config_platform->encoder_cpr, ugv_config_platform->reduccion, ugv_config_platform->angulo_max, ugv_config_platform->angulo_izq, ugv_config_platform->angulo_der, ugv_config_platform->bias, ugv_config_platform->vel_servo, ugv_config_platform->pwm_min, ugv_config_platform->pwm_centro, ugv_config_platform->pwm_max, ugv_config_platform->vel_max, ugv_config_platform->acel_max, ugv_config_platform->frenado_max, ugv_config_platform->vel_crucero, ugv_config_platform->radio_wp, ugv_config_platform->lookahead, ugv_config_platform->declinacion, ugv_config_platform->fs_datalink, ugv_config_platform->fs_rc, ugv_config_platform->celdas, ugv_config_platform->capacidad, ugv_config_platform->vcelda_aviso, ugv_config_platform->vcelda_crit, ugv_config_platform->vcelda_hold, ugv_config_platform->motor_vnom, ugv_config_platform->manual_max, ugv_config_platform->flags);
}

/**
 * @brief Encode a ugv_config_platform struct on a channel
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param chan The MAVLink channel this message will be sent over
 * @param msg The MAVLink message to compress the data into
 * @param ugv_config_platform C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_ugv_config_platform_encode_chan(uint8_t system_id, uint8_t component_id, uint8_t chan, mavlink_message_t* msg, const mavlink_ugv_config_platform_t* ugv_config_platform)
{
    return mavlink_msg_ugv_config_platform_pack_chan(system_id, component_id, chan, msg, ugv_config_platform->target_system, ugv_config_platform->target_component, ugv_config_platform->result, ugv_config_platform->largo, ugv_config_platform->ancho, ugv_config_platform->alto, ugv_config_platform->radio_rueda, ugv_config_platform->batalla, ugv_config_platform->via, ugv_config_platform->encoder_cpr, ugv_config_platform->reduccion, ugv_config_platform->angulo_max, ugv_config_platform->angulo_izq, ugv_config_platform->angulo_der, ugv_config_platform->bias, ugv_config_platform->vel_servo, ugv_config_platform->pwm_min, ugv_config_platform->pwm_centro, ugv_config_platform->pwm_max, ugv_config_platform->vel_max, ugv_config_platform->acel_max, ugv_config_platform->frenado_max, ugv_config_platform->vel_crucero, ugv_config_platform->radio_wp, ugv_config_platform->lookahead, ugv_config_platform->declinacion, ugv_config_platform->fs_datalink, ugv_config_platform->fs_rc, ugv_config_platform->celdas, ugv_config_platform->capacidad, ugv_config_platform->vcelda_aviso, ugv_config_platform->vcelda_crit, ugv_config_platform->vcelda_hold, ugv_config_platform->motor_vnom, ugv_config_platform->manual_max, ugv_config_platform->flags);
}

/**
 * @brief Encode a ugv_config_platform struct with provided status structure
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param status MAVLink status structure
 * @param msg The MAVLink message to compress the data into
 * @param ugv_config_platform C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_ugv_config_platform_encode_status(uint8_t system_id, uint8_t component_id, mavlink_status_t* _status, mavlink_message_t* msg, const mavlink_ugv_config_platform_t* ugv_config_platform)
{
    return mavlink_msg_ugv_config_platform_pack_status(system_id, component_id, _status, msg,  ugv_config_platform->target_system, ugv_config_platform->target_component, ugv_config_platform->result, ugv_config_platform->largo, ugv_config_platform->ancho, ugv_config_platform->alto, ugv_config_platform->radio_rueda, ugv_config_platform->batalla, ugv_config_platform->via, ugv_config_platform->encoder_cpr, ugv_config_platform->reduccion, ugv_config_platform->angulo_max, ugv_config_platform->angulo_izq, ugv_config_platform->angulo_der, ugv_config_platform->bias, ugv_config_platform->vel_servo, ugv_config_platform->pwm_min, ugv_config_platform->pwm_centro, ugv_config_platform->pwm_max, ugv_config_platform->vel_max, ugv_config_platform->acel_max, ugv_config_platform->frenado_max, ugv_config_platform->vel_crucero, ugv_config_platform->radio_wp, ugv_config_platform->lookahead, ugv_config_platform->declinacion, ugv_config_platform->fs_datalink, ugv_config_platform->fs_rc, ugv_config_platform->celdas, ugv_config_platform->capacidad, ugv_config_platform->vcelda_aviso, ugv_config_platform->vcelda_crit, ugv_config_platform->vcelda_hold, ugv_config_platform->motor_vnom, ugv_config_platform->manual_max, ugv_config_platform->flags);
}

/**
 * @brief Send a ugv_config_platform message
 * @param chan MAVLink channel to send the message
 *
 * @param target_system  Destino: ID de sistema (vehículo, o 255 = GCS en el eco).
 * @param target_component  Destino: ID de componente.
 * @param result  Solo en el eco. La GCS envía 3 (se ignora).
 * @param largo [mm] Largo total (LARGO).
 * @param ancho [mm] Ancho total (ANCHO).
 * @param alto [mm] Alto total (ALTO).
 * @param radio_rueda [m] Radio de las ruedas de tracción (RADIORUEDA).
 * @param batalla [m] Batalla: distancia entre ejes (BATALLA).
 * @param via [m] Ancho de vía trasero (VIA).
 * @param encoder_cpr  Pulsos por vuelta del eje del motor, por canal (ENCODERCPR).
 * @param reduccion  Reducción motor:rueda (REDUCCION).
 * @param angulo_max [deg] Ángulo de dirección máximo que puede pedir el guiado (ANGULOMAX).
 * @param angulo_izq [deg] Ángulo de las ruedas con PWMMIN (ANGIZQ).
 * @param angulo_der [deg] Ángulo de las ruedas con PWMMAX (ANGDER).
 * @param bias [deg] Trim de la dirección (BIAS).
 * @param vel_servo [deg/s] Velocidad de giro del servo (VELSERVO).
 * @param pwm_min [us] Pulso del servo a tope izquierdo (PWMMIN).
 * @param pwm_centro [us] Pulso del servo recto (PWMCENTRO).
 * @param pwm_max [us] Pulso del servo a tope derecho (PWMMAX).
 * @param vel_max [m/s] Velocidad máxima (VELMAX).
 * @param acel_max [m/s/s] Aceleración máxima (ACELMAX).
 * @param frenado_max [m/s/s] Frenado máximo (FRENADOMAX).
 * @param vel_crucero [m/s] Velocidad de crucero en AUTO (VELCRUCERO).
 * @param radio_wp [m] Radio de llegada al waypoint (RADIOWP).
 * @param lookahead [m] Distancia de anticipación del guiado (LOOKAHEAD).
 * @param declinacion [deg] Declinación magnética (DECLINACION).
 * @param fs_datalink [s] Sin datalink → HOLD tras (FSDATALINK).
 * @param fs_rc [s] Sin radio → acción tras (FSRC).
 * @param celdas  Celdas de la batería: 0 = detectar al arrancar, 3 o 6 (CELDAS).
 * @param capacidad [mAh] Capacidad de la batería (CAPACIDAD).
 * @param vcelda_aviso [V] Aviso de batería, por celda (VCELDAAVISO).
 * @param vcelda_crit [V] Batería crítica → volver a Home, por celda (VCELDACRIT).
 * @param vcelda_hold [V] Protección → HOLD, por celda (VCELDAHOLD).
 * @param motor_vnom [V] Voltaje nominal de los motores, compensación de voltaje (MOTORVNOM).
 * @param manual_max [%] PWM máximo en MANUAL directo (MANUALMAX).
 * @param flags  Inversiones, diferencial y MANUAL con PID.
 */
#ifdef MAVLINK_USE_CONVENIENCE_FUNCTIONS

static inline void mavlink_msg_ugv_config_platform_send(mavlink_channel_t chan, uint8_t target_system, uint8_t target_component, uint8_t result, uint16_t largo, uint16_t ancho, uint16_t alto, float radio_rueda, float batalla, float via, uint32_t encoder_cpr, float reduccion, float angulo_max, float angulo_izq, float angulo_der, float bias, float vel_servo, uint16_t pwm_min, uint16_t pwm_centro, uint16_t pwm_max, float vel_max, float acel_max, float frenado_max, float vel_crucero, float radio_wp, float lookahead, float declinacion, float fs_datalink, float fs_rc, uint8_t celdas, uint16_t capacidad, float vcelda_aviso, float vcelda_crit, float vcelda_hold, float motor_vnom, uint8_t manual_max, uint8_t flags)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_UGV_CONFIG_PLATFORM_LEN];
    _mav_put_float(buf, 0, radio_rueda);
    _mav_put_float(buf, 4, batalla);
    _mav_put_float(buf, 8, via);
    _mav_put_uint32_t(buf, 12, encoder_cpr);
    _mav_put_float(buf, 16, reduccion);
    _mav_put_float(buf, 20, angulo_max);
    _mav_put_float(buf, 24, angulo_izq);
    _mav_put_float(buf, 28, angulo_der);
    _mav_put_float(buf, 32, bias);
    _mav_put_float(buf, 36, vel_servo);
    _mav_put_float(buf, 40, vel_max);
    _mav_put_float(buf, 44, acel_max);
    _mav_put_float(buf, 48, frenado_max);
    _mav_put_float(buf, 52, vel_crucero);
    _mav_put_float(buf, 56, radio_wp);
    _mav_put_float(buf, 60, lookahead);
    _mav_put_float(buf, 64, declinacion);
    _mav_put_float(buf, 68, fs_datalink);
    _mav_put_float(buf, 72, fs_rc);
    _mav_put_float(buf, 76, vcelda_aviso);
    _mav_put_float(buf, 80, vcelda_crit);
    _mav_put_float(buf, 84, vcelda_hold);
    _mav_put_float(buf, 88, motor_vnom);
    _mav_put_uint16_t(buf, 92, largo);
    _mav_put_uint16_t(buf, 94, ancho);
    _mav_put_uint16_t(buf, 96, alto);
    _mav_put_uint16_t(buf, 98, pwm_min);
    _mav_put_uint16_t(buf, 100, pwm_centro);
    _mav_put_uint16_t(buf, 102, pwm_max);
    _mav_put_uint16_t(buf, 104, capacidad);
    _mav_put_uint8_t(buf, 106, target_system);
    _mav_put_uint8_t(buf, 107, target_component);
    _mav_put_uint8_t(buf, 108, result);
    _mav_put_uint8_t(buf, 109, celdas);
    _mav_put_uint8_t(buf, 110, manual_max);
    _mav_put_uint8_t(buf, 111, flags);

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UGV_CONFIG_PLATFORM, buf, MAVLINK_MSG_ID_UGV_CONFIG_PLATFORM_MIN_LEN, MAVLINK_MSG_ID_UGV_CONFIG_PLATFORM_LEN, MAVLINK_MSG_ID_UGV_CONFIG_PLATFORM_CRC);
#else
    mavlink_ugv_config_platform_t packet;
    packet.radio_rueda = radio_rueda;
    packet.batalla = batalla;
    packet.via = via;
    packet.encoder_cpr = encoder_cpr;
    packet.reduccion = reduccion;
    packet.angulo_max = angulo_max;
    packet.angulo_izq = angulo_izq;
    packet.angulo_der = angulo_der;
    packet.bias = bias;
    packet.vel_servo = vel_servo;
    packet.vel_max = vel_max;
    packet.acel_max = acel_max;
    packet.frenado_max = frenado_max;
    packet.vel_crucero = vel_crucero;
    packet.radio_wp = radio_wp;
    packet.lookahead = lookahead;
    packet.declinacion = declinacion;
    packet.fs_datalink = fs_datalink;
    packet.fs_rc = fs_rc;
    packet.vcelda_aviso = vcelda_aviso;
    packet.vcelda_crit = vcelda_crit;
    packet.vcelda_hold = vcelda_hold;
    packet.motor_vnom = motor_vnom;
    packet.largo = largo;
    packet.ancho = ancho;
    packet.alto = alto;
    packet.pwm_min = pwm_min;
    packet.pwm_centro = pwm_centro;
    packet.pwm_max = pwm_max;
    packet.capacidad = capacidad;
    packet.target_system = target_system;
    packet.target_component = target_component;
    packet.result = result;
    packet.celdas = celdas;
    packet.manual_max = manual_max;
    packet.flags = flags;

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UGV_CONFIG_PLATFORM, (const char *)&packet, MAVLINK_MSG_ID_UGV_CONFIG_PLATFORM_MIN_LEN, MAVLINK_MSG_ID_UGV_CONFIG_PLATFORM_LEN, MAVLINK_MSG_ID_UGV_CONFIG_PLATFORM_CRC);
#endif
}

/**
 * @brief Send a ugv_config_platform message
 * @param chan MAVLink channel to send the message
 * @param struct The MAVLink struct to serialize
 */
static inline void mavlink_msg_ugv_config_platform_send_struct(mavlink_channel_t chan, const mavlink_ugv_config_platform_t* ugv_config_platform)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    mavlink_msg_ugv_config_platform_send(chan, ugv_config_platform->target_system, ugv_config_platform->target_component, ugv_config_platform->result, ugv_config_platform->largo, ugv_config_platform->ancho, ugv_config_platform->alto, ugv_config_platform->radio_rueda, ugv_config_platform->batalla, ugv_config_platform->via, ugv_config_platform->encoder_cpr, ugv_config_platform->reduccion, ugv_config_platform->angulo_max, ugv_config_platform->angulo_izq, ugv_config_platform->angulo_der, ugv_config_platform->bias, ugv_config_platform->vel_servo, ugv_config_platform->pwm_min, ugv_config_platform->pwm_centro, ugv_config_platform->pwm_max, ugv_config_platform->vel_max, ugv_config_platform->acel_max, ugv_config_platform->frenado_max, ugv_config_platform->vel_crucero, ugv_config_platform->radio_wp, ugv_config_platform->lookahead, ugv_config_platform->declinacion, ugv_config_platform->fs_datalink, ugv_config_platform->fs_rc, ugv_config_platform->celdas, ugv_config_platform->capacidad, ugv_config_platform->vcelda_aviso, ugv_config_platform->vcelda_crit, ugv_config_platform->vcelda_hold, ugv_config_platform->motor_vnom, ugv_config_platform->manual_max, ugv_config_platform->flags);
#else
    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UGV_CONFIG_PLATFORM, (const char *)ugv_config_platform, MAVLINK_MSG_ID_UGV_CONFIG_PLATFORM_MIN_LEN, MAVLINK_MSG_ID_UGV_CONFIG_PLATFORM_LEN, MAVLINK_MSG_ID_UGV_CONFIG_PLATFORM_CRC);
#endif
}

#if MAVLINK_MSG_ID_UGV_CONFIG_PLATFORM_LEN <= MAVLINK_MAX_PAYLOAD_LEN
/*
  This variant of _send() can be used to save stack space by reusing
  memory from the receive buffer.  The caller provides a
  mavlink_message_t which is the size of a full mavlink message. This
  is usually the receive buffer for the channel, and allows a reply to an
  incoming message with minimum stack space usage.
 */
static inline void mavlink_msg_ugv_config_platform_send_buf(mavlink_message_t *msgbuf, mavlink_channel_t chan,  uint8_t target_system, uint8_t target_component, uint8_t result, uint16_t largo, uint16_t ancho, uint16_t alto, float radio_rueda, float batalla, float via, uint32_t encoder_cpr, float reduccion, float angulo_max, float angulo_izq, float angulo_der, float bias, float vel_servo, uint16_t pwm_min, uint16_t pwm_centro, uint16_t pwm_max, float vel_max, float acel_max, float frenado_max, float vel_crucero, float radio_wp, float lookahead, float declinacion, float fs_datalink, float fs_rc, uint8_t celdas, uint16_t capacidad, float vcelda_aviso, float vcelda_crit, float vcelda_hold, float motor_vnom, uint8_t manual_max, uint8_t flags)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char *buf = (char *)msgbuf;
    _mav_put_float(buf, 0, radio_rueda);
    _mav_put_float(buf, 4, batalla);
    _mav_put_float(buf, 8, via);
    _mav_put_uint32_t(buf, 12, encoder_cpr);
    _mav_put_float(buf, 16, reduccion);
    _mav_put_float(buf, 20, angulo_max);
    _mav_put_float(buf, 24, angulo_izq);
    _mav_put_float(buf, 28, angulo_der);
    _mav_put_float(buf, 32, bias);
    _mav_put_float(buf, 36, vel_servo);
    _mav_put_float(buf, 40, vel_max);
    _mav_put_float(buf, 44, acel_max);
    _mav_put_float(buf, 48, frenado_max);
    _mav_put_float(buf, 52, vel_crucero);
    _mav_put_float(buf, 56, radio_wp);
    _mav_put_float(buf, 60, lookahead);
    _mav_put_float(buf, 64, declinacion);
    _mav_put_float(buf, 68, fs_datalink);
    _mav_put_float(buf, 72, fs_rc);
    _mav_put_float(buf, 76, vcelda_aviso);
    _mav_put_float(buf, 80, vcelda_crit);
    _mav_put_float(buf, 84, vcelda_hold);
    _mav_put_float(buf, 88, motor_vnom);
    _mav_put_uint16_t(buf, 92, largo);
    _mav_put_uint16_t(buf, 94, ancho);
    _mav_put_uint16_t(buf, 96, alto);
    _mav_put_uint16_t(buf, 98, pwm_min);
    _mav_put_uint16_t(buf, 100, pwm_centro);
    _mav_put_uint16_t(buf, 102, pwm_max);
    _mav_put_uint16_t(buf, 104, capacidad);
    _mav_put_uint8_t(buf, 106, target_system);
    _mav_put_uint8_t(buf, 107, target_component);
    _mav_put_uint8_t(buf, 108, result);
    _mav_put_uint8_t(buf, 109, celdas);
    _mav_put_uint8_t(buf, 110, manual_max);
    _mav_put_uint8_t(buf, 111, flags);

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UGV_CONFIG_PLATFORM, buf, MAVLINK_MSG_ID_UGV_CONFIG_PLATFORM_MIN_LEN, MAVLINK_MSG_ID_UGV_CONFIG_PLATFORM_LEN, MAVLINK_MSG_ID_UGV_CONFIG_PLATFORM_CRC);
#else
    mavlink_ugv_config_platform_t *packet = (mavlink_ugv_config_platform_t *)msgbuf;
    packet->radio_rueda = radio_rueda;
    packet->batalla = batalla;
    packet->via = via;
    packet->encoder_cpr = encoder_cpr;
    packet->reduccion = reduccion;
    packet->angulo_max = angulo_max;
    packet->angulo_izq = angulo_izq;
    packet->angulo_der = angulo_der;
    packet->bias = bias;
    packet->vel_servo = vel_servo;
    packet->vel_max = vel_max;
    packet->acel_max = acel_max;
    packet->frenado_max = frenado_max;
    packet->vel_crucero = vel_crucero;
    packet->radio_wp = radio_wp;
    packet->lookahead = lookahead;
    packet->declinacion = declinacion;
    packet->fs_datalink = fs_datalink;
    packet->fs_rc = fs_rc;
    packet->vcelda_aviso = vcelda_aviso;
    packet->vcelda_crit = vcelda_crit;
    packet->vcelda_hold = vcelda_hold;
    packet->motor_vnom = motor_vnom;
    packet->largo = largo;
    packet->ancho = ancho;
    packet->alto = alto;
    packet->pwm_min = pwm_min;
    packet->pwm_centro = pwm_centro;
    packet->pwm_max = pwm_max;
    packet->capacidad = capacidad;
    packet->target_system = target_system;
    packet->target_component = target_component;
    packet->result = result;
    packet->celdas = celdas;
    packet->manual_max = manual_max;
    packet->flags = flags;

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UGV_CONFIG_PLATFORM, (const char *)packet, MAVLINK_MSG_ID_UGV_CONFIG_PLATFORM_MIN_LEN, MAVLINK_MSG_ID_UGV_CONFIG_PLATFORM_LEN, MAVLINK_MSG_ID_UGV_CONFIG_PLATFORM_CRC);
#endif
}
#endif

#endif

// MESSAGE UGV_CONFIG_PLATFORM UNPACKING


/**
 * @brief Get field target_system from ugv_config_platform message
 *
 * @return  Destino: ID de sistema (vehículo, o 255 = GCS en el eco).
 */
static inline uint8_t mavlink_msg_ugv_config_platform_get_target_system(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint8_t(msg,  106);
}

/**
 * @brief Get field target_component from ugv_config_platform message
 *
 * @return  Destino: ID de componente.
 */
static inline uint8_t mavlink_msg_ugv_config_platform_get_target_component(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint8_t(msg,  107);
}

/**
 * @brief Get field result from ugv_config_platform message
 *
 * @return  Solo en el eco. La GCS envía 3 (se ignora).
 */
static inline uint8_t mavlink_msg_ugv_config_platform_get_result(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint8_t(msg,  108);
}

/**
 * @brief Get field largo from ugv_config_platform message
 *
 * @return [mm] Largo total (LARGO).
 */
static inline uint16_t mavlink_msg_ugv_config_platform_get_largo(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint16_t(msg,  92);
}

/**
 * @brief Get field ancho from ugv_config_platform message
 *
 * @return [mm] Ancho total (ANCHO).
 */
static inline uint16_t mavlink_msg_ugv_config_platform_get_ancho(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint16_t(msg,  94);
}

/**
 * @brief Get field alto from ugv_config_platform message
 *
 * @return [mm] Alto total (ALTO).
 */
static inline uint16_t mavlink_msg_ugv_config_platform_get_alto(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint16_t(msg,  96);
}

/**
 * @brief Get field radio_rueda from ugv_config_platform message
 *
 * @return [m] Radio de las ruedas de tracción (RADIORUEDA).
 */
static inline float mavlink_msg_ugv_config_platform_get_radio_rueda(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  0);
}

/**
 * @brief Get field batalla from ugv_config_platform message
 *
 * @return [m] Batalla: distancia entre ejes (BATALLA).
 */
static inline float mavlink_msg_ugv_config_platform_get_batalla(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  4);
}

/**
 * @brief Get field via from ugv_config_platform message
 *
 * @return [m] Ancho de vía trasero (VIA).
 */
static inline float mavlink_msg_ugv_config_platform_get_via(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  8);
}

/**
 * @brief Get field encoder_cpr from ugv_config_platform message
 *
 * @return  Pulsos por vuelta del eje del motor, por canal (ENCODERCPR).
 */
static inline uint32_t mavlink_msg_ugv_config_platform_get_encoder_cpr(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint32_t(msg,  12);
}

/**
 * @brief Get field reduccion from ugv_config_platform message
 *
 * @return  Reducción motor:rueda (REDUCCION).
 */
static inline float mavlink_msg_ugv_config_platform_get_reduccion(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  16);
}

/**
 * @brief Get field angulo_max from ugv_config_platform message
 *
 * @return [deg] Ángulo de dirección máximo que puede pedir el guiado (ANGULOMAX).
 */
static inline float mavlink_msg_ugv_config_platform_get_angulo_max(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  20);
}

/**
 * @brief Get field angulo_izq from ugv_config_platform message
 *
 * @return [deg] Ángulo de las ruedas con PWMMIN (ANGIZQ).
 */
static inline float mavlink_msg_ugv_config_platform_get_angulo_izq(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  24);
}

/**
 * @brief Get field angulo_der from ugv_config_platform message
 *
 * @return [deg] Ángulo de las ruedas con PWMMAX (ANGDER).
 */
static inline float mavlink_msg_ugv_config_platform_get_angulo_der(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  28);
}

/**
 * @brief Get field bias from ugv_config_platform message
 *
 * @return [deg] Trim de la dirección (BIAS).
 */
static inline float mavlink_msg_ugv_config_platform_get_bias(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  32);
}

/**
 * @brief Get field vel_servo from ugv_config_platform message
 *
 * @return [deg/s] Velocidad de giro del servo (VELSERVO).
 */
static inline float mavlink_msg_ugv_config_platform_get_vel_servo(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  36);
}

/**
 * @brief Get field pwm_min from ugv_config_platform message
 *
 * @return [us] Pulso del servo a tope izquierdo (PWMMIN).
 */
static inline uint16_t mavlink_msg_ugv_config_platform_get_pwm_min(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint16_t(msg,  98);
}

/**
 * @brief Get field pwm_centro from ugv_config_platform message
 *
 * @return [us] Pulso del servo recto (PWMCENTRO).
 */
static inline uint16_t mavlink_msg_ugv_config_platform_get_pwm_centro(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint16_t(msg,  100);
}

/**
 * @brief Get field pwm_max from ugv_config_platform message
 *
 * @return [us] Pulso del servo a tope derecho (PWMMAX).
 */
static inline uint16_t mavlink_msg_ugv_config_platform_get_pwm_max(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint16_t(msg,  102);
}

/**
 * @brief Get field vel_max from ugv_config_platform message
 *
 * @return [m/s] Velocidad máxima (VELMAX).
 */
static inline float mavlink_msg_ugv_config_platform_get_vel_max(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  40);
}

/**
 * @brief Get field acel_max from ugv_config_platform message
 *
 * @return [m/s/s] Aceleración máxima (ACELMAX).
 */
static inline float mavlink_msg_ugv_config_platform_get_acel_max(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  44);
}

/**
 * @brief Get field frenado_max from ugv_config_platform message
 *
 * @return [m/s/s] Frenado máximo (FRENADOMAX).
 */
static inline float mavlink_msg_ugv_config_platform_get_frenado_max(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  48);
}

/**
 * @brief Get field vel_crucero from ugv_config_platform message
 *
 * @return [m/s] Velocidad de crucero en AUTO (VELCRUCERO).
 */
static inline float mavlink_msg_ugv_config_platform_get_vel_crucero(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  52);
}

/**
 * @brief Get field radio_wp from ugv_config_platform message
 *
 * @return [m] Radio de llegada al waypoint (RADIOWP).
 */
static inline float mavlink_msg_ugv_config_platform_get_radio_wp(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  56);
}

/**
 * @brief Get field lookahead from ugv_config_platform message
 *
 * @return [m] Distancia de anticipación del guiado (LOOKAHEAD).
 */
static inline float mavlink_msg_ugv_config_platform_get_lookahead(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  60);
}

/**
 * @brief Get field declinacion from ugv_config_platform message
 *
 * @return [deg] Declinación magnética (DECLINACION).
 */
static inline float mavlink_msg_ugv_config_platform_get_declinacion(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  64);
}

/**
 * @brief Get field fs_datalink from ugv_config_platform message
 *
 * @return [s] Sin datalink → HOLD tras (FSDATALINK).
 */
static inline float mavlink_msg_ugv_config_platform_get_fs_datalink(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  68);
}

/**
 * @brief Get field fs_rc from ugv_config_platform message
 *
 * @return [s] Sin radio → acción tras (FSRC).
 */
static inline float mavlink_msg_ugv_config_platform_get_fs_rc(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  72);
}

/**
 * @brief Get field celdas from ugv_config_platform message
 *
 * @return  Celdas de la batería: 0 = detectar al arrancar, 3 o 6 (CELDAS).
 */
static inline uint8_t mavlink_msg_ugv_config_platform_get_celdas(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint8_t(msg,  109);
}

/**
 * @brief Get field capacidad from ugv_config_platform message
 *
 * @return [mAh] Capacidad de la batería (CAPACIDAD).
 */
static inline uint16_t mavlink_msg_ugv_config_platform_get_capacidad(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint16_t(msg,  104);
}

/**
 * @brief Get field vcelda_aviso from ugv_config_platform message
 *
 * @return [V] Aviso de batería, por celda (VCELDAAVISO).
 */
static inline float mavlink_msg_ugv_config_platform_get_vcelda_aviso(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  76);
}

/**
 * @brief Get field vcelda_crit from ugv_config_platform message
 *
 * @return [V] Batería crítica → volver a Home, por celda (VCELDACRIT).
 */
static inline float mavlink_msg_ugv_config_platform_get_vcelda_crit(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  80);
}

/**
 * @brief Get field vcelda_hold from ugv_config_platform message
 *
 * @return [V] Protección → HOLD, por celda (VCELDAHOLD).
 */
static inline float mavlink_msg_ugv_config_platform_get_vcelda_hold(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  84);
}

/**
 * @brief Get field motor_vnom from ugv_config_platform message
 *
 * @return [V] Voltaje nominal de los motores, compensación de voltaje (MOTORVNOM).
 */
static inline float mavlink_msg_ugv_config_platform_get_motor_vnom(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  88);
}

/**
 * @brief Get field manual_max from ugv_config_platform message
 *
 * @return [%] PWM máximo en MANUAL directo (MANUALMAX).
 */
static inline uint8_t mavlink_msg_ugv_config_platform_get_manual_max(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint8_t(msg,  110);
}

/**
 * @brief Get field flags from ugv_config_platform message
 *
 * @return  Inversiones, diferencial y MANUAL con PID.
 */
static inline uint8_t mavlink_msg_ugv_config_platform_get_flags(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint8_t(msg,  111);
}

/**
 * @brief Decode a ugv_config_platform message into a struct
 *
 * @param msg The message to decode
 * @param ugv_config_platform C-struct to decode the message contents into
 */
static inline void mavlink_msg_ugv_config_platform_decode(const mavlink_message_t* msg, mavlink_ugv_config_platform_t* ugv_config_platform)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    ugv_config_platform->radio_rueda = mavlink_msg_ugv_config_platform_get_radio_rueda(msg);
    ugv_config_platform->batalla = mavlink_msg_ugv_config_platform_get_batalla(msg);
    ugv_config_platform->via = mavlink_msg_ugv_config_platform_get_via(msg);
    ugv_config_platform->encoder_cpr = mavlink_msg_ugv_config_platform_get_encoder_cpr(msg);
    ugv_config_platform->reduccion = mavlink_msg_ugv_config_platform_get_reduccion(msg);
    ugv_config_platform->angulo_max = mavlink_msg_ugv_config_platform_get_angulo_max(msg);
    ugv_config_platform->angulo_izq = mavlink_msg_ugv_config_platform_get_angulo_izq(msg);
    ugv_config_platform->angulo_der = mavlink_msg_ugv_config_platform_get_angulo_der(msg);
    ugv_config_platform->bias = mavlink_msg_ugv_config_platform_get_bias(msg);
    ugv_config_platform->vel_servo = mavlink_msg_ugv_config_platform_get_vel_servo(msg);
    ugv_config_platform->vel_max = mavlink_msg_ugv_config_platform_get_vel_max(msg);
    ugv_config_platform->acel_max = mavlink_msg_ugv_config_platform_get_acel_max(msg);
    ugv_config_platform->frenado_max = mavlink_msg_ugv_config_platform_get_frenado_max(msg);
    ugv_config_platform->vel_crucero = mavlink_msg_ugv_config_platform_get_vel_crucero(msg);
    ugv_config_platform->radio_wp = mavlink_msg_ugv_config_platform_get_radio_wp(msg);
    ugv_config_platform->lookahead = mavlink_msg_ugv_config_platform_get_lookahead(msg);
    ugv_config_platform->declinacion = mavlink_msg_ugv_config_platform_get_declinacion(msg);
    ugv_config_platform->fs_datalink = mavlink_msg_ugv_config_platform_get_fs_datalink(msg);
    ugv_config_platform->fs_rc = mavlink_msg_ugv_config_platform_get_fs_rc(msg);
    ugv_config_platform->vcelda_aviso = mavlink_msg_ugv_config_platform_get_vcelda_aviso(msg);
    ugv_config_platform->vcelda_crit = mavlink_msg_ugv_config_platform_get_vcelda_crit(msg);
    ugv_config_platform->vcelda_hold = mavlink_msg_ugv_config_platform_get_vcelda_hold(msg);
    ugv_config_platform->motor_vnom = mavlink_msg_ugv_config_platform_get_motor_vnom(msg);
    ugv_config_platform->largo = mavlink_msg_ugv_config_platform_get_largo(msg);
    ugv_config_platform->ancho = mavlink_msg_ugv_config_platform_get_ancho(msg);
    ugv_config_platform->alto = mavlink_msg_ugv_config_platform_get_alto(msg);
    ugv_config_platform->pwm_min = mavlink_msg_ugv_config_platform_get_pwm_min(msg);
    ugv_config_platform->pwm_centro = mavlink_msg_ugv_config_platform_get_pwm_centro(msg);
    ugv_config_platform->pwm_max = mavlink_msg_ugv_config_platform_get_pwm_max(msg);
    ugv_config_platform->capacidad = mavlink_msg_ugv_config_platform_get_capacidad(msg);
    ugv_config_platform->target_system = mavlink_msg_ugv_config_platform_get_target_system(msg);
    ugv_config_platform->target_component = mavlink_msg_ugv_config_platform_get_target_component(msg);
    ugv_config_platform->result = mavlink_msg_ugv_config_platform_get_result(msg);
    ugv_config_platform->celdas = mavlink_msg_ugv_config_platform_get_celdas(msg);
    ugv_config_platform->manual_max = mavlink_msg_ugv_config_platform_get_manual_max(msg);
    ugv_config_platform->flags = mavlink_msg_ugv_config_platform_get_flags(msg);
#else
        uint8_t len = msg->len < MAVLINK_MSG_ID_UGV_CONFIG_PLATFORM_LEN? msg->len : MAVLINK_MSG_ID_UGV_CONFIG_PLATFORM_LEN;
        memset(ugv_config_platform, 0, MAVLINK_MSG_ID_UGV_CONFIG_PLATFORM_LEN);
    memcpy(ugv_config_platform, _MAV_PAYLOAD(msg), len);
#endif
}
