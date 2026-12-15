#pragma once
// MESSAGE UAV_ATTITUDE_CONTROL_STATUS PACKING

#include <stdint.h>

#define MAVLINK_MSG_ID_UAV_ATTITUDE_CONTROL_STATUS 42506


typedef struct __mavlink_uav_attitude_control_status_t {
 uint32_t time_boot_ms; /*< [ms] Tiempo desde el arranque.*/
 uint32_t ticks; /*<  Ticks de 100 Hz del IP MAINLOOP_COUNTER de la PL (suma 1 cada 10 ms desde el arranque), capturado al armar este mensaje.*/
 uint32_t subticks; /*<  Valor del divisor de reloj dentro del tick actual (resolución 1/clk_hz), capturado junto con ticks. 0 mientras MAINLOOP_COUNTER no lo saque.*/
 float att_ref[3]; /*< [rad] Ángulo de referencia (roll, pitch, yaw).*/
 float rate_ref[3]; /*< [rad/s] Velocidad angular de referencia (salida del lazo de ángulo).*/
 float rate[3]; /*< [rad/s] Velocidad angular medida.*/
 float u[3]; /*<  Salida del PID de velocidad angular, normalizada -1..1.*/
} mavlink_uav_attitude_control_status_t;

#define MAVLINK_MSG_ID_UAV_ATTITUDE_CONTROL_STATUS_LEN 60
#define MAVLINK_MSG_ID_UAV_ATTITUDE_CONTROL_STATUS_MIN_LEN 60
#define MAVLINK_MSG_ID_42506_LEN 60
#define MAVLINK_MSG_ID_42506_MIN_LEN 60

#define MAVLINK_MSG_ID_UAV_ATTITUDE_CONTROL_STATUS_CRC 75
#define MAVLINK_MSG_ID_42506_CRC 75

#define MAVLINK_MSG_UAV_ATTITUDE_CONTROL_STATUS_FIELD_ATT_REF_LEN 3
#define MAVLINK_MSG_UAV_ATTITUDE_CONTROL_STATUS_FIELD_RATE_REF_LEN 3
#define MAVLINK_MSG_UAV_ATTITUDE_CONTROL_STATUS_FIELD_RATE_LEN 3
#define MAVLINK_MSG_UAV_ATTITUDE_CONTROL_STATUS_FIELD_U_LEN 3

#if MAVLINK_COMMAND_24BIT
#define MAVLINK_MESSAGE_INFO_UAV_ATTITUDE_CONTROL_STATUS { \
    42506, \
    "UAV_ATTITUDE_CONTROL_STATUS", \
    7, \
    {  { "time_boot_ms", NULL, MAVLINK_TYPE_UINT32_T, 0, 0, offsetof(mavlink_uav_attitude_control_status_t, time_boot_ms) }, \
         { "ticks", NULL, MAVLINK_TYPE_UINT32_T, 0, 4, offsetof(mavlink_uav_attitude_control_status_t, ticks) }, \
         { "subticks", NULL, MAVLINK_TYPE_UINT32_T, 0, 8, offsetof(mavlink_uav_attitude_control_status_t, subticks) }, \
         { "att_ref", NULL, MAVLINK_TYPE_FLOAT, 3, 12, offsetof(mavlink_uav_attitude_control_status_t, att_ref) }, \
         { "rate_ref", NULL, MAVLINK_TYPE_FLOAT, 3, 24, offsetof(mavlink_uav_attitude_control_status_t, rate_ref) }, \
         { "rate", NULL, MAVLINK_TYPE_FLOAT, 3, 36, offsetof(mavlink_uav_attitude_control_status_t, rate) }, \
         { "u", NULL, MAVLINK_TYPE_FLOAT, 3, 48, offsetof(mavlink_uav_attitude_control_status_t, u) }, \
         } \
}
#else
#define MAVLINK_MESSAGE_INFO_UAV_ATTITUDE_CONTROL_STATUS { \
    "UAV_ATTITUDE_CONTROL_STATUS", \
    7, \
    {  { "time_boot_ms", NULL, MAVLINK_TYPE_UINT32_T, 0, 0, offsetof(mavlink_uav_attitude_control_status_t, time_boot_ms) }, \
         { "ticks", NULL, MAVLINK_TYPE_UINT32_T, 0, 4, offsetof(mavlink_uav_attitude_control_status_t, ticks) }, \
         { "subticks", NULL, MAVLINK_TYPE_UINT32_T, 0, 8, offsetof(mavlink_uav_attitude_control_status_t, subticks) }, \
         { "att_ref", NULL, MAVLINK_TYPE_FLOAT, 3, 12, offsetof(mavlink_uav_attitude_control_status_t, att_ref) }, \
         { "rate_ref", NULL, MAVLINK_TYPE_FLOAT, 3, 24, offsetof(mavlink_uav_attitude_control_status_t, rate_ref) }, \
         { "rate", NULL, MAVLINK_TYPE_FLOAT, 3, 36, offsetof(mavlink_uav_attitude_control_status_t, rate) }, \
         { "u", NULL, MAVLINK_TYPE_FLOAT, 3, 48, offsetof(mavlink_uav_attitude_control_status_t, u) }, \
         } \
}
#endif

