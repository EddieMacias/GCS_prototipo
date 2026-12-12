#pragma once
// MESSAGE UGV_CONTROL_STATUS PACKING

#include <stdint.h>

#define MAVLINK_MSG_ID_UGV_CONTROL_STATUS 42500


typedef struct __mavlink_ugv_control_status_t {
 uint32_t time_boot_ms; /*< [ms] Tiempo desde el arranque.*/
 uint32_t ticks; /*<  Contador de ticks de la PL a 100 Hz (suma 1 cada 10 ms desde el arranque), capturado al armar este mensaje.*/
 uint32_t subticks; /*<  Valor del divisor de reloj dentro del tick actual (resolución 1/clk_hz), capturado junto con ticks.*/
 float v_ref; /*< [m/s] Velocidad lineal de referencia.*/
 float kappa_ref; /*<  Curvatura de referencia [1/m].*/
 float delta_ref; /*< [deg] Ángulo de dirección de referencia.*/
 float wl_ref; /*< [rad/s] Rueda izquierda: velocidad de referencia.*/
 float wr_ref; /*< [rad/s] Rueda derecha: velocidad de referencia.*/
 float wl; /*< [rad/s] Rueda izquierda: velocidad medida.*/
 float wr; /*< [rad/s] Rueda derecha: velocidad medida.*/
 int16_t u_l; /*< [d%] Salida del PID izquierdo.*/
 int16_t u_r; /*< [d%] Salida del PID derecho.*/
 uint16_t servo_pwm; /*< [us] PWM enviado al servo de dirección.*/
} mavlink_ugv_control_status_t;

#define MAVLINK_MSG_ID_UGV_CONTROL_STATUS_LEN 46
#define MAVLINK_MSG_ID_UGV_CONTROL_STATUS_MIN_LEN 46
#define MAVLINK_MSG_ID_42500_LEN 46
#define MAVLINK_MSG_ID_42500_MIN_LEN 46

#define MAVLINK_MSG_ID_UGV_CONTROL_STATUS_CRC 179
#define MAVLINK_MSG_ID_42500_CRC 179



