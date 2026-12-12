#pragma once
// MESSAGE GRIFO_GNSS_SELECT PACKING

#include <stdint.h>

#define MAVLINK_MSG_ID_GRIFO_GNSS_SELECT 42507


typedef struct __mavlink_grifo_gnss_select_t {
 uint32_t time_boot_ms; /*< [ms] Tiempo desde el arranque.*/
 uint32_t discrepancy_cm; /*< [cm] Distancia horizontal entre las posiciones de GPS1 y GPS2, ya corregida por la separación de las antenas. UINT32_MAX = no disponible.*/
 uint8_t source; /*<  Receptor en uso para navegar.*/
} mavlink_grifo_gnss_select_t;

#define MAVLINK_MSG_ID_GRIFO_GNSS_SELECT_LEN 9
#define MAVLINK_MSG_ID_GRIFO_GNSS_SELECT_MIN_LEN 9
#define MAVLINK_MSG_ID_42507_LEN 9
#define MAVLINK_MSG_ID_42507_MIN_LEN 9

#define MAVLINK_MSG_ID_GRIFO_GNSS_SELECT_CRC 187
#define MAVLINK_MSG_ID_42507_CRC 187



#if MAVLINK_COMMAND_24BIT
#define MAVLINK_MESSAGE_INFO_GRIFO_GNSS_SELECT { \
    42507, \
    "GRIFO_GNSS_SELECT", \
    3, \
    {  { "time_boot_ms", NULL, MAVLINK_TYPE_UINT32_T, 0, 0, offsetof(mavlink_grifo_gnss_select_t, time_boot_ms) }, \
         { "source", NULL, MAVLINK_TYPE_UINT8_T, 0, 8, offsetof(mavlink_grifo_gnss_select_t, source) }, \
         { "discrepancy_cm", NULL, MAVLINK_TYPE_UINT32_T, 0, 4, offsetof(mavlink_grifo_gnss_select_t, discrepancy_cm) }, \
         } \
}
#else
#define MAVLINK_MESSAGE_INFO_GRIFO_GNSS_SELECT { \
    "GRIFO_GNSS_SELECT", \
    3, \
    {  { "time_boot_ms", NULL, MAVLINK_TYPE_UINT32_T, 0, 0, offsetof(mavlink_grifo_gnss_select_t, time_boot_ms) }, \
         { "source", NULL, MAVLINK_TYPE_UINT8_T, 0, 8, offsetof(mavlink_grifo_gnss_select_t, source) }, \
         { "discrepancy_cm", NULL, MAVLINK_TYPE_UINT32_T, 0, 4, offsetof(mavlink_grifo_gnss_select_t, discrepancy_cm) }, \
         } \
}
#endif