/**
 * @brief Pack a uav_attitude_control_status message
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param msg The MAVLink message to compress the data into
 *
 * @param time_boot_ms [ms] Tiempo desde el arranque.
 * @param ticks  Ticks de 100 Hz del IP MAINLOOP_COUNTER de la PL (suma 1 cada 10 ms desde el arranque), capturado al armar este mensaje.
 * @param subticks  Valor del divisor de reloj dentro del tick actual (resolución 1/clk_hz), capturado junto con ticks. 0 mientras MAINLOOP_COUNTER no lo saque.
 * @param att_ref [rad] Ángulo de referencia (roll, pitch, yaw).
 * @param rate_ref [rad/s] Velocidad angular de referencia (salida del lazo de ángulo).
 * @param rate [rad/s] Velocidad angular medida.
 * @param u  Salida del PID de velocidad angular, normalizada -1..1.
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_uav_attitude_control_status_pack(uint8_t system_id, uint8_t component_id, mavlink_message_t* msg,
                               uint32_t time_boot_ms, uint32_t ticks, uint32_t subticks, const float *att_ref, const float *rate_ref, const float *rate, const float *u)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_UAV_ATTITUDE_CONTROL_STATUS_LEN];
    _mav_put_uint32_t(buf, 0, time_boot_ms);
    _mav_put_uint32_t(buf, 4, ticks);
    _mav_put_uint32_t(buf, 8, subticks);
    _mav_put_float_array(buf, 12, att_ref, 3);
    _mav_put_float_array(buf, 24, rate_ref, 3);
    _mav_put_float_array(buf, 36, rate, 3);
    _mav_put_float_array(buf, 48, u, 3);
        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_UAV_ATTITUDE_CONTROL_STATUS_LEN);
#else
    mavlink_uav_attitude_control_status_t packet;
    packet.time_boot_ms = time_boot_ms;
    packet.ticks = ticks;
    packet.subticks = subticks;
    mav_array_memcpy(packet.att_ref, att_ref, sizeof(float)*3);
    mav_array_memcpy(packet.rate_ref, rate_ref, sizeof(float)*3);
    mav_array_memcpy(packet.rate, rate, sizeof(float)*3);
    mav_array_memcpy(packet.u, u, sizeof(float)*3);
        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_UAV_ATTITUDE_CONTROL_STATUS_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_UAV_ATTITUDE_CONTROL_STATUS;
    return mavlink_finalize_message(msg, system_id, component_id, MAVLINK_MSG_ID_UAV_ATTITUDE_CONTROL_STATUS_MIN_LEN, MAVLINK_MSG_ID_UAV_ATTITUDE_CONTROL_STATUS_LEN, MAVLINK_MSG_ID_UAV_ATTITUDE_CONTROL_STATUS_CRC);
}

/**
 * @brief Pack a uav_attitude_control_status message
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param status MAVLink status structure
 * @param msg The MAVLink message to compress the data into
 *
 * @param time_boot_ms [ms] Tiempo desde el arranque.
 * @param ticks  Ticks de 100 Hz del IP MAINLOOP_COUNTER de la PL (suma 1 cada 10 ms desde el arranque), capturado al armar este mensaje.
 * @param subticks  Valor del divisor de reloj dentro del tick actual (resolución 1/clk_hz), capturado junto con ticks. 0 mientras MAINLOOP_COUNTER no lo saque.
 * @param att_ref [rad] Ángulo de referencia (roll, pitch, yaw).
 * @param rate_ref [rad/s] Velocidad angular de referencia (salida del lazo de ángulo).
 * @param rate [rad/s] Velocidad angular medida.
 * @param u  Salida del PID de velocidad angular, normalizada -1..1.
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_uav_attitude_control_status_pack_status(uint8_t system_id, uint8_t component_id, mavlink_status_t *_status, mavlink_message_t* msg,
                               uint32_t time_boot_ms, uint32_t ticks, uint32_t subticks, const float *att_ref, const float *rate_ref, const float *rate, const float *u)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_UAV_ATTITUDE_CONTROL_STATUS_LEN];
    _mav_put_uint32_t(buf, 0, time_boot_ms);
    _mav_put_uint32_t(buf, 4, ticks);
    _mav_put_uint32_t(buf, 8, subticks);
    _mav_put_float_array(buf, 12, att_ref, 3);
    _mav_put_float_array(buf, 24, rate_ref, 3);
    _mav_put_float_array(buf, 36, rate, 3);
    _mav_put_float_array(buf, 48, u, 3);
        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_UAV_ATTITUDE_CONTROL_STATUS_LEN);
#else
    mavlink_uav_attitude_control_status_t packet;
    packet.time_boot_ms = time_boot_ms;
    packet.ticks = ticks;
    packet.subticks = subticks;
    mav_array_memcpy(packet.att_ref, att_ref, sizeof(float)*3);
    mav_array_memcpy(packet.rate_ref, rate_ref, sizeof(float)*3);
    mav_array_memcpy(packet.rate, rate, sizeof(float)*3);
    mav_array_memcpy(packet.u, u, sizeof(float)*3);
        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_UAV_ATTITUDE_CONTROL_STATUS_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_UAV_ATTITUDE_CONTROL_STATUS;
#if MAVLINK_CRC_EXTRA
    return mavlink_finalize_message_buffer(msg, system_id, component_id, _status, MAVLINK_MSG_ID_UAV_ATTITUDE_CONTROL_STATUS_MIN_LEN, MAVLINK_MSG_ID_UAV_ATTITUDE_CONTROL_STATUS_LEN, MAVLINK_MSG_ID_UAV_ATTITUDE_CONTROL_STATUS_CRC);
#else
    return mavlink_finalize_message_buffer(msg, system_id, component_id, _status, MAVLINK_MSG_ID_UAV_ATTITUDE_CONTROL_STATUS_MIN_LEN, MAVLINK_MSG_ID_UAV_ATTITUDE_CONTROL_STATUS_LEN);
#endif
}

/**
 * @brief Pack a uav_attitude_control_status message on a channel
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param chan The MAVLink channel this message will be sent over
 * @param msg The MAVLink message to compress the data into
 * @param time_boot_ms [ms] Tiempo desde el arranque.
 * @param ticks  Ticks de 100 Hz del IP MAINLOOP_COUNTER de la PL (suma 1 cada 10 ms desde el arranque), capturado al armar este mensaje.
 * @param subticks  Valor del divisor de reloj dentro del tick actual (resolución 1/clk_hz), capturado junto con ticks. 0 mientras MAINLOOP_COUNTER no lo saque.
 * @param att_ref [rad] Ángulo de referencia (roll, pitch, yaw).
 * @param rate_ref [rad/s] Velocidad angular de referencia (salida del lazo de ángulo).
 * @param rate [rad/s] Velocidad angular medida.
 * @param u  Salida del PID de velocidad angular, normalizada -1..1.
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_uav_attitude_control_status_pack_chan(uint8_t system_id, uint8_t component_id, uint8_t chan,
                               mavlink_message_t* msg,
                                   uint32_t time_boot_ms,uint32_t ticks,uint32_t subticks,const float *att_ref,const float *rate_ref,const float *rate,const float *u)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_UAV_ATTITUDE_CONTROL_STATUS_LEN];
    _mav_put_uint32_t(buf, 0, time_boot_ms);
    _mav_put_uint32_t(buf, 4, ticks);
    _mav_put_uint32_t(buf, 8, subticks);
    _mav_put_float_array(buf, 12, att_ref, 3);
    _mav_put_float_array(buf, 24, rate_ref, 3);
    _mav_put_float_array(buf, 36, rate, 3);
    _mav_put_float_array(buf, 48, u, 3);
        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_UAV_ATTITUDE_CONTROL_STATUS_LEN);
#else
    mavlink_uav_attitude_control_status_t packet;
    packet.time_boot_ms = time_boot_ms;
    packet.ticks = ticks;
    packet.subticks = subticks;
    mav_array_memcpy(packet.att_ref, att_ref, sizeof(float)*3);
    mav_array_memcpy(packet.rate_ref, rate_ref, sizeof(float)*3);
    mav_array_memcpy(packet.rate, rate, sizeof(float)*3);
    mav_array_memcpy(packet.u, u, sizeof(float)*3);
        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_UAV_ATTITUDE_CONTROL_STATUS_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_UAV_ATTITUDE_CONTROL_STATUS;
    return mavlink_finalize_message_chan(msg, system_id, component_id, chan, MAVLINK_MSG_ID_UAV_ATTITUDE_CONTROL_STATUS_MIN_LEN, MAVLINK_MSG_ID_UAV_ATTITUDE_CONTROL_STATUS_LEN, MAVLINK_MSG_ID_UAV_ATTITUDE_CONTROL_STATUS_CRC);
}

/**
 * @brief Encode a uav_attitude_control_status struct
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param msg The MAVLink message to compress the data into
 * @param uav_attitude_control_status C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_uav_attitude_control_status_encode(uint8_t system_id, uint8_t component_id, mavlink_message_t* msg, const mavlink_uav_attitude_control_status_t* uav_attitude_control_status)
{
    return mavlink_msg_uav_attitude_control_status_pack(system_id, component_id, msg, uav_attitude_control_status->time_boot_ms, uav_attitude_control_status->ticks, uav_attitude_control_status->subticks, uav_attitude_control_status->att_ref, uav_attitude_control_status->rate_ref, uav_attitude_control_status->rate, uav_attitude_control_status->u);
}

/**
 * @brief Encode a uav_attitude_control_status struct on a channel
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param chan The MAVLink channel this message will be sent over
 * @param msg The MAVLink message to compress the data into
 * @param uav_attitude_control_status C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_uav_attitude_control_status_encode_chan(uint8_t system_id, uint8_t component_id, uint8_t chan, mavlink_message_t* msg, const mavlink_uav_attitude_control_status_t* uav_attitude_control_status)
{
    return mavlink_msg_uav_attitude_control_status_pack_chan(system_id, component_id, chan, msg, uav_attitude_control_status->time_boot_ms, uav_attitude_control_status->ticks, uav_attitude_control_status->subticks, uav_attitude_control_status->att_ref, uav_attitude_control_status->rate_ref, uav_attitude_control_status->rate, uav_attitude_control_status->u);
}

/**
 * @brief Encode a uav_attitude_control_status struct with provided status structure
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param status MAVLink status structure
 * @param msg The MAVLink message to compress the data into
 * @param uav_attitude_control_status C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_uav_attitude_control_status_encode_status(uint8_t system_id, uint8_t component_id, mavlink_status_t* _status, mavlink_message_t* msg, const mavlink_uav_attitude_control_status_t* uav_attitude_control_status)
{
    return mavlink_msg_uav_attitude_control_status_pack_status(system_id, component_id, _status, msg,  uav_attitude_control_status->time_boot_ms, uav_attitude_control_status->ticks, uav_attitude_control_status->subticks, uav_attitude_control_status->att_ref, uav_attitude_control_status->rate_ref, uav_attitude_control_status->rate, uav_attitude_control_status->u);
}

/**
 * @brief Send a uav_attitude_control_status message
 * @param chan MAVLink channel to send the message
 *
 * @param time_boot_ms [ms] Tiempo desde el arranque.
 * @param ticks  Ticks de 100 Hz del IP MAINLOOP_COUNTER de la PL (suma 1 cada 10 ms desde el arranque), capturado al armar este mensaje.
 * @param subticks  Valor del divisor de reloj dentro del tick actual (resolución 1/clk_hz), capturado junto con ticks. 0 mientras MAINLOOP_COUNTER no lo saque.
 * @param att_ref [rad] Ángulo de referencia (roll, pitch, yaw).
 * @param rate_ref [rad/s] Velocidad angular de referencia (salida del lazo de ángulo).
 * @param rate [rad/s] Velocidad angular medida.
 * @param u  Salida del PID de velocidad angular, normalizada -1..1.
 */
