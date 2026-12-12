#pragma once
// MESSAGE GRIFO_GAIN_LOCK PACKING

#include <stdint.h>

#define MAVLINK_MSG_ID_GRIFO_GAIN_LOCK 42503


typedef struct __mavlink_grifo_gain_lock_t {
 uint32_t crc32; /*<  CRC-32 de las ganancias que la GCS validó (ver ICD: cómo se calcula). 0 en QUERY/UNLOCK.*/
 uint8_t target_system; /*<  ID de sistema del vehículo.*/
 uint8_t target_component; /*<  ID de componente del vehículo.*/
 uint8_t action; /*<  Qué se pide.*/
 char platform_id[16]; /*<  Identificador de la plataforma, p. ej. GRIFO-Q1.*/
} mavlink_grifo_gain_lock_t;

#define MAVLINK_MSG_ID_GRIFO_GAIN_LOCK_LEN 23
#define MAVLINK_MSG_ID_GRIFO_GAIN_LOCK_MIN_LEN 23
#define MAVLINK_MSG_ID_42503_LEN 23
#define MAVLINK_MSG_ID_42503_MIN_LEN 23

#define MAVLINK_MSG_ID_GRIFO_GAIN_LOCK_CRC 188
#define MAVLINK_MSG_ID_42503_CRC 188

#define MAVLINK_MSG_GRIFO_GAIN_LOCK_FIELD_PLATFORM_ID_LEN 16

#if MAVLINK_COMMAND_24BIT
#define MAVLINK_MESSAGE_INFO_GRIFO_GAIN_LOCK { \
    42503, \
    "GRIFO_GAIN_LOCK", \
    5, \
    {  { "target_system", NULL, MAVLINK_TYPE_UINT8_T, 0, 4, offsetof(mavlink_grifo_gain_lock_t, target_system) }, \
         { "target_component", NULL, MAVLINK_TYPE_UINT8_T, 0, 5, offsetof(mavlink_grifo_gain_lock_t, target_component) }, \
         { "action", NULL, MAVLINK_TYPE_UINT8_T, 0, 6, offsetof(mavlink_grifo_gain_lock_t, action) }, \
         { "crc32", NULL, MAVLINK_TYPE_UINT32_T, 0, 0, offsetof(mavlink_grifo_gain_lock_t, crc32) }, \
         { "platform_id", NULL, MAVLINK_TYPE_CHAR, 16, 7, offsetof(mavlink_grifo_gain_lock_t, platform_id) }, \
         } \
}
#else
#define MAVLINK_MESSAGE_INFO_GRIFO_GAIN_LOCK { \
    "GRIFO_GAIN_LOCK", \
    5, \
    {  { "target_system", NULL, MAVLINK_TYPE_UINT8_T, 0, 4, offsetof(mavlink_grifo_gain_lock_t, target_system) }, \
         { "target_component", NULL, MAVLINK_TYPE_UINT8_T, 0, 5, offsetof(mavlink_grifo_gain_lock_t, target_component) }, \
         { "action", NULL, MAVLINK_TYPE_UINT8_T, 0, 6, offsetof(mavlink_grifo_gain_lock_t, action) }, \
         { "crc32", NULL, MAVLINK_TYPE_UINT32_T, 0, 0, offsetof(mavlink_grifo_gain_lock_t, crc32) }, \
         { "platform_id", NULL, MAVLINK_TYPE_CHAR, 16, 7, offsetof(mavlink_grifo_gain_lock_t, platform_id) }, \
         } \
}
#endif

