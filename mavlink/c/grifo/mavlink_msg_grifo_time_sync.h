#pragma once
// MESSAGE GRIFO_TIME_SYNC PACKING

#include <stdint.h>

#define MAVLINK_MSG_ID_GRIFO_TIME_SYNC 42501


typedef struct __mavlink_grifo_time_sync_t {
 uint64_t time_unix_usec; /*< [us] Hora UTC del pulso PPS (0 = sin fix).*/
 uint32_t ticks_pps; /*<  Tick (100 Hz) capturado en el flanco del PPS.*/
 uint32_t subticks_pps; /*<  Subtick (divisor de reloj dentro del tick) capturado en el flanco del PPS.*/
 uint32_t clk_hz; /*< [Hz] Frecuencia real del reloj, medida entre dos PPS. 0 = sin PPS (referencia NMEA, ~30-80 ms de retraso).*/
} mavlink_grifo_time_sync_t;

#define MAVLINK_MSG_ID_GRIFO_TIME_SYNC_LEN 20
#define MAVLINK_MSG_ID_GRIFO_TIME_SYNC_MIN_LEN 20
#define MAVLINK_MSG_ID_42501_LEN 20
#define MAVLINK_MSG_ID_42501_MIN_LEN 20

#define MAVLINK_MSG_ID_GRIFO_TIME_SYNC_CRC 60
#define MAVLINK_MSG_ID_42501_CRC 60



#if MAVLINK_COMMAND_24BIT
#define MAVLINK_MESSAGE_INFO_GRIFO_TIME_SYNC { \
    42501, \
    "GRIFO_TIME_SYNC", \
    4, \
    {  { "time_unix_usec", NULL, MAVLINK_TYPE_UINT64_T, 0, 0, offsetof(mavlink_grifo_time_sync_t, time_unix_usec) }, \
         { "ticks_pps", NULL, MAVLINK_TYPE_UINT32_T, 0, 8, offsetof(mavlink_grifo_time_sync_t, ticks_pps) }, \
         { "subticks_pps", NULL, MAVLINK_TYPE_UINT32_T, 0, 12, offsetof(mavlink_grifo_time_sync_t, subticks_pps) }, \
         { "clk_hz", NULL, MAVLINK_TYPE_UINT32_T, 0, 16, offsetof(mavlink_grifo_time_sync_t, clk_hz) }, \
         } \
}
#else
#define MAVLINK_MESSAGE_INFO_GRIFO_TIME_SYNC { \
    "GRIFO_TIME_SYNC", \
    4, \
    {  { "time_unix_usec", NULL, MAVLINK_TYPE_UINT64_T, 0, 0, offsetof(mavlink_grifo_time_sync_t, time_unix_usec) }, \
         { "ticks_pps", NULL, MAVLINK_TYPE_UINT32_T, 0, 8, offsetof(mavlink_grifo_time_sync_t, ticks_pps) }, \
         { "subticks_pps", NULL, MAVLINK_TYPE_UINT32_T, 0, 12, offsetof(mavlink_grifo_time_sync_t, subticks_pps) }, \
         { "clk_hz", NULL, MAVLINK_TYPE_UINT32_T, 0, 16, offsetof(mavlink_grifo_time_sync_t, clk_hz) }, \
         } \
}
#endif