/**
 * @brief Pack a grifo_gnss_select message
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param msg The MAVLink message to compress the data into
 *
 * @param time_boot_ms [ms] Tiempo desde el arranque.
 * @param source  Receptor en uso para navegar.
 * @param discrepancy_cm [cm] Distancia horizontal entre las posiciones de GPS1 y GPS2, ya corregida por la separación de las antenas. UINT32_MAX = no disponible.
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_grifo_gnss_select_pack(uint8_t system_id, uint8_t component_id, mavlink_message_t* msg,
                               uint32_t time_boot_ms, uint8_t source, uint32_t discrepancy_cm)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_GRIFO_GNSS_SELECT_LEN];
    _mav_put_uint32_t(buf, 0, time_boot_ms);
    _mav_put_uint32_t(buf, 4, discrepancy_cm);
    _mav_put_uint8_t(buf, 8, source);

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_GRIFO_GNSS_SELECT_LEN);
#else
    mavlink_grifo_gnss_select_t packet;
    packet.time_boot_ms = time_boot_ms;
    packet.discrepancy_cm = discrepancy_cm;
    packet.source = source;

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_GRIFO_GNSS_SELECT_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_GRIFO_GNSS_SELECT;
    return mavlink_finalize_message(msg, system_id, component_id, MAVLINK_MSG_ID_GRIFO_GNSS_SELECT_MIN_LEN, MAVLINK_MSG_ID_GRIFO_GNSS_SELECT_LEN, MAVLINK_MSG_ID_GRIFO_GNSS_SELECT_CRC);
}

/**
 * @brief Pack a grifo_gnss_select message
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param status MAVLink status structure
 * @param msg The MAVLink message to compress the data into
 *
 * @param time_boot_ms [ms] Tiempo desde el arranque.
 * @param source  Receptor en uso para navegar.
 * @param discrepancy_cm [cm] Distancia horizontal entre las posiciones de GPS1 y GPS2, ya corregida por la separación de las antenas. UINT32_MAX = no disponible.
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_grifo_gnss_select_pack_status(uint8_t system_id, uint8_t component_id, mavlink_status_t *_status, mavlink_message_t* msg,
                               uint32_t time_boot_ms, uint8_t source, uint32_t discrepancy_cm)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_GRIFO_GNSS_SELECT_LEN];
    _mav_put_uint32_t(buf, 0, time_boot_ms);
    _mav_put_uint32_t(buf, 4, discrepancy_cm);
    _mav_put_uint8_t(buf, 8, source);

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_GRIFO_GNSS_SELECT_LEN);
#else
    mavlink_grifo_gnss_select_t packet;
    packet.time_boot_ms = time_boot_ms;
    packet.discrepancy_cm = discrepancy_cm;
    packet.source = source;

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_GRIFO_GNSS_SELECT_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_GRIFO_GNSS_SELECT;
#if MAVLINK_CRC_EXTRA
    return mavlink_finalize_message_buffer(msg, system_id, component_id, _status, MAVLINK_MSG_ID_GRIFO_GNSS_SELECT_MIN_LEN, MAVLINK_MSG_ID_GRIFO_GNSS_SELECT_LEN, MAVLINK_MSG_ID_GRIFO_GNSS_SELECT_CRC);
#else
    return mavlink_finalize_message_buffer(msg, system_id, component_id, _status, MAVLINK_MSG_ID_GRIFO_GNSS_SELECT_MIN_LEN, MAVLINK_MSG_ID_GRIFO_GNSS_SELECT_LEN);
#endif
}

/**
 * @brief Pack a grifo_gnss_select message on a channel
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param chan The MAVLink channel this message will be sent over
 * @param msg The MAVLink message to compress the data into
 * @param time_boot_ms [ms] Tiempo desde el arranque.
 * @param source  Receptor en uso para navegar.
 * @param discrepancy_cm [cm] Distancia horizontal entre las posiciones de GPS1 y GPS2, ya corregida por la separación de las antenas. UINT32_MAX = no disponible.
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_grifo_gnss_select_pack_chan(uint8_t system_id, uint8_t component_id, uint8_t chan,
                               mavlink_message_t* msg,
                                   uint32_t time_boot_ms,uint8_t source,uint32_t discrepancy_cm)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_GRIFO_GNSS_SELECT_LEN];
    _mav_put_uint32_t(buf, 0, time_boot_ms);
    _mav_put_uint32_t(buf, 4, discrepancy_cm);
    _mav_put_uint8_t(buf, 8, source);

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_GRIFO_GNSS_SELECT_LEN);
#else
    mavlink_grifo_gnss_select_t packet;
    packet.time_boot_ms = time_boot_ms;
    packet.discrepancy_cm = discrepancy_cm;
    packet.source = source;

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_GRIFO_GNSS_SELECT_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_GRIFO_GNSS_SELECT;
    return mavlink_finalize_message_chan(msg, system_id, component_id, chan, MAVLINK_MSG_ID_GRIFO_GNSS_SELECT_MIN_LEN, MAVLINK_MSG_ID_GRIFO_GNSS_SELECT_LEN, MAVLINK_MSG_ID_GRIFO_GNSS_SELECT_CRC);
}

/**
 * @brief Encode a grifo_gnss_select struct
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param msg The MAVLink message to compress the data into
 * @param grifo_gnss_select C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_grifo_gnss_select_encode(uint8_t system_id, uint8_t component_id, mavlink_message_t* msg, const mavlink_grifo_gnss_select_t* grifo_gnss_select)
{
    return mavlink_msg_grifo_gnss_select_pack(system_id, component_id, msg, grifo_gnss_select->time_boot_ms, grifo_gnss_select->source, grifo_gnss_select->discrepancy_cm);
}

/**
 * @brief Encode a grifo_gnss_select struct on a channel
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param chan The MAVLink channel this message will be sent over
 * @param msg The MAVLink message to compress the data into
 * @param grifo_gnss_select C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_grifo_gnss_select_encode_chan(uint8_t system_id, uint8_t component_id, uint8_t chan, mavlink_message_t* msg, const mavlink_grifo_gnss_select_t* grifo_gnss_select)
{
    return mavlink_msg_grifo_gnss_select_pack_chan(system_id, component_id, chan, msg, grifo_gnss_select->time_boot_ms, grifo_gnss_select->source, grifo_gnss_select->discrepancy_cm);
}

/**
 * @brief Encode a grifo_gnss_select struct with provided status structure
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param status MAVLink status structure
 * @param msg The MAVLink message to compress the data into
 * @param grifo_gnss_select C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_grifo_gnss_select_encode_status(uint8_t system_id, uint8_t component_id, mavlink_status_t* _status, mavlink_message_t* msg, const mavlink_grifo_gnss_select_t* grifo_gnss_select)
{
    return mavlink_msg_grifo_gnss_select_pack_status(system_id, component_id, _status, msg,  grifo_gnss_select->time_boot_ms, grifo_gnss_select->source, grifo_gnss_select->discrepancy_cm);
}

/**
 * @brief Send a grifo_gnss_select message
 * @param chan MAVLink channel to send the message
 *
 * @param time_boot_ms [ms] Tiempo desde el arranque.
 * @param source  Receptor en uso para navegar.
 * @param discrepancy_cm [cm] Distancia horizontal entre las posiciones de GPS1 y GPS2, ya corregida por la separación de las antenas. UINT32_MAX = no disponible.
 */