#if MAVLINK_COMMAND_24BIT
#define MAVLINK_MESSAGE_INFO_UGV_CONTROL_STATUS { \
    42500, \
    "UGV_CONTROL_STATUS", \
    13, \
    {  { "time_boot_ms", NULL, MAVLINK_TYPE_UINT32_T, 0, 0, offsetof(mavlink_ugv_control_status_t, time_boot_ms) }, \
         { "ticks", NULL, MAVLINK_TYPE_UINT32_T, 0, 4, offsetof(mavlink_ugv_control_status_t, ticks) }, \
         { "subticks", NULL, MAVLINK_TYPE_UINT32_T, 0, 8, offsetof(mavlink_ugv_control_status_t, subticks) }, \
         { "v_ref", NULL, MAVLINK_TYPE_FLOAT, 0, 12, offsetof(mavlink_ugv_control_status_t, v_ref) }, \
         { "kappa_ref", NULL, MAVLINK_TYPE_FLOAT, 0, 16, offsetof(mavlink_ugv_control_status_t, kappa_ref) }, \
         { "delta_ref", NULL, MAVLINK_TYPE_FLOAT, 0, 20, offsetof(mavlink_ugv_control_status_t, delta_ref) }, \
         { "wl_ref", NULL, MAVLINK_TYPE_FLOAT, 0, 24, offsetof(mavlink_ugv_control_status_t, wl_ref) }, \
         { "wr_ref", NULL, MAVLINK_TYPE_FLOAT, 0, 28, offsetof(mavlink_ugv_control_status_t, wr_ref) }, \
         { "wl", NULL, MAVLINK_TYPE_FLOAT, 0, 32, offsetof(mavlink_ugv_control_status_t, wl) }, \
         { "wr", NULL, MAVLINK_TYPE_FLOAT, 0, 36, offsetof(mavlink_ugv_control_status_t, wr) }, \
         { "u_l", NULL, MAVLINK_TYPE_INT16_T, 0, 40, offsetof(mavlink_ugv_control_status_t, u_l) }, \
         { "u_r", NULL, MAVLINK_TYPE_INT16_T, 0, 42, offsetof(mavlink_ugv_control_status_t, u_r) }, \
         { "servo_pwm", NULL, MAVLINK_TYPE_UINT16_T, 0, 44, offsetof(mavlink_ugv_control_status_t, servo_pwm) }, \
         } \
}
#else
#define MAVLINK_MESSAGE_INFO_UGV_CONTROL_STATUS { \
    "UGV_CONTROL_STATUS", \
    13, \
    {  { "time_boot_ms", NULL, MAVLINK_TYPE_UINT32_T, 0, 0, offsetof(mavlink_ugv_control_status_t, time_boot_ms) }, \
         { "ticks", NULL, MAVLINK_TYPE_UINT32_T, 0, 4, offsetof(mavlink_ugv_control_status_t, ticks) }, \
         { "subticks", NULL, MAVLINK_TYPE_UINT32_T, 0, 8, offsetof(mavlink_ugv_control_status_t, subticks) }, \
         { "v_ref", NULL, MAVLINK_TYPE_FLOAT, 0, 12, offsetof(mavlink_ugv_control_status_t, v_ref) }, \
         { "kappa_ref", NULL, MAVLINK_TYPE_FLOAT, 0, 16, offsetof(mavlink_ugv_control_status_t, kappa_ref) }, \
         { "delta_ref", NULL, MAVLINK_TYPE_FLOAT, 0, 20, offsetof(mavlink_ugv_control_status_t, delta_ref) }, \
         { "wl_ref", NULL, MAVLINK_TYPE_FLOAT, 0, 24, offsetof(mavlink_ugv_control_status_t, wl_ref) }, \
         { "wr_ref", NULL, MAVLINK_TYPE_FLOAT, 0, 28, offsetof(mavlink_ugv_control_status_t, wr_ref) }, \
         { "wl", NULL, MAVLINK_TYPE_FLOAT, 0, 32, offsetof(mavlink_ugv_control_status_t, wl) }, \
         { "wr", NULL, MAVLINK_TYPE_FLOAT, 0, 36, offsetof(mavlink_ugv_control_status_t, wr) }, \
         { "u_l", NULL, MAVLINK_TYPE_INT16_T, 0, 40, offsetof(mavlink_ugv_control_status_t, u_l) }, \
         { "u_r", NULL, MAVLINK_TYPE_INT16_T, 0, 42, offsetof(mavlink_ugv_control_status_t, u_r) }, \
         { "servo_pwm", NULL, MAVLINK_TYPE_UINT16_T, 0, 44, offsetof(mavlink_ugv_control_status_t, servo_pwm) }, \
         } \
}
#endif

