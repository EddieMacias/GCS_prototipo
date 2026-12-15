#pragma once
// MESSAGE GRIFO_SENSOR_HEALTH PACKING

#include <stdint.h>

#define MAVLINK_MSG_ID_GRIFO_SENSOR_HEALTH 42502


typedef struct __mavlink_grifo_sensor_health_t {
 uint32_t time_boot_ms; /*< [ms] Tiempo desde el arranque.*/
 uint16_t present; /*<  INSTALADOS: bit n = 1 si el sensor n está instalado en este vehículo.*/
 uint16_t status; /*<  SENSOR STATUS: bit n = 1 si el sensor n recibió datos válidos dentro de su timeout (lo decide la Zynq). Bits 0..8 en uso (GRIFO_UGV_SENSOR), 9..15 libres.*/
 uint16_t frames_ok[16]; /*<  Tramas válidas (checksum OK) por sensor. Índice = bit de GRIFO_UGV_SENSOR / GRIFO_UAV_SENSOR. Encoders: ticks de 10 ms con datos válidos. Dan la vuelta en 65535.*/
 uint16_t frames_err[16]; /*<  Tramas con error (checksum, formato; encoders: errores de cuadratura) por sensor. Dan la vuelta en 65535.*/
} mavlink_grifo_sensor_health_t;

#define MAVLINK_MSG_ID_GRIFO_SENSOR_HEALTH_LEN 72
#define MAVLINK_MSG_ID_GRIFO_SENSOR_HEALTH_MIN_LEN 72
#define MAVLINK_MSG_ID_42502_LEN 72
#define MAVLINK_MSG_ID_42502_MIN_LEN 72

#define MAVLINK_MSG_ID_GRIFO_SENSOR_HEALTH_CRC 160
#define MAVLINK_MSG_ID_42502_CRC 160

#define MAVLINK_MSG_GRIFO_SENSOR_HEALTH_FIELD_FRAMES_OK_LEN 16
#define MAVLINK_MSG_GRIFO_SENSOR_HEALTH_FIELD_FRAMES_ERR_LEN 16

#if MAVLINK_COMMAND_24BIT
#define MAVLINK_MESSAGE_INFO_GRIFO_SENSOR_HEALTH { \
    42502, \
    "GRIFO_SENSOR_HEALTH", \
    5, \
    {  { "time_boot_ms", NULL, MAVLINK_TYPE_UINT32_T, 0, 0, offsetof(mavlink_grifo_sensor_health_t, time_boot_ms) }, \
         { "present", NULL, MAVLINK_TYPE_UINT16_T, 0, 4, offsetof(mavlink_grifo_sensor_health_t, present) }, \
         { "status", NULL, MAVLINK_TYPE_UINT16_T, 0, 6, offsetof(mavlink_grifo_sensor_health_t, status) }, \
         { "frames_ok", NULL, MAVLINK_TYPE_UINT16_T, 16, 8, offsetof(mavlink_grifo_sensor_health_t, frames_ok) }, \
         { "frames_err", NULL, MAVLINK_TYPE_UINT16_T, 16, 40, offsetof(mavlink_grifo_sensor_health_t, frames_err) }, \
         } \
}
#else
#define MAVLINK_MESSAGE_INFO_GRIFO_SENSOR_HEALTH { \
    "GRIFO_SENSOR_HEALTH", \
    5, \
    {  { "time_boot_ms", NULL, MAVLINK_TYPE_UINT32_T, 0, 0, offsetof(mavlink_grifo_sensor_health_t, time_boot_ms) }, \
         { "present", NULL, MAVLINK_TYPE_UINT16_T, 0, 4, offsetof(mavlink_grifo_sensor_health_t, present) }, \
         { "status", NULL, MAVLINK_TYPE_UINT16_T, 0, 6, offsetof(mavlink_grifo_sensor_health_t, status) }, \
         { "frames_ok", NULL, MAVLINK_TYPE_UINT16_T, 16, 8, offsetof(mavlink_grifo_sensor_health_t, frames_ok) }, \
         { "frames_err", NULL, MAVLINK_TYPE_UINT16_T, 16, 40, offsetof(mavlink_grifo_sensor_health_t, frames_err) }, \
         } \
}
#endif