/**
 * @brief Pack a grifo_gain_lock message
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param msg The MAVLink message to compress the data into
 *
 * @param target_system  ID de sistema del vehículo.
 * @param target_component  ID de componente del vehículo.
 * @param action  Qué se pide.
 * @param crc32  CRC-32 de las ganancias que la GCS validó (ver ICD: cómo se calcula). 0 en QUERY/UNLOCK.
 * @param platform_id  Identificador de la plataforma, p. ej. GRIFO-Q1.
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_grifo_gain_lock_pack(uint8_t system_id, uint8_t component_id, mavlink_message_t* msg,
                               uint8_t target_system, uint8_t target_component, uint8_t action, uint32_t crc32, const char *platform_id)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_GRIFO_GAIN_LOCK_LEN];
    _mav_put_uint32_t(buf, 0, crc32);
    _mav_put_uint8_t(buf, 4, target_system);
    _mav_put_uint8_t(buf, 5, target_component);
    _mav_put_uint8_t(buf, 6, action);
    _mav_put_char_array(buf, 7, platform_id, 16);
        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_GRIFO_GAIN_LOCK_LEN);
#else
    mavlink_grifo_gain_lock_t packet;
    packet.crc32 = crc32;
    packet.target_system = target_system;
    packet.target_component = target_component;
    packet.action = action;
    mav_array_memcpy(packet.platform_id, platform_id, sizeof(char)*16);
        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_GRIFO_GAIN_LOCK_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_GRIFO_GAIN_LOCK;
    return mavlink_finalize_message(msg, system_id, component_id, MAVLINK_MSG_ID_GRIFO_GAIN_LOCK_MIN_LEN, MAVLINK_MSG_ID_GRIFO_GAIN_LOCK_LEN, MAVLINK_MSG_ID_GRIFO_GAIN_LOCK_CRC);
}

/**
 * @brief Pack a grifo_gain_lock message
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param status MAVLink status structure
 * @param msg The MAVLink message to compress the data into
 *
 * @param target_system  ID de sistema del vehículo.
 * @param target_component  ID de componente del vehículo.
 * @param action  Qué se pide.
 * @param crc32  CRC-32 de las ganancias que la GCS validó (ver ICD: cómo se calcula). 0 en QUERY/UNLOCK.
 * @param platform_id  Identificador de la plataforma, p. ej. GRIFO-Q1.
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_grifo_gain_lock_pack_status(uint8_t system_id, uint8_t component_id, mavlink_status_t *_status, mavlink_message_t* msg,
                               uint8_t target_system, uint8_t target_component, uint8_t action, uint32_t crc32, const char *platform_id)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_GRIFO_GAIN_LOCK_LEN];
    _mav_put_uint32_t(buf, 0, crc32);
    _mav_put_uint8_t(buf, 4, target_system);
    _mav_put_uint8_t(buf, 5, target_component);
    _mav_put_uint8_t(buf, 6, action);
    _mav_put_char_array(buf, 7, platform_id, 16);
        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_GRIFO_GAIN_LOCK_LEN);
#else
    mavlink_grifo_gain_lock_t packet;
    packet.crc32 = crc32;
    packet.target_system = target_system;
    packet.target_component = target_component;
    packet.action = action;
    mav_array_memcpy(packet.platform_id, platform_id, sizeof(char)*16);
        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_GRIFO_GAIN_LOCK_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_GRIFO_GAIN_LOCK;
#if MAVLINK_CRC_EXTRA
    return mavlink_finalize_message_buffer(msg, system_id, component_id, _status, MAVLINK_MSG_ID_GRIFO_GAIN_LOCK_MIN_LEN, MAVLINK_MSG_ID_GRIFO_GAIN_LOCK_LEN, MAVLINK_MSG_ID_GRIFO_GAIN_LOCK_CRC);
#else
    return mavlink_finalize_message_buffer(msg, system_id, component_id, _status, MAVLINK_MSG_ID_GRIFO_GAIN_LOCK_MIN_LEN, MAVLINK_MSG_ID_GRIFO_GAIN_LOCK_LEN);
#endif
}

/**
 * @brief Pack a grifo_gain_lock message on a channel
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param chan The MAVLink channel this message will be sent over
 * @param msg The MAVLink message to compress the data into
 * @param target_system  ID de sistema del vehículo.
 * @param target_component  ID de componente del vehículo.
 * @param action  Qué se pide.
 * @param crc32  CRC-32 de las ganancias que la GCS validó (ver ICD: cómo se calcula). 0 en QUERY/UNLOCK.
 * @param platform_id  Identificador de la plataforma, p. ej. GRIFO-Q1.
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_grifo_gain_lock_pack_chan(uint8_t system_id, uint8_t component_id, uint8_t chan,
                               mavlink_message_t* msg,
                                   uint8_t target_system,uint8_t target_component,uint8_t action,uint32_t crc32,const char *platform_id)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_GRIFO_GAIN_LOCK_LEN];
    _mav_put_uint32_t(buf, 0, crc32);
    _mav_put_uint8_t(buf, 4, target_system);
    _mav_put_uint8_t(buf, 5, target_component);
    _mav_put_uint8_t(buf, 6, action);
    _mav_put_char_array(buf, 7, platform_id, 16);
        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_GRIFO_GAIN_LOCK_LEN);
#else
    mavlink_grifo_gain_lock_t packet;
    packet.crc32 = crc32;
    packet.target_system = target_system;
    packet.target_component = target_component;
    packet.action = action;
    mav_array_memcpy(packet.platform_id, platform_id, sizeof(char)*16);
        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_GRIFO_GAIN_LOCK_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_GRIFO_GAIN_LOCK;
    return mavlink_finalize_message_chan(msg, system_id, component_id, chan, MAVLINK_MSG_ID_GRIFO_GAIN_LOCK_MIN_LEN, MAVLINK_MSG_ID_GRIFO_GAIN_LOCK_LEN, MAVLINK_MSG_ID_GRIFO_GAIN_LOCK_CRC);
}

/**
 * @brief Encode a grifo_gain_lock struct
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param msg The MAVLink message to compress the data into
 * @param grifo_gain_lock C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_grifo_gain_lock_encode(uint8_t system_id, uint8_t component_id, mavlink_message_t* msg, const mavlink_grifo_gain_lock_t* grifo_gain_lock)
{
    return mavlink_msg_grifo_gain_lock_pack(system_id, component_id, msg, grifo_gain_lock->target_system, grifo_gain_lock->target_component, grifo_gain_lock->action, grifo_gain_lock->crc32, grifo_gain_lock->platform_id);
}

/**
 * @brief Encode a grifo_gain_lock struct on a channel
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param chan The MAVLink channel this message will be sent over
 * @param msg The MAVLink message to compress the data into
 * @param grifo_gain_lock C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_grifo_gain_lock_encode_chan(uint8_t system_id, uint8_t component_id, uint8_t chan, mavlink_message_t* msg, const mavlink_grifo_gain_lock_t* grifo_gain_lock)
{
    return mavlink_msg_grifo_gain_lock_pack_chan(system_id, component_id, chan, msg, grifo_gain_lock->target_system, grifo_gain_lock->target_component, grifo_gain_lock->action, grifo_gain_lock->crc32, grifo_gain_lock->platform_id);
}

/**
 * @brief Encode a grifo_gain_lock struct with provided status structure
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param status MAVLink status structure
 * @param msg The MAVLink message to compress the data into
 * @param grifo_gain_lock C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_grifo_gain_lock_encode_status(uint8_t system_id, uint8_t component_id, mavlink_status_t* _status, mavlink_message_t* msg, const mavlink_grifo_gain_lock_t* grifo_gain_lock)
{
    return mavlink_msg_grifo_gain_lock_pack_status(system_id, component_id, _status, msg,  grifo_gain_lock->target_system, grifo_gain_lock->target_component, grifo_gain_lock->action, grifo_gain_lock->crc32, grifo_gain_lock->platform_id);
}

/**
 * @brief Send a grifo_gain_lock message
 * @param chan MAVLink channel to send the message
 *
 * @param target_system  ID de sistema del vehículo.
 * @param target_component  ID de componente del vehículo.
 * @param action  Qué se pide.
 * @param crc32  CRC-32 de las ganancias que la GCS validó (ver ICD: cómo se calcula). 0 en QUERY/UNLOCK.
 * @param platform_id  Identificador de la plataforma, p. ej. GRIFO-Q1.
 */