/**
 * @brief Pack a ugv_control_status message
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param msg The MAVLink message to compress the data into
 *
 * @param time_boot_ms [ms] Tiempo desde el arranque.
 * @param ticks  Contador de ticks de la PL a 100 Hz (suma 1 cada 10 ms desde el arranque), capturado al armar este mensaje.
 * @param subticks  Valor del divisor de reloj dentro del tick actual (resolución 1/clk_hz), capturado junto con ticks.
 * @param v_ref [m/s] Velocidad lineal de referencia.
 * @param kappa_ref  Curvatura de referencia [1/m].
 * @param delta_ref [deg] Ángulo de dirección de referencia.
 * @param wl_ref [rad/s] Rueda izquierda: velocidad de referencia.
 * @param wr_ref [rad/s] Rueda derecha: velocidad de referencia.
 * @param wl [rad/s] Rueda izquierda: velocidad medida.
 * @param wr [rad/s] Rueda derecha: velocidad medida.
 * @param u_l [d%] Salida del PID izquierdo.
 * @param u_r [d%] Salida del PID derecho.
 * @param servo_pwm [us] PWM enviado al servo de dirección.
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_ugv_control_status_pack(uint8_t system_id, uint8_t component_id, mavlink_message_t* msg,
                               uint32_t time_boot_ms, uint32_t ticks, uint32_t subticks, float v_ref, float kappa_ref, float delta_ref, float wl_ref, float wr_ref, float wl, float wr, int16_t u_l, int16_t u_r, uint16_t servo_pwm)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_UGV_CONTROL_STATUS_LEN];
    _mav_put_uint32_t(buf, 0, time_boot_ms);
    _mav_put_uint32_t(buf, 4, ticks);
    _mav_put_uint32_t(buf, 8, subticks);
    _mav_put_float(buf, 12, v_ref);
    _mav_put_float(buf, 16, kappa_ref);
    _mav_put_float(buf, 20, delta_ref);
    _mav_put_float(buf, 24, wl_ref);
    _mav_put_float(buf, 28, wr_ref);
    _mav_put_float(buf, 32, wl);
    _mav_put_float(buf, 36, wr);
    _mav_put_int16_t(buf, 40, u_l);
    _mav_put_int16_t(buf, 42, u_r);
    _mav_put_uint16_t(buf, 44, servo_pwm);

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_UGV_CONTROL_STATUS_LEN);
#else
    mavlink_ugv_control_status_t packet;
    packet.time_boot_ms = time_boot_ms;
    packet.ticks = ticks;
    packet.subticks = subticks;
    packet.v_ref = v_ref;
    packet.kappa_ref = kappa_ref;
    packet.delta_ref = delta_ref;
    packet.wl_ref = wl_ref;
    packet.wr_ref = wr_ref;
    packet.wl = wl;
    packet.wr = wr;
    packet.u_l = u_l;
    packet.u_r = u_r;
    packet.servo_pwm = servo_pwm;

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_UGV_CONTROL_STATUS_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_UGV_CONTROL_STATUS;
    return mavlink_finalize_message(msg, system_id, component_id, MAVLINK_MSG_ID_UGV_CONTROL_STATUS_MIN_LEN, MAVLINK_MSG_ID_UGV_CONTROL_STATUS_LEN, MAVLINK_MSG_ID_UGV_CONTROL_STATUS_CRC);
}

/**
 * @brief Pack a ugv_control_status message
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param status MAVLink status structure
 * @param msg The MAVLink message to compress the data into
 *
 * @param time_boot_ms [ms] Tiempo desde el arranque.
 * @param ticks  Contador de ticks de la PL a 100 Hz (suma 1 cada 10 ms desde el arranque), capturado al armar este mensaje.
 * @param subticks  Valor del divisor de reloj dentro del tick actual (resolución 1/clk_hz), capturado junto con ticks.
 * @param v_ref [m/s] Velocidad lineal de referencia.
 * @param kappa_ref  Curvatura de referencia [1/m].
 * @param delta_ref [deg] Ángulo de dirección de referencia.
 * @param wl_ref [rad/s] Rueda izquierda: velocidad de referencia.
 * @param wr_ref [rad/s] Rueda derecha: velocidad de referencia.
 * @param wl [rad/s] Rueda izquierda: velocidad medida.
 * @param wr [rad/s] Rueda derecha: velocidad medida.
 * @param u_l [d%] Salida del PID izquierdo.
 * @param u_r [d%] Salida del PID derecho.
 * @param servo_pwm [us] PWM enviado al servo de dirección.
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_ugv_control_status_pack_status(uint8_t system_id, uint8_t component_id, mavlink_status_t *_status, mavlink_message_t* msg,
                               uint32_t time_boot_ms, uint32_t ticks, uint32_t subticks, float v_ref, float kappa_ref, float delta_ref, float wl_ref, float wr_ref, float wl, float wr, int16_t u_l, int16_t u_r, uint16_t servo_pwm)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_UGV_CONTROL_STATUS_LEN];
    _mav_put_uint32_t(buf, 0, time_boot_ms);
    _mav_put_uint32_t(buf, 4, ticks);
    _mav_put_uint32_t(buf, 8, subticks);
    _mav_put_float(buf, 12, v_ref);
    _mav_put_float(buf, 16, kappa_ref);
    _mav_put_float(buf, 20, delta_ref);
    _mav_put_float(buf, 24, wl_ref);
    _mav_put_float(buf, 28, wr_ref);
    _mav_put_float(buf, 32, wl);
    _mav_put_float(buf, 36, wr);
    _mav_put_int16_t(buf, 40, u_l);
    _mav_put_int16_t(buf, 42, u_r);
    _mav_put_uint16_t(buf, 44, servo_pwm);

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_UGV_CONTROL_STATUS_LEN);
#else
    mavlink_ugv_control_status_t packet;
    packet.time_boot_ms = time_boot_ms;
    packet.ticks = ticks;
    packet.subticks = subticks;
    packet.v_ref = v_ref;
    packet.kappa_ref = kappa_ref;
    packet.delta_ref = delta_ref;
    packet.wl_ref = wl_ref;
    packet.wr_ref = wr_ref;
    packet.wl = wl;
    packet.wr = wr;
    packet.u_l = u_l;
    packet.u_r = u_r;
    packet.servo_pwm = servo_pwm;

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_UGV_CONTROL_STATUS_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_UGV_CONTROL_STATUS;
#if MAVLINK_CRC_EXTRA
    return mavlink_finalize_message_buffer(msg, system_id, component_id, _status, MAVLINK_MSG_ID_UGV_CONTROL_STATUS_MIN_LEN, MAVLINK_MSG_ID_UGV_CONTROL_STATUS_LEN, MAVLINK_MSG_ID_UGV_CONTROL_STATUS_CRC);
#else
    return mavlink_finalize_message_buffer(msg, system_id, component_id, _status, MAVLINK_MSG_ID_UGV_CONTROL_STATUS_MIN_LEN, MAVLINK_MSG_ID_UGV_CONTROL_STATUS_LEN);
#endif
}

/**
 * @brief Pack a ugv_control_status message on a channel
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param chan The MAVLink channel this message will be sent over
 * @param msg The MAVLink message to compress the data into
 * @param time_boot_ms [ms] Tiempo desde el arranque.
 * @param ticks  Contador de ticks de la PL a 100 Hz (suma 1 cada 10 ms desde el arranque), capturado al armar este mensaje.
 * @param subticks  Valor del divisor de reloj dentro del tick actual (resolución 1/clk_hz), capturado junto con ticks.
 * @param v_ref [m/s] Velocidad lineal de referencia.
 * @param kappa_ref  Curvatura de referencia [1/m].
 * @param delta_ref [deg] Ángulo de dirección de referencia.
 * @param wl_ref [rad/s] Rueda izquierda: velocidad de referencia.
 * @param wr_ref [rad/s] Rueda derecha: velocidad de referencia.
 * @param wl [rad/s] Rueda izquierda: velocidad medida.
 * @param wr [rad/s] Rueda derecha: velocidad medida.
 * @param u_l [d%] Salida del PID izquierdo.
 * @param u_r [d%] Salida del PID derecho.
 * @param servo_pwm [us] PWM enviado al servo de dirección.
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_ugv_control_status_pack_chan(uint8_t system_id, uint8_t component_id, uint8_t chan,
                               mavlink_message_t* msg,
                                   uint32_t time_boot_ms,uint32_t ticks,uint32_t subticks,float v_ref,float kappa_ref,float delta_ref,float wl_ref,float wr_ref,float wl,float wr,int16_t u_l,int16_t u_r,uint16_t servo_pwm)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_UGV_CONTROL_STATUS_LEN];
    _mav_put_uint32_t(buf, 0, time_boot_ms);
    _mav_put_uint32_t(buf, 4, ticks);
    _mav_put_uint32_t(buf, 8, subticks);
    _mav_put_float(buf, 12, v_ref);
    _mav_put_float(buf, 16, kappa_ref);
    _mav_put_float(buf, 20, delta_ref);
    _mav_put_float(buf, 24, wl_ref);
    _mav_put_float(buf, 28, wr_ref);
    _mav_put_float(buf, 32, wl);
    _mav_put_float(buf, 36, wr);
    _mav_put_int16_t(buf, 40, u_l);
    _mav_put_int16_t(buf, 42, u_r);
    _mav_put_uint16_t(buf, 44, servo_pwm);

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_UGV_CONTROL_STATUS_LEN);
#else
    mavlink_ugv_control_status_t packet;
    packet.time_boot_ms = time_boot_ms;
    packet.ticks = ticks;
    packet.subticks = subticks;
    packet.v_ref = v_ref;
    packet.kappa_ref = kappa_ref;
    packet.delta_ref = delta_ref;
    packet.wl_ref = wl_ref;
    packet.wr_ref = wr_ref;
    packet.wl = wl;
    packet.wr = wr;
    packet.u_l = u_l;
    packet.u_r = u_r;
    packet.servo_pwm = servo_pwm;

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_UGV_CONTROL_STATUS_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_UGV_CONTROL_STATUS;
    return mavlink_finalize_message_chan(msg, system_id, component_id, chan, MAVLINK_MSG_ID_UGV_CONTROL_STATUS_MIN_LEN, MAVLINK_MSG_ID_UGV_CONTROL_STATUS_LEN, MAVLINK_MSG_ID_UGV_CONTROL_STATUS_CRC);
}

/**
 * @brief Encode a ugv_control_status struct
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param msg The MAVLink message to compress the data into
 * @param ugv_control_status C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_ugv_control_status_encode(uint8_t system_id, uint8_t component_id, mavlink_message_t* msg, const mavlink_ugv_control_status_t* ugv_control_status)
{
    return mavlink_msg_ugv_control_status_pack(system_id, component_id, msg, ugv_control_status->time_boot_ms, ugv_control_status->ticks, ugv_control_status->subticks, ugv_control_status->v_ref, ugv_control_status->kappa_ref, ugv_control_status->delta_ref, ugv_control_status->wl_ref, ugv_control_status->wr_ref, ugv_control_status->wl, ugv_control_status->wr, ugv_control_status->u_l, ugv_control_status->u_r, ugv_control_status->servo_pwm);
}

/**
 * @brief Encode a ugv_control_status struct on a channel
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param chan The MAVLink channel this message will be sent over
 * @param msg The MAVLink message to compress the data into
 * @param ugv_control_status C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_ugv_control_status_encode_chan(uint8_t system_id, uint8_t component_id, uint8_t chan, mavlink_message_t* msg, const mavlink_ugv_control_status_t* ugv_control_status)
{
    return mavlink_msg_ugv_control_status_pack_chan(system_id, component_id, chan, msg, ugv_control_status->time_boot_ms, ugv_control_status->ticks, ugv_control_status->subticks, ugv_control_status->v_ref, ugv_control_status->kappa_ref, ugv_control_status->delta_ref, ugv_control_status->wl_ref, ugv_control_status->wr_ref, ugv_control_status->wl, ugv_control_status->wr, ugv_control_status->u_l, ugv_control_status->u_r, ugv_control_status->servo_pwm);
}

/**
 * @brief Encode a ugv_control_status struct with provided status structure
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param status MAVLink status structure
 * @param msg The MAVLink message to compress the data into
 * @param ugv_control_status C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_ugv_control_status_encode_status(uint8_t system_id, uint8_t component_id, mavlink_status_t* _status, mavlink_message_t* msg, const mavlink_ugv_control_status_t* ugv_control_status)
{
    return mavlink_msg_ugv_control_status_pack_status(system_id, component_id, _status, msg,  ugv_control_status->time_boot_ms, ugv_control_status->ticks, ugv_control_status->subticks, ugv_control_status->v_ref, ugv_control_status->kappa_ref, ugv_control_status->delta_ref, ugv_control_status->wl_ref, ugv_control_status->wr_ref, ugv_control_status->wl, ugv_control_status->wr, ugv_control_status->u_l, ugv_control_status->u_r, ugv_control_status->servo_pwm);
}

/**
 * @brief Send a ugv_control_status message
 * @param chan MAVLink channel to send the message
 *
 * @param time_boot_ms [ms] Tiempo desde el arranque.
 * @param ticks  Contador de ticks de la PL a 100 Hz (suma 1 cada 10 ms desde el arranque), capturado al armar este mensaje.
 * @param subticks  Valor del divisor de reloj dentro del tick actual (resolución 1/clk_hz), capturado junto con ticks.
 * @param v_ref [m/s] Velocidad lineal de referencia.
 * @param kappa_ref  Curvatura de referencia [1/m].
 * @param delta_ref [deg] Ángulo de dirección de referencia.
 * @param wl_ref [rad/s] Rueda izquierda: velocidad de referencia.
 * @param wr_ref [rad/s] Rueda derecha: velocidad de referencia.
 * @param wl [rad/s] Rueda izquierda: velocidad medida.
 * @param wr [rad/s] Rueda derecha: velocidad medida.
 * @param u_l [d%] Salida del PID izquierdo.
 * @param u_r [d%] Salida del PID derecho.
 * @param servo_pwm [us] PWM enviado al servo de dirección.
 */