/**
 * @brief Pack a grifo_sensor_health message
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param msg The MAVLink message to compress the data into
 *
 * @param time_boot_ms [ms] Tiempo desde el arranque.
 * @param present  INSTALADOS: bit n = 1 si el sensor n está instalado en este vehículo.
 * @param status  SENSOR STATUS: bit n = 1 si el sensor n recibió datos válidos dentro de su timeout (lo decide la Zynq). Bits 0..8 en uso (GRIFO_UGV_SENSOR), 9..15 libres.
 * @param frames_ok  Tramas válidas (checksum OK) por sensor. Índice = bit de GRIFO_UGV_SENSOR / GRIFO_UAV_SENSOR. Encoders: ticks de 10 ms con datos válidos. Dan la vuelta en 65535.
 * @param frames_err  Tramas con error (checksum, formato; encoders: errores de cuadratura) por sensor. Dan la vuelta en 65535.
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_grifo_sensor_health_pack(uint8_t system_id, uint8_t component_id, mavlink_message_t* msg,
                               uint32_t time_boot_ms, uint16_t present, uint16_t status, const uint16_t *frames_ok, const uint16_t *frames_err)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_GRIFO_SENSOR_HEALTH_LEN];
    _mav_put_uint32_t(buf, 0, time_boot_ms);
    _mav_put_uint16_t(buf, 4, present);
    _mav_put_uint16_t(buf, 6, status);
    _mav_put_uint16_t_array(buf, 8, frames_ok, 16);
    _mav_put_uint16_t_array(buf, 40, frames_err, 16);
        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_GRIFO_SENSOR_HEALTH_LEN);
#else
    mavlink_grifo_sensor_health_t packet;
    packet.time_boot_ms = time_boot_ms;
    packet.present = present;
    packet.status = status;
    mav_array_memcpy(packet.frames_ok, frames_ok, sizeof(uint16_t)*16);
    mav_array_memcpy(packet.frames_err, frames_err, sizeof(uint16_t)*16);
        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_GRIFO_SENSOR_HEALTH_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_GRIFO_SENSOR_HEALTH;
    return mavlink_finalize_message(msg, system_id, component_id, MAVLINK_MSG_ID_GRIFO_SENSOR_HEALTH_MIN_LEN, MAVLINK_MSG_ID_GRIFO_SENSOR_HEALTH_LEN, MAVLINK_MSG_ID_GRIFO_SENSOR_HEALTH_CRC);
}

/**
 * @brief Pack a grifo_sensor_health message
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param status MAVLink status structure
 * @param msg The MAVLink message to compress the data into
 *
 * @param time_boot_ms [ms] Tiempo desde el arranque.
 * @param present  INSTALADOS: bit n = 1 si el sensor n está instalado en este vehículo.
 * @param status  SENSOR STATUS: bit n = 1 si el sensor n recibió datos válidos dentro de su timeout (lo decide la Zynq). Bits 0..8 en uso (GRIFO_UGV_SENSOR), 9..15 libres.
 * @param frames_ok  Tramas válidas (checksum OK) por sensor. Índice = bit de GRIFO_UGV_SENSOR / GRIFO_UAV_SENSOR. Encoders: ticks de 10 ms con datos válidos. Dan la vuelta en 65535.
 * @param frames_err  Tramas con error (checksum, formato; encoders: errores de cuadratura) por sensor. Dan la vuelta en 65535.
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_grifo_sensor_health_pack_status(uint8_t system_id, uint8_t component_id, mavlink_status_t *_status, mavlink_message_t* msg,
                               uint32_t time_boot_ms, uint16_t present, uint16_t status, const uint16_t *frames_ok, const uint16_t *frames_err)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_GRIFO_SENSOR_HEALTH_LEN];
    _mav_put_uint32_t(buf, 0, time_boot_ms);
    _mav_put_uint16_t(buf, 4, present);
    _mav_put_uint16_t(buf, 6, status);
    _mav_put_uint16_t_array(buf, 8, frames_ok, 16);
    _mav_put_uint16_t_array(buf, 40, frames_err, 16);
        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_GRIFO_SENSOR_HEALTH_LEN);
#else
    mavlink_grifo_sensor_health_t packet;
    packet.time_boot_ms = time_boot_ms;
    packet.present = present;
    packet.status = status;
    mav_array_memcpy(packet.frames_ok, frames_ok, sizeof(uint16_t)*16);
    mav_array_memcpy(packet.frames_err, frames_err, sizeof(uint16_t)*16);
        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_GRIFO_SENSOR_HEALTH_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_GRIFO_SENSOR_HEALTH;
#if MAVLINK_CRC_EXTRA
    return mavlink_finalize_message_buffer(msg, system_id, component_id, _status, MAVLINK_MSG_ID_GRIFO_SENSOR_HEALTH_MIN_LEN, MAVLINK_MSG_ID_GRIFO_SENSOR_HEALTH_LEN, MAVLINK_MSG_ID_GRIFO_SENSOR_HEALTH_CRC);
#else
    return mavlink_finalize_message_buffer(msg, system_id, component_id, _status, MAVLINK_MSG_ID_GRIFO_SENSOR_HEALTH_MIN_LEN, MAVLINK_MSG_ID_GRIFO_SENSOR_HEALTH_LEN);
#endif
}

/**
 * @brief Pack a grifo_sensor_health message on a channel
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param chan The MAVLink channel this message will be sent over
 * @param msg The MAVLink message to compress the data into
 * @param time_boot_ms [ms] Tiempo desde el arranque.
 * @param present  INSTALADOS: bit n = 1 si el sensor n está instalado en este vehículo.
 * @param status  SENSOR STATUS: bit n = 1 si el sensor n recibió datos válidos dentro de su timeout (lo decide la Zynq). Bits 0..8 en uso (GRIFO_UGV_SENSOR), 9..15 libres.
 * @param frames_ok  Tramas válidas (checksum OK) por sensor. Índice = bit de GRIFO_UGV_SENSOR / GRIFO_UAV_SENSOR. Encoders: ticks de 10 ms con datos válidos. Dan la vuelta en 65535.
 * @param frames_err  Tramas con error (checksum, formato; encoders: errores de cuadratura) por sensor. Dan la vuelta en 65535.
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_grifo_sensor_health_pack_chan(uint8_t system_id, uint8_t component_id, uint8_t chan,
                               mavlink_message_t* msg,
                                   uint32_t time_boot_ms,uint16_t present,uint16_t status,const uint16_t *frames_ok,const uint16_t *frames_err)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_GRIFO_SENSOR_HEALTH_LEN];
    _mav_put_uint32_t(buf, 0, time_boot_ms);
    _mav_put_uint16_t(buf, 4, present);
    _mav_put_uint16_t(buf, 6, status);
    _mav_put_uint16_t_array(buf, 8, frames_ok, 16);
    _mav_put_uint16_t_array(buf, 40, frames_err, 16);
        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_GRIFO_SENSOR_HEALTH_LEN);
#else
    mavlink_grifo_sensor_health_t packet;
    packet.time_boot_ms = time_boot_ms;
    packet.present = present;
    packet.status = status;
    mav_array_memcpy(packet.frames_ok, frames_ok, sizeof(uint16_t)*16);
    mav_array_memcpy(packet.frames_err, frames_err, sizeof(uint16_t)*16);
        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_GRIFO_SENSOR_HEALTH_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_GRIFO_SENSOR_HEALTH;
    return mavlink_finalize_message_chan(msg, system_id, component_id, chan, MAVLINK_MSG_ID_GRIFO_SENSOR_HEALTH_MIN_LEN, MAVLINK_MSG_ID_GRIFO_SENSOR_HEALTH_LEN, MAVLINK_MSG_ID_GRIFO_SENSOR_HEALTH_CRC);
}

/**
 * @brief Encode a grifo_sensor_health struct
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param msg The MAVLink message to compress the data into
 * @param grifo_sensor_health C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_grifo_sensor_health_encode(uint8_t system_id, uint8_t component_id, mavlink_message_t* msg, const mavlink_grifo_sensor_health_t* grifo_sensor_health)
{
    return mavlink_msg_grifo_sensor_health_pack(system_id, component_id, msg, grifo_sensor_health->time_boot_ms, grifo_sensor_health->present, grifo_sensor_health->status, grifo_sensor_health->frames_ok, grifo_sensor_health->frames_err);
}

/**
 * @brief Encode a grifo_sensor_health struct on a channel
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param chan The MAVLink channel this message will be sent over
 * @param msg The MAVLink message to compress the data into
 * @param grifo_sensor_health C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_grifo_sensor_health_encode_chan(uint8_t system_id, uint8_t component_id, uint8_t chan, mavlink_message_t* msg, const mavlink_grifo_sensor_health_t* grifo_sensor_health)
{
    return mavlink_msg_grifo_sensor_health_pack_chan(system_id, component_id, chan, msg, grifo_sensor_health->time_boot_ms, grifo_sensor_health->present, grifo_sensor_health->status, grifo_sensor_health->frames_ok, grifo_sensor_health->frames_err);
}

/**
 * @brief Encode a grifo_sensor_health struct with provided status structure
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param status MAVLink status structure
 * @param msg The MAVLink message to compress the data into
 * @param grifo_sensor_health C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_grifo_sensor_health_encode_status(uint8_t system_id, uint8_t component_id, mavlink_status_t* _status, mavlink_message_t* msg, const mavlink_grifo_sensor_health_t* grifo_sensor_health)
{
    return mavlink_msg_grifo_sensor_health_pack_status(system_id, component_id, _status, msg,  grifo_sensor_health->time_boot_ms, grifo_sensor_health->present, grifo_sensor_health->status, grifo_sensor_health->frames_ok, grifo_sensor_health->frames_err);
}

/**
 * @brief Send a grifo_sensor_health message
 * @param chan MAVLink channel to send the message
 *
 * @param time_boot_ms [ms] Tiempo desde el arranque.
 * @param present  INSTALADOS: bit n = 1 si el sensor n está instalado en este vehículo.
 * @param status  SENSOR STATUS: bit n = 1 si el sensor n recibió datos válidos dentro de su timeout (lo decide la Zynq). Bits 0..8 en uso (GRIFO_UGV_SENSOR), 9..15 libres.
 * @param frames_ok  Tramas válidas (checksum OK) por sensor. Índice = bit de GRIFO_UGV_SENSOR / GRIFO_UAV_SENSOR. Encoders: ticks de 10 ms con datos válidos. Dan la vuelta en 65535.
 * @param frames_err  Tramas con error (checksum, formato; encoders: errores de cuadratura) por sensor. Dan la vuelta en 65535.
 */
