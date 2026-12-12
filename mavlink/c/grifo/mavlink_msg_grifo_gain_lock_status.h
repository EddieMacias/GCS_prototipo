#pragma once
// MESSAGE GRIFO_GAIN_LOCK_STATUS PACKING

#include <stdint.h>

#define MAVLINK_MSG_ID_GRIFO_GAIN_LOCK_STATUS 42504


typedef struct __mavlink_grifo_gain_lock_status_t {
 uint32_t time_boot_ms; /*< [ms] Tiempo desde el arranque.*/
 uint32_t crc32_locked; /*<  CRC-32 guardado al bloquear.*/
 uint32_t crc32_current; /*<  CRC-32 de las ganancias que el vehículo tiene AHORA en memoria.*/
 uint8_t state; /*<  Estado actual.*/
 char platform_id[16]; /*<  Identificador de la plataforma guardado al bloquear.*/
} mavlink_grifo_gain_lock_status_t;

#define MAVLINK_MSG_ID_GRIFO_GAIN_LOCK_STATUS_LEN 29
#define MAVLINK_MSG_ID_GRIFO_GAIN_LOCK_STATUS_MIN_LEN 29
#define MAVLINK_MSG_ID_42504_LEN 29
#define MAVLINK_MSG_ID_42504_MIN_LEN 29

#define MAVLINK_MSG_ID_GRIFO_GAIN_LOCK_STATUS_CRC 125
#define MAVLINK_MSG_ID_42504_CRC 125

#define MAVLINK_MSG_GRIFO_GAIN_LOCK_STATUS_FIELD_PLATFORM_ID_LEN 16

#if MAVLINK_COMMAND_24BIT
#define MAVLINK_MESSAGE_INFO_GRIFO_GAIN_LOCK_STATUS { \
    42504, \
    "GRIFO_GAIN_LOCK_STATUS", \
    5, \
    {  { "time_boot_ms", NULL, MAVLINK_TYPE_UINT32_T, 0, 0, offsetof(mavlink_grifo_gain_lock_status_t, time_boot_ms) }, \
         { "state", NULL, MAVLINK_TYPE_UINT8_T, 0, 12, offsetof(mavlink_grifo_gain_lock_status_t, state) }, \
         { "crc32_locked", NULL, MAVLINK_TYPE_UINT32_T, 0, 4, offsetof(mavlink_grifo_gain_lock_status_t, crc32_locked) }, \
         { "crc32_current", NULL, MAVLINK_TYPE_UINT32_T, 0, 8, offsetof(mavlink_grifo_gain_lock_status_t, crc32_current) }, \
         { "platform_id", NULL, MAVLINK_TYPE_CHAR, 16, 13, offsetof(mavlink_grifo_gain_lock_status_t, platform_id) }, \
         } \
}
#else
#define MAVLINK_MESSAGE_INFO_GRIFO_GAIN_LOCK_STATUS { \
    "GRIFO_GAIN_LOCK_STATUS", \
    5, \
    {  { "time_boot_ms", NULL, MAVLINK_TYPE_UINT32_T, 0, 0, offsetof(mavlink_grifo_gain_lock_status_t, time_boot_ms) }, \
         { "state", NULL, MAVLINK_TYPE_UINT8_T, 0, 12, offsetof(mavlink_grifo_gain_lock_status_t, state) }, \
         { "crc32_locked", NULL, MAVLINK_TYPE_UINT32_T, 0, 4, offsetof(mavlink_grifo_gain_lock_status_t, crc32_locked) }, \
         { "crc32_current", NULL, MAVLINK_TYPE_UINT32_T, 0, 8, offsetof(mavlink_grifo_gain_lock_status_t, crc32_current) }, \
         { "platform_id", NULL, MAVLINK_TYPE_CHAR, 16, 13, offsetof(mavlink_grifo_gain_lock_status_t, platform_id) }, \
         } \
}
#endif