/**
 * @brief Pack a grifo_time_sync message
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param msg The MAVLink message to compress the data into
 *
 * @param time_unix_usec [us] Hora UTC del pulso PPS (0 = sin fix).
 * @param ticks_pps  Tick (100 Hz) capturado en el flanco del PPS.
 * @param subticks_pps  Subtick (divisor de reloj dentro del tick) capturado en el flanco del PPS.
 * @param clk_hz [Hz] Frecuencia real del reloj, medida entre dos PPS. 0 = sin PPS (referencia NMEA, ~30-80 ms de retraso).
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_grifo_time_sync_pack(uint8_t system_id, uint8_t component_id, mavlink_message_t* msg,
                               uint64_t time_unix_usec, uint32_t ticks_pps, uint32_t subticks_pps, uint32_t clk_hz)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_GRIFO_TIME_SYNC_LEN];
    _mav_put_uint64_t(buf, 0, time_unix_usec);
    _mav_put_uint32_t(buf, 8, ticks_pps);
    _mav_put_uint32_t(buf, 12, subticks_pps);
    _mav_put_uint32_t(buf, 16, clk_hz);

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_GRIFO_TIME_SYNC_LEN);
#else
    mavlink_grifo_time_sync_t packet;
    packet.time_unix_usec = time_unix_usec;
    packet.ticks_pps = ticks_pps;
    packet.subticks_pps = subticks_pps;
    packet.clk_hz = clk_hz;

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_GRIFO_TIME_SYNC_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_GRIFO_TIME_SYNC;
    return mavlink_finalize_message(msg, system_id, component_id, MAVLINK_MSG_ID_GRIFO_TIME_SYNC_MIN_LEN, MAVLINK_MSG_ID_GRIFO_TIME_SYNC_LEN, MAVLINK_MSG_ID_GRIFO_TIME_SYNC_CRC);
}

/**
 * @brief Pack a grifo_time_sync message
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param status MAVLink status structure
 * @param msg The MAVLink message to compress the data into
 *
 * @param time_unix_usec [us] Hora UTC del pulso PPS (0 = sin fix).
 * @param ticks_pps  Tick (100 Hz) capturado en el flanco del PPS.
 * @param subticks_pps  Subtick (divisor de reloj dentro del tick) capturado en el flanco del PPS.
 * @param clk_hz [Hz] Frecuencia real del reloj, medida entre dos PPS. 0 = sin PPS (referencia NMEA, ~30-80 ms de retraso).
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_grifo_time_sync_pack_status(uint8_t system_id, uint8_t component_id, mavlink_status_t *_status, mavlink_message_t* msg,
                               uint64_t time_unix_usec, uint32_t ticks_pps, uint32_t subticks_pps, uint32_t clk_hz)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_GRIFO_TIME_SYNC_LEN];
    _mav_put_uint64_t(buf, 0, time_unix_usec);
    _mav_put_uint32_t(buf, 8, ticks_pps);
    _mav_put_uint32_t(buf, 12, subticks_pps);
    _mav_put_uint32_t(buf, 16, clk_hz);

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_GRIFO_TIME_SYNC_LEN);
#else
    mavlink_grifo_time_sync_t packet;
    packet.time_unix_usec = time_unix_usec;
    packet.ticks_pps = ticks_pps;
    packet.subticks_pps = subticks_pps;
    packet.clk_hz = clk_hz;

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_GRIFO_TIME_SYNC_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_GRIFO_TIME_SYNC;
#if MAVLINK_CRC_EXTRA
    return mavlink_finalize_message_buffer(msg, system_id, component_id, _status, MAVLINK_MSG_ID_GRIFO_TIME_SYNC_MIN_LEN, MAVLINK_MSG_ID_GRIFO_TIME_SYNC_LEN, MAVLINK_MSG_ID_GRIFO_TIME_SYNC_CRC);
#else
    return mavlink_finalize_message_buffer(msg, system_id, component_id, _status, MAVLINK_MSG_ID_GRIFO_TIME_SYNC_MIN_LEN, MAVLINK_MSG_ID_GRIFO_TIME_SYNC_LEN);
#endif
}

/**
 * @brief Pack a grifo_time_sync message on a channel
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param chan The MAVLink channel this message will be sent over
 * @param msg The MAVLink message to compress the data into
 * @param time_unix_usec [us] Hora UTC del pulso PPS (0 = sin fix).
 * @param ticks_pps  Tick (100 Hz) capturado en el flanco del PPS.
 * @param subticks_pps  Subtick (divisor de reloj dentro del tick) capturado en el flanco del PPS.
 * @param clk_hz [Hz] Frecuencia real del reloj, medida entre dos PPS. 0 = sin PPS (referencia NMEA, ~30-80 ms de retraso).
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_grifo_time_sync_pack_chan(uint8_t system_id, uint8_t component_id, uint8_t chan,
                               mavlink_message_t* msg,
                                   uint64_t time_unix_usec,uint32_t ticks_pps,uint32_t subticks_pps,uint32_t clk_hz)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_GRIFO_TIME_SYNC_LEN];
    _mav_put_uint64_t(buf, 0, time_unix_usec);
    _mav_put_uint32_t(buf, 8, ticks_pps);
    _mav_put_uint32_t(buf, 12, subticks_pps);
    _mav_put_uint32_t(buf, 16, clk_hz);

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_GRIFO_TIME_SYNC_LEN);
#else
    mavlink_grifo_time_sync_t packet;
    packet.time_unix_usec = time_unix_usec;
    packet.ticks_pps = ticks_pps;
    packet.subticks_pps = subticks_pps;
    packet.clk_hz = clk_hz;

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_GRIFO_TIME_SYNC_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_GRIFO_TIME_SYNC;
    return mavlink_finalize_message_chan(msg, system_id, component_id, chan, MAVLINK_MSG_ID_GRIFO_TIME_SYNC_MIN_LEN, MAVLINK_MSG_ID_GRIFO_TIME_SYNC_LEN, MAVLINK_MSG_ID_GRIFO_TIME_SYNC_CRC);
}

/**
 * @brief Encode a grifo_time_sync struct
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param msg The MAVLink message to compress the data into
 * @param grifo_time_sync C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_grifo_time_sync_encode(uint8_t system_id, uint8_t component_id, mavlink_message_t* msg, const mavlink_grifo_time_sync_t* grifo_time_sync)
{
    return mavlink_msg_grifo_time_sync_pack(system_id, component_id, msg, grifo_time_sync->time_unix_usec, grifo_time_sync->ticks_pps, grifo_time_sync->subticks_pps, grifo_time_sync->clk_hz);
}

/**
 * @brief Encode a grifo_time_sync struct on a channel
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param chan The MAVLink channel this message will be sent over
 * @param msg The MAVLink message to compress the data into
 * @param grifo_time_sync C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_grifo_time_sync_encode_chan(uint8_t system_id, uint8_t component_id, uint8_t chan, mavlink_message_t* msg, const mavlink_grifo_time_sync_t* grifo_time_sync)
{
    return mavlink_msg_grifo_time_sync_pack_chan(system_id, component_id, chan, msg, grifo_time_sync->time_unix_usec, grifo_time_sync->ticks_pps, grifo_time_sync->subticks_pps, grifo_time_sync->clk_hz);
}

/**
 * @brief Encode a grifo_time_sync struct with provided status structure
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param status MAVLink status structure
 * @param msg The MAVLink message to compress the data into
 * @param grifo_time_sync C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_grifo_time_sync_encode_status(uint8_t system_id, uint8_t component_id, mavlink_status_t* _status, mavlink_message_t* msg, const mavlink_grifo_time_sync_t* grifo_time_sync)
{
    return mavlink_msg_grifo_time_sync_pack_status(system_id, component_id, _status, msg,  grifo_time_sync->time_unix_usec, grifo_time_sync->ticks_pps, grifo_time_sync->subticks_pps, grifo_time_sync->clk_hz);
}

/**
 * @brief Send a grifo_time_sync message
 * @param chan MAVLink channel to send the message
 *
 * @param time_unix_usec [us] Hora UTC del pulso PPS (0 = sin fix).
 * @param ticks_pps  Tick (100 Hz) capturado en el flanco del PPS.
 * @param subticks_pps  Subtick (divisor de reloj dentro del tick) capturado en el flanco del PPS.
 * @param clk_hz [Hz] Frecuencia real del reloj, medida entre dos PPS. 0 = sin PPS (referencia NMEA, ~30-80 ms de retraso).
 */