#ifdef MAVLINK_USE_CONVENIENCE_FUNCTIONS

static inline void mavlink_msg_grifo_sensor_health_send(mavlink_channel_t chan, uint32_t time_boot_ms, uint16_t present, uint16_t status, const uint16_t *frames_ok, const uint16_t *frames_err)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_GRIFO_SENSOR_HEALTH_LEN];
    _mav_put_uint32_t(buf, 0, time_boot_ms);
    _mav_put_uint16_t(buf, 4, present);
    _mav_put_uint16_t(buf, 6, status);
    _mav_put_uint16_t_array(buf, 8, frames_ok, 16);
    _mav_put_uint16_t_array(buf, 40, frames_err, 16);
    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_GRIFO_SENSOR_HEALTH, buf, MAVLINK_MSG_ID_GRIFO_SENSOR_HEALTH_MIN_LEN, MAVLINK_MSG_ID_GRIFO_SENSOR_HEALTH_LEN, MAVLINK_MSG_ID_GRIFO_SENSOR_HEALTH_CRC);
#else
    mavlink_grifo_sensor_health_t packet;
    packet.time_boot_ms = time_boot_ms;
    packet.present = present;
    packet.status = status;
    mav_array_memcpy(packet.frames_ok, frames_ok, sizeof(uint16_t)*16);
    mav_array_memcpy(packet.frames_err, frames_err, sizeof(uint16_t)*16);
    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_GRIFO_SENSOR_HEALTH, (const char *)&packet, MAVLINK_MSG_ID_GRIFO_SENSOR_HEALTH_MIN_LEN, MAVLINK_MSG_ID_GRIFO_SENSOR_HEALTH_LEN, MAVLINK_MSG_ID_GRIFO_SENSOR_HEALTH_CRC);