#ifdef MAVLINK_USE_CONVENIENCE_FUNCTIONS

static inline void mavlink_msg_ugv_control_status_send(mavlink_channel_t chan, uint32_t time_boot_ms, uint32_t ticks, uint32_t subticks, float v_ref, float kappa_ref, float delta_ref, float wl_ref, float wr_ref, float wl, float wr, int16_t u_l, int16_t u_r, uint16_t servo_pwm)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_UGV_CONTROL_STATUS_LEN];
    _mav_put_uint32_t(buf, 0, time_boot_ms);
    _mav_put_uint32_t(buf, 4, ticks);
    _mav_put_uint32_t(buf, 8, subticks);
    _mav_put_float(buf, 12, v_ref);
    _mav_put_float(buf, 16, kappa_ref);
    _mav_put_float(buf, 20, delta_ref);
    _mav_put_float(buf, 24, wl_ref);
    _mav_put_float(buf, 28, wr_ref);
    _mav_put_float(buf, 32, wl);
    _mav_put_float(buf, 36, wr);
    _mav_put_int16_t(buf, 40, u_l);
    _mav_put_int16_t(buf, 42, u_r);
    _mav_put_uint16_t(buf, 44, servo_pwm);

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UGV_CONTROL_STATUS, buf, MAVLINK_MSG_ID_UGV_CONTROL_STATUS_MIN_LEN, MAVLINK_MSG_ID_UGV_CONTROL_STATUS_LEN, MAVLINK_MSG_ID_UGV_CONTROL_STATUS_CRC);
#else
    mavlink_ugv_control_status_t packet;
    packet.time_boot_ms = time_boot_ms;
    packet.ticks = ticks;
    packet.subticks = subticks;
    packet.v_ref = v_ref;
    packet.kappa_ref = kappa_ref;
    packet.delta_ref = delta_ref;
    packet.wl_ref = wl_ref;
    packet.wr_ref = wr_ref;
    packet.wl = wl;
    packet.wr = wr;
    packet.u_l = u_l;
    packet.u_r = u_r;
    packet.servo_pwm = servo_pwm;

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UGV_CONTROL_STATUS, (const char *)&packet, MAVLINK_MSG_ID_UGV_CONTROL_STATUS_MIN_LEN, MAVLINK_MSG_ID_UGV_CONTROL_STATUS_LEN, MAVLINK_MSG_ID_UGV_CONTROL_STATUS_CRC);
#endif
}