#ifdef MAVLINK_USE_CONVENIENCE_FUNCTIONS

static inline void mavlink_msg_grifo_time_sync_send(mavlink_channel_t chan, uint64_t time_unix_usec, uint32_t ticks_pps, uint32_t subticks_pps, uint32_t clk_hz)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_GRIFO_TIME_SYNC_LEN];
    _mav_put_uint64_t(buf, 0, time_unix_usec);
    _mav_put_uint32_t(buf, 8, ticks_pps);
    _mav_put_uint32_t(buf, 12, subticks_pps);
    _mav_put_uint32_t(buf, 16, clk_hz);

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_GRIFO_TIME_SYNC, buf, MAVLINK_MSG_ID_GRIFO_TIME_SYNC_MIN_LEN, MAVLINK_MSG_ID_GRIFO_TIME_SYNC_LEN, MAVLINK_MSG_ID_GRIFO_TIME_SYNC_CRC);
#else
    mavlink_grifo_time_sync_t packet;
    packet.time_unix_usec = time_unix_usec;
    packet.ticks_pps = ticks_pps;
    packet.subticks_pps = subticks_pps;
    packet.clk_hz = clk_hz;

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_GRIFO_TIME_SYNC, (const char *)&packet, MAVLINK_MSG_ID_GRIFO_TIME_SYNC_MIN_LEN, MAVLINK_MSG_ID_GRIFO_TIME_SYNC_LEN, MAVLINK_MSG_ID_GRIFO_TIME_SYNC_CRC);
#endif
}

/**
 * @brief Send a grifo_time_sync message
 * @param chan MAVLink channel to send the message
 * @param struct The MAVLink struct to serialize
 */
static inline void mavlink_msg_grifo_time_sync_send_struct(mavlink_channel_t chan, const mavlink_grifo_time_sync_t* grifo_time_sync)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    mavlink_msg_grifo_time_sync_send(chan, grifo_time_sync->time_unix_usec, grifo_time_sync->ticks_pps, grifo_time_sync->subticks_pps, grifo_time_sync->clk_hz);
#else
    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_GRIFO_TIME_SYNC, (const char *)grifo_time_sync, MAVLINK_MSG_ID_GRIFO_TIME_SYNC_MIN_LEN, MAVLINK_MSG_ID_GRIFO_TIME_SYNC_LEN, MAVLINK_MSG_ID_GRIFO_TIME_SYNC_CRC);