#ifdef MAVLINK_USE_CONVENIENCE_FUNCTIONS

static inline void mavlink_msg_uav_attitude_control_status_send(mavlink_channel_t chan, uint32_t time_boot_ms, uint32_t ticks, uint32_t subticks, const float *att_ref, const float *rate_ref, const float *rate, const float *u)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_UAV_ATTITUDE_CONTROL_STATUS_LEN];
    _mav_put_uint32_t(buf, 0, time_boot_ms);
    _mav_put_uint32_t(buf, 4, ticks);
    _mav_put_uint32_t(buf, 8, subticks);
    _mav_put_float_array(buf, 12, att_ref, 3);
    _mav_put_float_array(buf, 24, rate_ref, 3);
    _mav_put_float_array(buf, 36, rate, 3);
    _mav_put_float_array(buf, 48, u, 3);
    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UAV_ATTITUDE_CONTROL_STATUS, buf, MAVLINK_MSG_ID_UAV_ATTITUDE_CONTROL_STATUS_MIN_LEN, MAVLINK_MSG_ID_UAV_ATTITUDE_CONTROL_STATUS_LEN, MAVLINK_MSG_ID_UAV_ATTITUDE_CONTROL_STATUS_CRC);
#else
    mavlink_uav_attitude_control_status_t packet;
    packet.time_boot_ms = time_boot_ms;
    packet.ticks = ticks;
    packet.subticks = subticks;
    mav_array_memcpy(packet.att_ref, att_ref, sizeof(float)*3);
    mav_array_memcpy(packet.rate_ref, rate_ref, sizeof(float)*3);
    mav_array_memcpy(packet.rate, rate, sizeof(float)*3);
    mav_array_memcpy(packet.u, u, sizeof(float)*3);
    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UAV_ATTITUDE_CONTROL_STATUS, (const char *)&packet, MAVLINK_MSG_ID_UAV_ATTITUDE_CONTROL_STATUS_MIN_LEN, MAVLINK_MSG_ID_UAV_ATTITUDE_CONTROL_STATUS_LEN, MAVLINK_MSG_ID_UAV_ATTITUDE_CONTROL_STATUS_CRC);