#ifdef MAVLINK_USE_CONVENIENCE_FUNCTIONS

static inline void mavlink_msg_grifo_gain_lock_send(mavlink_channel_t chan, uint8_t target_system, uint8_t target_component, uint8_t action, uint32_t crc32, const char *platform_id)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_GRIFO_GAIN_LOCK_LEN];
    _mav_put_uint32_t(buf, 0, crc32);
    _mav_put_uint8_t(buf, 4, target_system);
    _mav_put_uint8_t(buf, 5, target_component);
    _mav_put_uint8_t(buf, 6, action);
    _mav_put_char_array(buf, 7, platform_id, 16);
    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_GRIFO_GAIN_LOCK, buf, MAVLINK_MSG_ID_GRIFO_GAIN_LOCK_MIN_LEN, MAVLINK_MSG_ID_GRIFO_GAIN_LOCK_LEN, MAVLINK_MSG_ID_GRIFO_GAIN_LOCK_CRC);
#else
    mavlink_grifo_gain_lock_t packet;
    packet.crc32 = crc32;
    packet.target_system = target_system;
    packet.target_component = target_component;
    packet.action = action;
    mav_array_memcpy(packet.platform_id, platform_id, sizeof(char)*16);
    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_GRIFO_GAIN_LOCK, (const char *)&packet, MAVLINK_MSG_ID_GRIFO_GAIN_LOCK_MIN_LEN, MAVLINK_MSG_ID_GRIFO_GAIN_LOCK_LEN, MAVLINK_MSG_ID_GRIFO_GAIN_LOCK_CRC);