#endif
}

/**
 * @brief Send a grifo_sensor_health message
 * @param chan MAVLink channel to send the message
 * @param struct The MAVLink struct to serialize
 */
static inline void mavlink_msg_grifo_sensor_health_send_struct(mavlink_channel_t chan, const mavlink_grifo_sensor_health_t* grifo_sensor_health)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    mavlink_msg_grifo_sensor_health_send(chan, grifo_sensor_health->time_boot_ms, grifo_sensor_health->present, grifo_sensor_health->status, grifo_sensor_health->frames_ok, grifo_sensor_health->frames_err);
#else
    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_GRIFO_SENSOR_HEALTH, (const char *)grifo_sensor_health, MAVLINK_MSG_ID_GRIFO_SENSOR_HEALTH_MIN_LEN, MAVLINK_MSG_ID_GRIFO_SENSOR_HEALTH_LEN, MAVLINK_MSG_ID_GRIFO_SENSOR_HEALTH_CRC);
#endif
}

#if MAVLINK_MSG_ID_GRIFO_SENSOR_HEALTH_LEN <= MAVLINK_MAX_PAYLOAD_LEN
/*
  This variant of _send() can be used to save stack space by reusing
  memory from the receive buffer.  The caller provides a
  mavlink_message_t which is the size of a full mavlink message. This
  is usually the receive buffer for the channel, and allows a reply to an
  incoming message with minimum stack space usage.
 */