/**
 * @brief Send a ugv_control_status message
 * @param chan MAVLink channel to send the message
 * @param struct The MAVLink struct to serialize
 */
static inline void mavlink_msg_ugv_control_status_send_struct(mavlink_channel_t chan, const mavlink_ugv_control_status_t* ugv_control_status)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    mavlink_msg_ugv_control_status_send(chan, ugv_control_status->time_boot_ms, ugv_control_status->ticks, ugv_control_status->subticks, ugv_control_status->v_ref, ugv_control_status->kappa_ref, ugv_control_status->delta_ref, ugv_control_status->wl_ref, ugv_control_status->wr_ref, ugv_control_status->wl, ugv_control_status->wr, ugv_control_status->u_l, ugv_control_status->u_r, ugv_control_status->servo_pwm);
#else
    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UGV_CONTROL_STATUS, (const char *)ugv_control_status, MAVLINK_MSG_ID_UGV_CONTROL_STATUS_MIN_LEN, MAVLINK_MSG_ID_UGV_CONTROL_STATUS_LEN, MAVLINK_MSG_ID_UGV_CONTROL_STATUS_CRC);
#endif
}

#if MAVLINK_MSG_ID_UGV_CONTROL_STATUS_LEN <= MAVLINK_MAX_PAYLOAD_LEN
/*
  This variant of _send() can be used to save stack space by reusing
  memory from the receive buffer.  The caller provides a
  mavlink_message_t which is the size of a full mavlink message. This
  is usually the receive buffer for the channel, and allows a reply to an
  incoming message with minimum stack space usage.
 */