#ifdef MAVLINK_USE_CONVENIENCE_FUNCTIONS

static inline void mavlink_msg_grifo_gnss_select_send(mavlink_channel_t chan, uint32_t time_boot_ms, uint8_t source, uint32_t discrepancy_cm)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_GRIFO_GNSS_SELECT_LEN];
    _mav_put_uint32_t(buf, 0, time_boot_ms);
    _mav_put_uint32_t(buf, 4, discrepancy_cm);
    _mav_put_uint8_t(buf, 8, source);

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_GRIFO_GNSS_SELECT, buf, MAVLINK_MSG_ID_GRIFO_GNSS_SELECT_MIN_LEN, MAVLINK_MSG_ID_GRIFO_GNSS_SELECT_LEN, MAVLINK_MSG_ID_GRIFO_GNSS_SELECT_CRC);
#else
    mavlink_grifo_gnss_select_t packet;
    packet.time_boot_ms = time_boot_ms;
    packet.discrepancy_cm = discrepancy_cm;
    packet.source = source;

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_GRIFO_GNSS_SELECT, (const char *)&packet, MAVLINK_MSG_ID_GRIFO_GNSS_SELECT_MIN_LEN, MAVLINK_MSG_ID_GRIFO_GNSS_SELECT_LEN, MAVLINK_MSG_ID_GRIFO_GNSS_SELECT_CRC);
#endif
}

/**
 * @brief Send a grifo_gnss_select message
 * @param chan MAVLink channel to send the message
 * @param struct The MAVLink struct to serialize
 */
static inline void mavlink_msg_grifo_gnss_select_send_struct(mavlink_channel_t chan, const mavlink_grifo_gnss_select_t* grifo_gnss_select)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    mavlink_msg_grifo_gnss_select_send(chan, grifo_gnss_select->time_boot_ms, grifo_gnss_select->source, grifo_gnss_select->discrepancy_cm);
#else
    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_GRIFO_GNSS_SELECT, (const char *)grifo_gnss_select, MAVLINK_MSG_ID_GRIFO_GNSS_SELECT_MIN_LEN, MAVLINK_MSG_ID_GRIFO_GNSS_SELECT_LEN, MAVLINK_MSG_ID_GRIFO_GNSS_SELECT_CRC);