static inline void mavlink_msg_grifo_sensor_health_send_buf(mavlink_message_t *msgbuf, mavlink_channel_t chan,  uint32_t time_boot_ms, uint16_t present, uint16_t status, const uint16_t *frames_ok, const uint16_t *frames_err)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char *buf = (char *)msgbuf;
    _mav_put_uint32_t(buf, 0, time_boot_ms);
    _mav_put_uint16_t(buf, 4, present);
    _mav_put_uint16_t(buf, 6, status);
    _mav_put_uint16_t_array(buf, 8, frames_ok, 16);
    _mav_put_uint16_t_array(buf, 40, frames_err, 16);
    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_GRIFO_SENSOR_HEALTH, buf, MAVLINK_MSG_ID_GRIFO_SENSOR_HEALTH_MIN_LEN, MAVLINK_MSG_ID_GRIFO_SENSOR_HEALTH_LEN, MAVLINK_MSG_ID_GRIFO_SENSOR_HEALTH_CRC);
#else
    mavlink_grifo_sensor_health_t *packet = (mavlink_grifo_sensor_health_t *)msgbuf;
    packet->time_boot_ms = time_boot_ms;
    packet->present = present;
    packet->status = status;
    mav_array_memcpy(packet->frames_ok, frames_ok, sizeof(uint16_t)*16);
    mav_array_memcpy(packet->frames_err, frames_err, sizeof(uint16_t)*16);
    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_GRIFO_SENSOR_HEALTH, (const char *)packet, MAVLINK_MSG_ID_GRIFO_SENSOR_HEALTH_MIN_LEN, MAVLINK_MSG_ID_GRIFO_SENSOR_HEALTH_LEN, MAVLINK_MSG_ID_GRIFO_SENSOR_HEALTH_CRC);