#endif
}

/**
 * @brief Send a uav_attitude_control_status message
 * @param chan MAVLink channel to send the message
 * @param struct The MAVLink struct to serialize
 */
static inline void mavlink_msg_uav_attitude_control_status_send_struct(mavlink_channel_t chan, const mavlink_uav_attitude_control_status_t* uav_attitude_control_status)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    mavlink_msg_uav_attitude_control_status_send(chan, uav_attitude_control_status->time_boot_ms, uav_attitude_control_status->ticks, uav_attitude_control_status->subticks, uav_attitude_control_status->att_ref, uav_attitude_control_status->rate_ref, uav_attitude_control_status->rate, uav_attitude_control_status->u);
#else
    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UAV_ATTITUDE_CONTROL_STATUS, (const char *)uav_attitude_control_status, MAVLINK_MSG_ID_UAV_ATTITUDE_CONTROL_STATUS_MIN_LEN, MAVLINK_MSG_ID_UAV_ATTITUDE_CONTROL_STATUS_LEN, MAVLINK_MSG_ID_UAV_ATTITUDE_CONTROL_STATUS_CRC);
#endif
}

#if MAVLINK_MSG_ID_UAV_ATTITUDE_CONTROL_STATUS_LEN <= MAVLINK_MAX_PAYLOAD_LEN
/*
  This variant of _send() can be used to save stack space by reusing
  memory from the receive buffer.  The caller provides a
  mavlink_message_t which is the size of a full mavlink message. This
  is usually the receive buffer for the channel, and allows a reply to an
  incoming message with minimum stack space usage.
 */