static inline void mavlink_msg_ugv_control_status_send_buf(mavlink_message_t *msgbuf, mavlink_channel_t chan,  uint32_t time_boot_ms, uint32_t ticks, uint32_t subticks, float v_ref, float kappa_ref, float delta_ref, float wl_ref, float wr_ref, float wl, float wr, int16_t u_l, int16_t u_r, uint16_t servo_pwm)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char *buf = (char *)msgbuf;
    _mav_put_uint32_t(buf, 0, time_boot_ms);
    _mav_put_uint32_t(buf, 4, ticks);
    _mav_put_uint32_t(buf, 8, subticks);
    _mav_put_float(buf, 12, v_ref);
    _mav_put_float(buf, 16, kappa_ref);
    _mav_put_float(buf, 20, delta_ref);
    _mav_put_float(buf, 24, wl_ref);
    _mav_put_float(buf, 28, wr_ref);
    _mav_put_float(buf, 32, wl);
    _mav_put_float(buf, 36, wr);
    _mav_put_int16_t(buf, 40, u_l);
    _mav_put_int16_t(buf, 42, u_r);
    _mav_put_uint16_t(buf, 44, servo_pwm);

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UGV_CONTROL_STATUS, buf, MAVLINK_MSG_ID_UGV_CONTROL_STATUS_MIN_LEN, MAVLINK_MSG_ID_UGV_CONTROL_STATUS_LEN, MAVLINK_MSG_ID_UGV_CONTROL_STATUS_CRC);
#else
    mavlink_ugv_control_status_t *packet = (mavlink_ugv_control_status_t *)msgbuf;
    packet->time_boot_ms = time_boot_ms;
    packet->ticks = ticks;
    packet->subticks = subticks;
    packet->v_ref = v_ref;
    packet->kappa_ref = kappa_ref;
    packet->delta_ref = delta_ref;
    packet->wl_ref = wl_ref;
    packet->wr_ref = wr_ref;
    packet->wl = wl;
    packet->wr = wr;
    packet->u_l = u_l;
    packet->u_r = u_r;
    packet->servo_pwm = servo_pwm;

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UGV_CONTROL_STATUS, (const char *)packet, MAVLINK_MSG_ID_UGV_CONTROL_STATUS_MIN_LEN, MAVLINK_MSG_ID_UGV_CONTROL_STATUS_LEN, MAVLINK_MSG_ID_UGV_CONTROL_STATUS_CRC);
#endif
}
#endif