/**
 * @brief Pack a grifo_gain_lock_status message
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param msg The MAVLink message to compress the data into
 *
 * @param time_boot_ms [ms] Tiempo desde el arranque.
 * @param state  Estado actual.
 * @param crc32_locked  CRC-32 guardado al bloquear.
 * @param crc32_current  CRC-32 de las ganancias que el vehículo tiene AHORA en memoria.
 * @param platform_id  Identificador de la plataforma guardado al bloquear.
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_grifo_gain_lock_status_pack(uint8_t system_id, uint8_t component_id, mavlink_message_t* msg,
                               uint32_t time_boot_ms, uint8_t state, uint32_t crc32_locked, uint32_t crc32_current, const char *platform_id)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_GRIFO_GAIN_LOCK_STATUS_LEN];
    _mav_put_uint32_t(buf, 0, time_boot_ms);
    _mav_put_uint32_t(buf, 4, crc32_locked);
    _mav_put_uint32_t(buf, 8, crc32_current);
    _mav_put_uint8_t(buf, 12, state);
    _mav_put_char_array(buf, 13, platform_id, 16);
        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_GRIFO_GAIN_LOCK_STATUS_LEN);
#else
    mavlink_grifo_gain_lock_status_t packet;
    packet.time_boot_ms = time_boot_ms;
    packet.crc32_locked = crc32_locked;
    packet.crc32_current = crc32_current;
    packet.state = state;
    mav_array_memcpy(packet.platform_id, platform_id, sizeof(char)*16);
        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_GRIFO_GAIN_LOCK_STATUS_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_GRIFO_GAIN_LOCK_STATUS;
    return mavlink_finalize_message(msg, system_id, component_id, MAVLINK_MSG_ID_GRIFO_GAIN_LOCK_STATUS_MIN_LEN, MAVLINK_MSG_ID_GRIFO_GAIN_LOCK_STATUS_LEN, MAVLINK_MSG_ID_GRIFO_GAIN_LOCK_STATUS_CRC);
}

/**
 * @brief Pack a grifo_gain_lock_status message
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param status MAVLink status structure
 * @param msg The MAVLink message to compress the data into
 *
 * @param time_boot_ms [ms] Tiempo desde el arranque.
 * @param state  Estado actual.
 * @param crc32_locked  CRC-32 guardado al bloquear.
 * @param crc32_current  CRC-32 de las ganancias que el vehículo tiene AHORA en memoria.
 * @param platform_id  Identificador de la plataforma guardado al bloquear.
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_grifo_gain_lock_status_pack_status(uint8_t system_id, uint8_t component_id, mavlink_status_t *_status, mavlink_message_t* msg,
                               uint32_t time_boot_ms, uint8_t state, uint32_t crc32_locked, uint32_t crc32_current, const char *platform_id)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_GRIFO_GAIN_LOCK_STATUS_LEN];
    _mav_put_uint32_t(buf, 0, time_boot_ms);
    _mav_put_uint32_t(buf, 4, crc32_locked);
    _mav_put_uint32_t(buf, 8, crc32_current);
    _mav_put_uint8_t(buf, 12, state);
    _mav_put_char_array(buf, 13, platform_id, 16);
        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_GRIFO_GAIN_LOCK_STATUS_LEN);
#else
    mavlink_grifo_gain_lock_status_t packet;
    packet.time_boot_ms = time_boot_ms;
    packet.crc32_locked = crc32_locked;
    packet.crc32_current = crc32_current;
    packet.state = state;
    mav_array_memcpy(packet.platform_id, platform_id, sizeof(char)*16);
        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_GRIFO_GAIN_LOCK_STATUS_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_GRIFO_GAIN_LOCK_STATUS;
#if MAVLINK_CRC_EXTRA
    return mavlink_finalize_message_buffer(msg, system_id, component_id, _status, MAVLINK_MSG_ID_GRIFO_GAIN_LOCK_STATUS_MIN_LEN, MAVLINK_MSG_ID_GRIFO_GAIN_LOCK_STATUS_LEN, MAVLINK_MSG_ID_GRIFO_GAIN_LOCK_STATUS_CRC);
#else
    return mavlink_finalize_message_buffer(msg, system_id, component_id, _status, MAVLINK_MSG_ID_GRIFO_GAIN_LOCK_STATUS_MIN_LEN, MAVLINK_MSG_ID_GRIFO_GAIN_LOCK_STATUS_LEN);
#endif
}

/**
 * @brief Pack a grifo_gain_lock_status message on a channel
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param chan The MAVLink channel this message will be sent over
 * @param msg The MAVLink message to compress the data into
 * @param time_boot_ms [ms] Tiempo desde el arranque.
 * @param state  Estado actual.
 * @param crc32_locked  CRC-32 guardado al bloquear.
 * @param crc32_current  CRC-32 de las ganancias que el vehículo tiene AHORA en memoria.
 * @param platform_id  Identificador de la plataforma guardado al bloquear.
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_grifo_gain_lock_status_pack_chan(uint8_t system_id, uint8_t component_id, uint8_t chan,
                               mavlink_message_t* msg,
                                   uint32_t time_boot_ms,uint8_t state,uint32_t crc32_locked,uint32_t crc32_current,const char *platform_id)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_GRIFO_GAIN_LOCK_STATUS_LEN];
    _mav_put_uint32_t(buf, 0, time_boot_ms);
    _mav_put_uint32_t(buf, 4, crc32_locked);
    _mav_put_uint32_t(buf, 8, crc32_current);
    _mav_put_uint8_t(buf, 12, state);
    _mav_put_char_array(buf, 13, platform_id, 16);
        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_GRIFO_GAIN_LOCK_STATUS_LEN);
#else
    mavlink_grifo_gain_lock_status_t packet;
    packet.time_boot_ms = time_boot_ms;
    packet.crc32_locked = crc32_locked;
    packet.crc32_current = crc32_current;
    packet.state = state;
    mav_array_memcpy(packet.platform_id, platform_id, sizeof(char)*16);
        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_GRIFO_GAIN_LOCK_STATUS_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_GRIFO_GAIN_LOCK_STATUS;
    return mavlink_finalize_message_chan(msg, system_id, component_id, chan, MAVLINK_MSG_ID_GRIFO_GAIN_LOCK_STATUS_MIN_LEN, MAVLINK_MSG_ID_GRIFO_GAIN_LOCK_STATUS_LEN, MAVLINK_MSG_ID_GRIFO_GAIN_LOCK_STATUS_CRC);
}

/**
 * @brief Encode a grifo_gain_lock_status struct
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param msg The MAVLink message to compress the data into
 * @param grifo_gain_lock_status C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_grifo_gain_lock_status_encode(uint8_t system_id, uint8_t component_id, mavlink_message_t* msg, const mavlink_grifo_gain_lock_status_t* grifo_gain_lock_status)
{
    return mavlink_msg_grifo_gain_lock_status_pack(system_id, component_id, msg, grifo_gain_lock_status->time_boot_ms, grifo_gain_lock_status->state, grifo_gain_lock_status->crc32_locked, grifo_gain_lock_status->crc32_current, grifo_gain_lock_status->platform_id);
}

/**
 * @brief Encode a grifo_gain_lock_status struct on a channel
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param chan The MAVLink channel this message will be sent over
 * @param msg The MAVLink message to compress the data into
 * @param grifo_gain_lock_status C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_grifo_gain_lock_status_encode_chan(uint8_t system_id, uint8_t component_id, uint8_t chan, mavlink_message_t* msg, const mavlink_grifo_gain_lock_status_t* grifo_gain_lock_status)
{
    return mavlink_msg_grifo_gain_lock_status_pack_chan(system_id, component_id, chan, msg, grifo_gain_lock_status->time_boot_ms, grifo_gain_lock_status->state, grifo_gain_lock_status->crc32_locked, grifo_gain_lock_status->crc32_current, grifo_gain_lock_status->platform_id);
}

/**
 * @brief Encode a grifo_gain_lock_status struct with provided status structure
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param status MAVLink status structure
 * @param msg The MAVLink message to compress the data into
 * @param grifo_gain_lock_status C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_grifo_gain_lock_status_encode_status(uint8_t system_id, uint8_t component_id, mavlink_status_t* _status, mavlink_message_t* msg, const mavlink_grifo_gain_lock_status_t* grifo_gain_lock_status)
{
    return mavlink_msg_grifo_gain_lock_status_pack_status(system_id, component_id, _status, msg,  grifo_gain_lock_status->time_boot_ms, grifo_gain_lock_status->state, grifo_gain_lock_status->crc32_locked, grifo_gain_lock_status->crc32_current, grifo_gain_lock_status->platform_id);
}

/**
 * @brief Send a grifo_gain_lock_status message
 * @param chan MAVLink channel to send the message
 *
 * @param time_boot_ms [ms] Tiempo desde el arranque.
 * @param state  Estado actual.
 * @param crc32_locked  CRC-32 guardado al bloquear.
 * @param crc32_current  CRC-32 de las ganancias que el vehículo tiene AHORA en memoria.
 * @param platform_id  Identificador de la plataforma guardado al bloquear.
 */