static inline void mavlink_msg_uav_attitude_control_status_send_buf(mavlink_message_t *msgbuf, mavlink_channel_t chan,  uint32_t time_boot_ms, uint32_t ticks, uint32_t subticks, const float *att_ref, const float *rate_ref, const float *rate, const float *u)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char *buf = (char *)msgbuf;
    _mav_put_uint32_t(buf, 0, time_boot_ms);
    _mav_put_uint32_t(buf, 4, ticks);
    _mav_put_uint32_t(buf, 8, subticks);
    _mav_put_float_array(buf, 12, att_ref, 3);
    _mav_put_float_array(buf, 24, rate_ref, 3);
    _mav_put_float_array(buf, 36, rate, 3);
    _mav_put_float_array(buf, 48, u, 3);
    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UAV_ATTITUDE_CONTROL_STATUS, buf, MAVLINK_MSG_ID_UAV_ATTITUDE_CONTROL_STATUS_MIN_LEN, MAVLINK_MSG_ID_UAV_ATTITUDE_CONTROL_STATUS_LEN, MAVLINK_MSG_ID_UAV_ATTITUDE_CONTROL_STATUS_CRC);
#else
    mavlink_uav_attitude_control_status_t *packet = (mavlink_uav_attitude_control_status_t *)msgbuf;
    packet->time_boot_ms = time_boot_ms;
    packet->ticks = ticks;
    packet->subticks = subticks;
    mav_array_memcpy(packet->att_ref, att_ref, sizeof(float)*3);
    mav_array_memcpy(packet->rate_ref, rate_ref, sizeof(float)*3);
    mav_array_memcpy(packet->rate, rate, sizeof(float)*3);
    mav_array_memcpy(packet->u, u, sizeof(float)*3);
    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UAV_ATTITUDE_CONTROL_STATUS, (const char *)packet, MAVLINK_MSG_ID_UAV_ATTITUDE_CONTROL_STATUS_MIN_LEN, MAVLINK_MSG_ID_UAV_ATTITUDE_CONTROL_STATUS_LEN, MAVLINK_MSG_ID_UAV_ATTITUDE_CONTROL_STATUS_CRC);