#endif
}

/**
 * @brief Send a grifo_gain_lock message
 * @param chan MAVLink channel to send the message
 * @param struct The MAVLink struct to serialize
 */
static inline void mavlink_msg_grifo_gain_lock_send_struct(mavlink_channel_t chan, const mavlink_grifo_gain_lock_t* grifo_gain_lock)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    mavlink_msg_grifo_gain_lock_send(chan, grifo_gain_lock->target_system, grifo_gain_lock->target_component, grifo_gain_lock->action, grifo_gain_lock->crc32, grifo_gain_lock->platform_id);
#else
    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_GRIFO_GAIN_LOCK, (const char *)grifo_gain_lock, MAVLINK_MSG_ID_GRIFO_GAIN_LOCK_MIN_LEN, MAVLINK_MSG_ID_GRIFO_GAIN_LOCK_LEN, MAVLINK_MSG_ID_GRIFO_GAIN_LOCK_CRC);
#endif
}

#if MAVLINK_MSG_ID_GRIFO_GAIN_LOCK_LEN <= MAVLINK_MAX_PAYLOAD_LEN
/*
  This variant of _send() can be used to save stack space by reusing
  memory from the receive buffer.  The caller provides a
  mavlink_message_t which is the size of a full mavlink message. This
  is usually the receive buffer for the channel, and allows a reply to an
  incoming message with minimum stack space usage.
 */
static inline void mavlink_msg_grifo_gain_lock_send_buf(mavlink_message_t *msgbuf, mavlink_channel_t chan,  uint8_t target_system, uint8_t target_component, uint8_t action, uint32_t crc32, const char *platform_id)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char *buf = (char *)msgbuf;
    _mav_put_uint32_t(buf, 0, crc32);
    _mav_put_uint8_t(buf, 4, target_system);
    _mav_put_uint8_t(buf, 5, target_component);
    _mav_put_uint8_t(buf, 6, action);
    _mav_put_char_array(buf, 7, platform_id, 16);
    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_GRIFO_GAIN_LOCK, buf, MAVLINK_MSG_ID_GRIFO_GAIN_LOCK_MIN_LEN, MAVLINK_MSG_ID_GRIFO_GAIN_LOCK_LEN, MAVLINK_MSG_ID_GRIFO_GAIN_LOCK_CRC);