#endif
}

#if MAVLINK_MSG_ID_GRIFO_TIME_SYNC_LEN <= MAVLINK_MAX_PAYLOAD_LEN
/*
  This variant of _send() can be used to save stack space by reusing
  memory from the receive buffer.  The caller provides a
  mavlink_message_t which is the size of a full mavlink message. This
  is usually the receive buffer for the channel, and allows a reply to an
  incoming message with minimum stack space usage.
 */
static inline void mavlink_msg_grifo_time_sync_send_buf(mavlink_message_t *msgbuf, mavlink_channel_t chan,  uint64_t time_unix_usec, uint32_t ticks_pps, uint32_t subticks_pps, uint32_t clk_hz)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char *buf = (char *)msgbuf;
    _mav_put_uint64_t(buf, 0, time_unix_usec);
    _mav_put_uint32_t(buf, 8, ticks_pps);
    _mav_put_uint32_t(buf, 12, subticks_pps);
    _mav_put_uint32_t(buf, 16, clk_hz);

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_GRIFO_TIME_SYNC, buf, MAVLINK_MSG_ID_GRIFO_TIME_SYNC_MIN_LEN, MAVLINK_MSG_ID_GRIFO_TIME_SYNC_LEN, MAVLINK_MSG_ID_GRIFO_TIME_SYNC_CRC);
#else
    mavlink_grifo_time_sync_t *packet = (mavlink_grifo_time_sync_t *)msgbuf;
    packet->time_unix_usec = time_unix_usec;
    packet->ticks_pps = ticks_pps;
    packet->subticks_pps = subticks_pps;
    packet->clk_hz = clk_hz;

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_GRIFO_TIME_SYNC, (const char *)packet, MAVLINK_MSG_ID_GRIFO_TIME_SYNC_MIN_LEN, MAVLINK_MSG_ID_GRIFO_TIME_SYNC_LEN, MAVLINK_MSG_ID_GRIFO_TIME_SYNC_CRC);
#endif
}
#endif

#endif

// MESSAGE GRIFO_TIME_SYNC UNPACKING


/**
 * @brief Get field time_unix_usec from grifo_time_sync message
 *
 * @return [us] Hora UTC del pulso PPS (0 = sin fix).
 */
static inline uint64_t mavlink_msg_grifo_time_sync_get_time_unix_usec(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint64_t(msg,  0);
}

/**
 * @brief Get field ticks_pps from grifo_time_sync message
 *
 * @return  Tick (100 Hz) capturado en el flanco del PPS.
 */
static inline uint32_t mavlink_msg_grifo_time_sync_get_ticks_pps(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint32_t(msg,  8);
}

/**
 * @brief Get field subticks_pps from grifo_time_sync message
 *
 * @return  Subtick (divisor de reloj dentro del tick) capturado en el flanco del PPS.
 */
static inline uint32_t mavlink_msg_grifo_time_sync_get_subticks_pps(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint32_t(msg,  12);
}

/**
 * @brief Get field clk_hz from grifo_time_sync message
 *
 * @return [Hz] Frecuencia real del reloj, medida entre dos PPS. 0 = sin PPS (referencia NMEA, ~30-80 ms de retraso).
 */
static inline uint32_t mavlink_msg_grifo_time_sync_get_clk_hz(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint32_t(msg,  16);
}

/**
 * @brief Decode a grifo_time_sync message into a struct
 *
 * @param msg The message to decode
 * @param grifo_time_sync C-struct to decode the message contents into
 */
static inline void mavlink_msg_grifo_time_sync_decode(const mavlink_message_t* msg, mavlink_grifo_time_sync_t* grifo_time_sync)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    grifo_time_sync->time_unix_usec = mavlink_msg_grifo_time_sync_get_time_unix_usec(msg);
    grifo_time_sync->ticks_pps = mavlink_msg_grifo_time_sync_get_ticks_pps(msg);
    grifo_time_sync->subticks_pps = mavlink_msg_grifo_time_sync_get_subticks_pps(msg);
    grifo_time_sync->clk_hz = mavlink_msg_grifo_time_sync_get_clk_hz(msg);
#else
        uint8_t len = msg->len < MAVLINK_MSG_ID_GRIFO_TIME_SYNC_LEN? msg->len : MAVLINK_MSG_ID_GRIFO_TIME_SYNC_LEN;
        memset(grifo_time_sync, 0, MAVLINK_MSG_ID_GRIFO_TIME_SYNC_LEN);
    memcpy(grifo_time_sync, _MAV_PAYLOAD(msg), len);
#endif
}