#ifdef MAVLINK_USE_CONVENIENCE_FUNCTIONS

static inline void mavlink_msg_grifo_gain_lock_status_send(mavlink_channel_t chan, uint32_t time_boot_ms, uint8_t state, uint32_t crc32_locked, uint32_t crc32_current, const char *platform_id)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_GRIFO_GAIN_LOCK_STATUS_LEN];
    _mav_put_uint32_t(buf, 0, time_boot_ms);
    _mav_put_uint32_t(buf, 4, crc32_locked);
    _mav_put_uint32_t(buf, 8, crc32_current);
    _mav_put_uint8_t(buf, 12, state);
    _mav_put_char_array(buf, 13, platform_id, 16);
    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_GRIFO_GAIN_LOCK_STATUS, buf, MAVLINK_MSG_ID_GRIFO_GAIN_LOCK_STATUS_MIN_LEN, MAVLINK_MSG_ID_GRIFO_GAIN_LOCK_STATUS_LEN, MAVLINK_MSG_ID_GRIFO_GAIN_LOCK_STATUS_CRC);
#else
    mavlink_grifo_gain_lock_status_t packet;
    packet.time_boot_ms = time_boot_ms;
    packet.crc32_locked = crc32_locked;
    packet.crc32_current = crc32_current;
    packet.state = state;
    mav_array_memcpy(packet.platform_id, platform_id, sizeof(char)*16);
    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_GRIFO_GAIN_LOCK_STATUS, (const char *)&packet, MAVLINK_MSG_ID_GRIFO_GAIN_LOCK_STATUS_MIN_LEN, MAVLINK_MSG_ID_GRIFO_GAIN_LOCK_STATUS_LEN, MAVLINK_MSG_ID_GRIFO_GAIN_LOCK_STATUS_CRC);