#endif

// MESSAGE UGV_CONTROL_STATUS UNPACKING


/**
 * @brief Get field time_boot_ms from ugv_control_status message
 *
 * @return [ms] Tiempo desde el arranque.
 */
static inline uint32_t mavlink_msg_ugv_control_status_get_time_boot_ms(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint32_t(msg,  0);
}

/**
 * @brief Get field ticks from ugv_control_status message
 *
 * @return  Contador de ticks de la PL a 100 Hz (suma 1 cada 10 ms desde el arranque), capturado al armar este mensaje.
 */
static inline uint32_t mavlink_msg_ugv_control_status_get_ticks(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint32_t(msg,  4);
}

/**
 * @brief Get field subticks from ugv_control_status message
 *
 * @return  Valor del divisor de reloj dentro del tick actual (resolución 1/clk_hz), capturado junto con ticks.
 */
static inline uint32_t mavlink_msg_ugv_control_status_get_subticks(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint32_t(msg,  8);
}

/**
 * @brief Get field v_ref from ugv_control_status message
 *
 * @return [m/s] Velocidad lineal de referencia.
 */
static inline float mavlink_msg_ugv_control_status_get_v_ref(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  12);
}

/**
 * @brief Get field kappa_ref from ugv_control_status message
 *
 * @return  Curvatura de referencia [1/m].
 */
static inline float mavlink_msg_ugv_control_status_get_kappa_ref(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  16);
}