#endif
}
#endif

#endif

// MESSAGE UAV_ATTITUDE_CONTROL_STATUS UNPACKING


/**
 * @brief Get field time_boot_ms from uav_attitude_control_status message
 *
 * @return [ms] Tiempo desde el arranque.
 */
static inline uint32_t mavlink_msg_uav_attitude_control_status_get_time_boot_ms(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint32_t(msg,  0);
}

/**
 * @brief Get field ticks from uav_attitude_control_status message
 *
 * @return  Ticks de 100 Hz del IP MAINLOOP_COUNTER de la PL (suma 1 cada 10 ms desde el arranque), capturado al armar este mensaje.
 */
static inline uint32_t mavlink_msg_uav_attitude_control_status_get_ticks(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint32_t(msg,  4);
}

/**
 * @brief Get field subticks from uav_attitude_control_status message
 *
 * @return  Valor del divisor de reloj dentro del tick actual (resolución 1/clk_hz), capturado junto con ticks. 0 mientras MAINLOOP_COUNTER no lo saque.
 */
static inline uint32_t mavlink_msg_uav_attitude_control_status_get_subticks(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint32_t(msg,  8);
}

/**
 * @brief Get field att_ref from uav_attitude_control_status message
 *
 * @return [rad] Ángulo de referencia (roll, pitch, yaw).
 */