#endif
}

#if MAVLINK_MSG_ID_GRIFO_GNSS_SELECT_LEN <= MAVLINK_MAX_PAYLOAD_LEN
/*
  This variant of _send() can be used to save stack space by reusing
  memory from the receive buffer.  The caller provides a
  mavlink_message_t which is the size of a full mavlink message. This
  is usually the receive buffer for the channel, and allows a reply to an
  incoming message with minimum stack space usage.
 */
static inline void mavlink_msg_grifo_gnss_select_send_buf(mavlink_message_t *msgbuf, mavlink_channel_t chan,  uint32_t time_boot_ms, uint8_t source, uint32_t discrepancy_cm)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char *buf = (char *)msgbuf;
    _mav_put_uint32_t(buf, 0, time_boot_ms);
    _mav_put_uint32_t(buf, 4, discrepancy_cm);
    _mav_put_uint8_t(buf, 8, source);

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_GRIFO_GNSS_SELECT, buf, MAVLINK_MSG_ID_GRIFO_GNSS_SELECT_MIN_LEN, MAVLINK_MSG_ID_GRIFO_GNSS_SELECT_LEN, MAVLINK_MSG_ID_GRIFO_GNSS_SELECT_CRC);
#else
    mavlink_grifo_gnss_select_t *packet = (mavlink_grifo_gnss_select_t *)msgbuf;
    packet->time_boot_ms = time_boot_ms;
    packet->discrepancy_cm = discrepancy_cm;
    packet->source = source;

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_GRIFO_GNSS_SELECT, (const char *)packet, MAVLINK_MSG_ID_GRIFO_GNSS_SELECT_MIN_LEN, MAVLINK_MSG_ID_GRIFO_GNSS_SELECT_LEN, MAVLINK_MSG_ID_GRIFO_GNSS_SELECT_CRC);
#endif
}
#endif

#endif

// MESSAGE GRIFO_GNSS_SELECT UNPACKING


/**
 * @brief Get field time_boot_ms from grifo_gnss_select message
 *
 * @return [ms] Tiempo desde el arranque.
 */
static inline uint32_t mavlink_msg_grifo_gnss_select_get_time_boot_ms(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint32_t(msg,  0);
}

/**
 * @brief Get field source from grifo_gnss_select message
 *
 * @return  Receptor en uso para navegar.
 */
static inline uint8_t mavlink_msg_grifo_gnss_select_get_source(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint8_t(msg,  8);
}

/**
 * @brief Get field discrepancy_cm from grifo_gnss_select message
 *
 * @return [cm] Distancia horizontal entre las posiciones de GPS1 y GPS2, ya corregida por la separación de las antenas. UINT32_MAX = no disponible.
 */
static inline uint32_t mavlink_msg_grifo_gnss_select_get_discrepancy_cm(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint32_t(msg,  4);
}

/**
 * @brief Decode a grifo_gnss_select message into a struct
 *
 * @param msg The message to decode
 * @param grifo_gnss_select C-struct to decode the message contents into
 */
static inline void mavlink_msg_grifo_gnss_select_decode(const mavlink_message_t* msg, mavlink_grifo_gnss_select_t* grifo_gnss_select)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    grifo_gnss_select->time_boot_ms = mavlink_msg_grifo_gnss_select_get_time_boot_ms(msg);
    grifo_gnss_select->discrepancy_cm = mavlink_msg_grifo_gnss_select_get_discrepancy_cm(msg);
    grifo_gnss_select->source = mavlink_msg_grifo_gnss_select_get_source(msg);
#else
        uint8_t len = msg->len < MAVLINK_MSG_ID_GRIFO_GNSS_SELECT_LEN? msg->len : MAVLINK_MSG_ID_GRIFO_GNSS_SELECT_LEN;
        memset(grifo_gnss_select, 0, MAVLINK_MSG_ID_GRIFO_GNSS_SELECT_LEN);
    memcpy(grifo_gnss_select, _MAV_PAYLOAD(msg), len);
#endif
}