/**
 * @brief Get field delta_ref from ugv_control_status message
 *
 * @return [deg] Ángulo de dirección de referencia.
 */
static inline float mavlink_msg_ugv_control_status_get_delta_ref(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  20);
}

/**
 * @brief Get field wl_ref from ugv_control_status message
 *
 * @return [rad/s] Rueda izquierda: velocidad de referencia.
 */
static inline float mavlink_msg_ugv_control_status_get_wl_ref(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  24);
}

/**
 * @brief Get field wr_ref from ugv_control_status message
 *
 * @return [rad/s] Rueda derecha: velocidad de referencia.
 */
static inline float mavlink_msg_ugv_control_status_get_wr_ref(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  28);
}

/**
 * @brief Get field wl from ugv_control_status message
 *
 * @return [rad/s] Rueda izquierda: velocidad medida.
 */
static inline float mavlink_msg_ugv_control_status_get_wl(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  32);
}

/**
 * @brief Get field wr from ugv_control_status message
 *
 * @return [rad/s] Rueda derecha: velocidad medida.
 */
static inline float mavlink_msg_ugv_control_status_get_wr(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  36);
}

/**
 * @brief Get field u_l from ugv_control_status message
 *
 * @return [d%] Salida del PID izquierdo.
 */
static inline int16_t mavlink_msg_ugv_control_status_get_u_l(const mavlink_message_t* msg)
{
    return _MAV_RETURN_int16_t(msg,  40);
}

/**
 * @brief Get field u_r from ugv_control_status message
 *
 * @return [d%] Salida del PID derecho.
 */
static inline int16_t mavlink_msg_ugv_control_status_get_u_r(const mavlink_message_t* msg)
{
    return _MAV_RETURN_int16_t(msg,  42);
}

/**
 * @brief Get field servo_pwm from ugv_control_status message
 *
 * @return [us] PWM enviado al servo de dirección.
 */
static inline uint16_t mavlink_msg_ugv_control_status_get_servo_pwm(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint16_t(msg,  44);
}

/**
 * @brief Decode a ugv_control_status message into a struct
 *
 * @param msg The message to decode
 * @param ugv_control_status C-struct to decode the message contents into
 */
static inline void mavlink_msg_ugv_control_status_decode(const mavlink_message_t* msg, mavlink_ugv_control_status_t* ugv_control_status)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    ugv_control_status->time_boot_ms = mavlink_msg_ugv_control_status_get_time_boot_ms(msg);
    ugv_control_status->ticks = mavlink_msg_ugv_control_status_get_ticks(msg);
    ugv_control_status->subticks = mavlink_msg_ugv_control_status_get_subticks(msg);
    ugv_control_status->v_ref = mavlink_msg_ugv_control_status_get_v_ref(msg);
    ugv_control_status->kappa_ref = mavlink_msg_ugv_control_status_get_kappa_ref(msg);
    ugv_control_status->delta_ref = mavlink_msg_ugv_control_status_get_delta_ref(msg);
    ugv_control_status->wl_ref = mavlink_msg_ugv_control_status_get_wl_ref(msg);
    ugv_control_status->wr_ref = mavlink_msg_ugv_control_status_get_wr_ref(msg);
    ugv_control_status->wl = mavlink_msg_ugv_control_status_get_wl(msg);
    ugv_control_status->wr = mavlink_msg_ugv_control_status_get_wr(msg);
    ugv_control_status->u_l = mavlink_msg_ugv_control_status_get_u_l(msg);
    ugv_control_status->u_r = mavlink_msg_ugv_control_status_get_u_r(msg);
    ugv_control_status->servo_pwm = mavlink_msg_ugv_control_status_get_servo_pwm(msg);
#else
        uint8_t len = msg->len < MAVLINK_MSG_ID_UGV_CONTROL_STATUS_LEN? msg->len : MAVLINK_MSG_ID_UGV_CONTROL_STATUS_LEN;
        memset(ugv_control_status, 0, MAVLINK_MSG_ID_UGV_CONTROL_STATUS_LEN);
    memcpy(ugv_control_status, _MAV_PAYLOAD(msg), len);
#endif
}