static inline uint16_t mavlink_msg_uav_attitude_control_status_get_att_ref(const mavlink_message_t* msg, float *att_ref)
{
    return _MAV_RETURN_float_array(msg, att_ref, 3,  12);
}

/**
 * @brief Get field rate_ref from uav_attitude_control_status message
 *
 * @return [rad/s] Velocidad angular de referencia (salida del lazo de ángulo).
 */
static inline uint16_t mavlink_msg_uav_attitude_control_status_get_rate_ref(const mavlink_message_t* msg, float *rate_ref)
{
    return _MAV_RETURN_float_array(msg, rate_ref, 3,  24);
}

/**
 * @brief Get field rate from uav_attitude_control_status message
 *
 * @return [rad/s] Velocidad angular medida.
 */
static inline uint16_t mavlink_msg_uav_attitude_control_status_get_rate(const mavlink_message_t* msg, float *rate)
{
    return _MAV_RETURN_float_array(msg, rate, 3,  36);
}

/**
 * @brief Get field u from uav_attitude_control_status message
 *
 * @return  Salida del PID de velocidad angular, normalizada -1..1.
 */
static inline uint16_t mavlink_msg_uav_attitude_control_status_get_u(const mavlink_message_t* msg, float *u)
{
    return _MAV_RETURN_float_array(msg, u, 3,  48);
}

/**
 * @brief Decode a uav_attitude_control_status message into a struct
 *
 * @param msg The message to decode
 * @param uav_attitude_control_status C-struct to decode the message contents into
 */
static inline void mavlink_msg_uav_attitude_control_status_decode(const mavlink_message_t* msg, mavlink_uav_attitude_control_status_t* uav_attitude_control_status)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    uav_attitude_control_status->time_boot_ms = mavlink_msg_uav_attitude_control_status_get_time_boot_ms(msg);
    uav_attitude_control_status->ticks = mavlink_msg_uav_attitude_control_status_get_ticks(msg);
    uav_attitude_control_status->subticks = mavlink_msg_uav_attitude_control_status_get_subticks(msg);
    mavlink_msg_uav_attitude_control_status_get_att_ref(msg, uav_attitude_control_status->att_ref);
    mavlink_msg_uav_attitude_control_status_get_rate_ref(msg, uav_attitude_control_status->rate_ref);
    mavlink_msg_uav_attitude_control_status_get_rate(msg, uav_attitude_control_status->rate);
    mavlink_msg_uav_attitude_control_status_get_u(msg, uav_attitude_control_status->u);
#else
        uint8_t len = msg->len < MAVLINK_MSG_ID_UAV_ATTITUDE_CONTROL_STATUS_LEN? msg->len : MAVLINK_MSG_ID_UAV_ATTITUDE_CONTROL_STATUS_LEN;
        memset(uav_attitude_control_status, 0, MAVLINK_MSG_ID_UAV_ATTITUDE_CONTROL_STATUS_LEN);
    memcpy(uav_attitude_control_status, _MAV_PAYLOAD(msg), len);
#endif
}