#endif
}
#endif

#endif

// MESSAGE GRIFO_SENSOR_HEALTH UNPACKING


/**
 * @brief Get field time_boot_ms from grifo_sensor_health message
 *
 * @return [ms] Tiempo desde el arranque.
 */
static inline uint32_t mavlink_msg_grifo_sensor_health_get_time_boot_ms(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint32_t(msg,  0);
}

/**
 * @brief Get field present from grifo_sensor_health message
 *
 * @return  INSTALADOS: bit n = 1 si el sensor n está instalado en este vehículo.
 */
static inline uint16_t mavlink_msg_grifo_sensor_health_get_present(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint16_t(msg,  4);
}

/**
 * @brief Get field status from grifo_sensor_health message
 *
 * @return  SENSOR STATUS: bit n = 1 si el sensor n recibió datos válidos dentro de su timeout (lo decide la Zynq). Bits 0..8 en uso (GRIFO_UGV_SENSOR), 9..15 libres.
 */
static inline uint16_t mavlink_msg_grifo_sensor_health_get_status(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint16_t(msg,  6);
}

/**
 * @brief Get field frames_ok from grifo_sensor_health message
 *
 * @return  Tramas válidas (checksum OK) por sensor. Índice = bit de GRIFO_UGV_SENSOR / GRIFO_UAV_SENSOR. Encoders: ticks de 10 ms con datos válidos. Dan la vuelta en 65535.
 */
static inline uint16_t mavlink_msg_grifo_sensor_health_get_frames_ok(const mavlink_message_t* msg, uint16_t *frames_ok)
{
    return _MAV_RETURN_uint16_t_array(msg, frames_ok, 16,  8);
}

/**
 * @brief Get field frames_err from grifo_sensor_health message
 *
 * @return  Tramas con error (checksum, formato; encoders: errores de cuadratura) por sensor. Dan la vuelta en 65535.
 */
static inline uint16_t mavlink_msg_grifo_sensor_health_get_frames_err(const mavlink_message_t* msg, uint16_t *frames_err)
{
    return _MAV_RETURN_uint16_t_array(msg, frames_err, 16,  40);
}

/**
 * @brief Decode a grifo_sensor_health message into a struct
 *
 * @param msg The message to decode
 * @param grifo_sensor_health C-struct to decode the message contents into
 */
static inline void mavlink_msg_grifo_sensor_health_decode(const mavlink_message_t* msg, mavlink_grifo_sensor_health_t* grifo_sensor_health)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    grifo_sensor_health->time_boot_ms = mavlink_msg_grifo_sensor_health_get_time_boot_ms(msg);
    grifo_sensor_health->present = mavlink_msg_grifo_sensor_health_get_present(msg);
    grifo_sensor_health->status = mavlink_msg_grifo_sensor_health_get_status(msg);
    mavlink_msg_grifo_sensor_health_get_frames_ok(msg, grifo_sensor_health->frames_ok);
    mavlink_msg_grifo_sensor_health_get_frames_err(msg, grifo_sensor_health->frames_err);
#else
        uint8_t len = msg->len < MAVLINK_MSG_ID_GRIFO_SENSOR_HEALTH_LEN? msg->len : MAVLINK_MSG_ID_GRIFO_SENSOR_HEALTH_LEN;
        memset(grifo_sensor_health, 0, MAVLINK_MSG_ID_GRIFO_SENSOR_HEALTH_LEN);
    memcpy(grifo_sensor_health, _MAV_PAYLOAD(msg), len);
#endif
}