#else
    mavlink_grifo_gain_lock_t *packet = (mavlink_grifo_gain_lock_t *)msgbuf;
    packet->crc32 = crc32;
    packet->target_system = target_system;
    packet->target_component = target_component;
    packet->action = action;
    mav_array_memcpy(packet->platform_id, platform_id, sizeof(char)*16);
    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_GRIFO_GAIN_LOCK, (const char *)packet, MAVLINK_MSG_ID_GRIFO_GAIN_LOCK_MIN_LEN, MAVLINK_MSG_ID_GRIFO_GAIN_LOCK_LEN, MAVLINK_MSG_ID_GRIFO_GAIN_LOCK_CRC);
#endif
}
#endif

#endif

// MESSAGE GRIFO_GAIN_LOCK UNPACKING


/**
 * @brief Get field target_system from grifo_gain_lock message
 *
 * @return  ID de sistema del vehículo.
 */
static inline uint8_t mavlink_msg_grifo_gain_lock_get_target_system(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint8_t(msg,  4);
}

/**
 * @brief Get field target_component from grifo_gain_lock message
 *
 * @return  ID de componente del vehículo.
 */
static inline uint8_t mavlink_msg_grifo_gain_lock_get_target_component(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint8_t(msg,  5);
}

/**
 * @brief Get field action from grifo_gain_lock message
 *
 * @return  Qué se pide.
 */
static inline uint8_t mavlink_msg_grifo_gain_lock_get_action(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint8_t(msg,  6);
}

/**
 * @brief Get field crc32 from grifo_gain_lock message
 *
 * @return  CRC-32 de las ganancias que la GCS validó (ver ICD: cómo se calcula). 0 en QUERY/UNLOCK.
 */
static inline uint32_t mavlink_msg_grifo_gain_lock_get_crc32(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint32_t(msg,  0);
}

/**
 * @brief Get field platform_id from grifo_gain_lock message
 *
 * @return  Identificador de la plataforma, p. ej. GRIFO-Q1.
 */
static inline uint16_t mavlink_msg_grifo_gain_lock_get_platform_id(const mavlink_message_t* msg, char *platform_id)
{
    return _MAV_RETURN_char_array(msg, platform_id, 16,  7);
}

/**
 * @brief Decode a grifo_gain_lock message into a struct
 *
 * @param msg The message to decode
 * @param grifo_gain_lock C-struct to decode the message contents into
 */
static inline void mavlink_msg_grifo_gain_lock_decode(const mavlink_message_t* msg, mavlink_grifo_gain_lock_t* grifo_gain_lock)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    grifo_gain_lock->crc32 = mavlink_msg_grifo_gain_lock_get_crc32(msg);
    grifo_gain_lock->target_system = mavlink_msg_grifo_gain_lock_get_target_system(msg);
    grifo_gain_lock->target_component = mavlink_msg_grifo_gain_lock_get_target_component(msg);
    grifo_gain_lock->action = mavlink_msg_grifo_gain_lock_get_action(msg);
    mavlink_msg_grifo_gain_lock_get_platform_id(msg, grifo_gain_lock->platform_id);
#else
        uint8_t len = msg->len < MAVLINK_MSG_ID_GRIFO_GAIN_LOCK_LEN? msg->len : MAVLINK_MSG_ID_GRIFO_GAIN_LOCK_LEN;
        memset(grifo_gain_lock, 0, MAVLINK_MSG_ID_GRIFO_GAIN_LOCK_LEN);
    memcpy(grifo_gain_lock, _MAV_PAYLOAD(msg), len);
#endif
}