#endif
}

/**
 * @brief Send a grifo_gain_lock_status message
 * @param chan MAVLink channel to send the message
 * @param struct The MAVLink struct to serialize
 */
static inline void mavlink_msg_grifo_gain_lock_status_send_struct(mavlink_channel_t chan, const mavlink_grifo_gain_lock_status_t* grifo_gain_lock_status)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    mavlink_msg_grifo_gain_lock_status_send(chan, grifo_gain_lock_status->time_boot_ms, grifo_gain_lock_status->state, grifo_gain_lock_status->crc32_locked, grifo_gain_lock_status->crc32_current, grifo_gain_lock_status->platform_id);
#else
    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_GRIFO_GAIN_LOCK_STATUS, (const char *)grifo_gain_lock_status, MAVLINK_MSG_ID_GRIFO_GAIN_LOCK_STATUS_MIN_LEN, MAVLINK_MSG_ID_GRIFO_GAIN_LOCK_STATUS_LEN, MAVLINK_MSG_ID_GRIFO_GAIN_LOCK_STATUS_CRC);
#endif
}

#if MAVLINK_MSG_ID_GRIFO_GAIN_LOCK_STATUS_LEN <= MAVLINK_MAX_PAYLOAD_LEN
/*
  This variant of _send() can be used to save stack space by reusing
  memory from the receive buffer.  The caller provides a
  mavlink_message_t which is the size of a full mavlink message. This
  is usually the receive buffer for the channel, and allows a reply to an
  incoming message with minimum stack space usage.
 */
static inline void mavlink_msg_grifo_gain_lock_status_send_buf(mavlink_message_t *msgbuf, mavlink_channel_t chan,  uint32_t time_boot_ms, uint8_t state, uint32_t crc32_locked, uint32_t crc32_current, const char *platform_id)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char *buf = (char *)msgbuf;
    _mav_put_uint32_t(buf, 0, time_boot_ms);
    _mav_put_uint32_t(buf, 4, crc32_locked);
    _mav_put_uint32_t(buf, 8, crc32_current);
    _mav_put_uint8_t(buf, 12, state);
    _mav_put_char_array(buf, 13, platform_id, 16);
    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_GRIFO_GAIN_LOCK_STATUS, buf, MAVLINK_MSG_ID_GRIFO_GAIN_LOCK_STATUS_MIN_LEN, MAVLINK_MSG_ID_GRIFO_GAIN_LOCK_STATUS_LEN, MAVLINK_MSG_ID_GRIFO_GAIN_LOCK_STATUS_CRC);
#else
    mavlink_grifo_gain_lock_status_t *packet = (mavlink_grifo_gain_lock_status_t *)msgbuf;
    packet->time_boot_ms = time_boot_ms;
    packet->crc32_locked = crc32_locked;
    packet->crc32_current = crc32_current;
    packet->state = state;
    mav_array_memcpy(packet->platform_id, platform_id, sizeof(char)*16);
    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_GRIFO_GAIN_LOCK_STATUS, (const char *)packet, MAVLINK_MSG_ID_GRIFO_GAIN_LOCK_STATUS_MIN_LEN, MAVLINK_MSG_ID_GRIFO_GAIN_LOCK_STATUS_LEN, MAVLINK_MSG_ID_GRIFO_GAIN_LOCK_STATUS_CRC);
#endif
}
#endif

#endif

// MESSAGE GRIFO_GAIN_LOCK_STATUS UNPACKING


/**
 * @brief Get field time_boot_ms from grifo_gain_lock_status message
 *
 * @return [ms] Tiempo desde el arranque.
 */
static inline uint32_t mavlink_msg_grifo_gain_lock_status_get_time_boot_ms(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint32_t(msg,  0);
}

/**
 * @brief Get field state from grifo_gain_lock_status message
 *
 * @return  Estado actual.
 */
static inline uint8_t mavlink_msg_grifo_gain_lock_status_get_state(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint8_t(msg,  12);
}

/**
 * @brief Get field crc32_locked from grifo_gain_lock_status message
 *
 * @return  CRC-32 guardado al bloquear.
 */
static inline uint32_t mavlink_msg_grifo_gain_lock_status_get_crc32_locked(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint32_t(msg,  4);
}

/**
 * @brief Get field crc32_current from grifo_gain_lock_status message
 *
 * @return  CRC-32 de las ganancias que el vehículo tiene AHORA en memoria.
 */
static inline uint32_t mavlink_msg_grifo_gain_lock_status_get_crc32_current(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint32_t(msg,  8);
}

/**
 * @brief Get field platform_id from grifo_gain_lock_status message
 *
 * @return  Identificador de la plataforma guardado al bloquear.
 */
static inline uint16_t mavlink_msg_grifo_gain_lock_status_get_platform_id(const mavlink_message_t* msg, char *platform_id)
{
    return _MAV_RETURN_char_array(msg, platform_id, 16,  13);
}

/**
 * @brief Decode a grifo_gain_lock_status message into a struct
 *
 * @param msg The message to decode
 * @param grifo_gain_lock_status C-struct to decode the message contents into
 */
static inline void mavlink_msg_grifo_gain_lock_status_decode(const mavlink_message_t* msg, mavlink_grifo_gain_lock_status_t* grifo_gain_lock_status)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    grifo_gain_lock_status->time_boot_ms = mavlink_msg_grifo_gain_lock_status_get_time_boot_ms(msg);
    grifo_gain_lock_status->crc32_locked = mavlink_msg_grifo_gain_lock_status_get_crc32_locked(msg);
    grifo_gain_lock_status->crc32_current = mavlink_msg_grifo_gain_lock_status_get_crc32_current(msg);
    grifo_gain_lock_status->state = mavlink_msg_grifo_gain_lock_status_get_state(msg);
    mavlink_msg_grifo_gain_lock_status_get_platform_id(msg, grifo_gain_lock_status->platform_id);
#else
        uint8_t len = msg->len < MAVLINK_MSG_ID_GRIFO_GAIN_LOCK_STATUS_LEN? msg->len : MAVLINK_MSG_ID_GRIFO_GAIN_LOCK_STATUS_LEN;
        memset(grifo_gain_lock_status, 0, MAVLINK_MSG_ID_GRIFO_GAIN_LOCK_STATUS_LEN);
    memcpy(grifo_gain_lock_status, _MAV_PAYLOAD(msg), len);
#endif
}
