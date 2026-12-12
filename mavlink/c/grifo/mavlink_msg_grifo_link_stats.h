#pragma once
// MESSAGE GRIFO_LINK_STATS PACKING

#include <stdint.h>

#define MAVLINK_MSG_ID_GRIFO_LINK_STATS 42505


typedef struct __mavlink_grifo_link_stats_t {
 uint32_t time_boot_ms; /*< [ms] Tiempo desde el arranque.*/
 uint32_t rx_packets; /*<  Paquetes MAVLink válidos recibidos de la GCS.*/
 uint32_t rx_lost; /*<  Paquetes perdidos de la GCS (saltos en el número de secuencia).*/
 uint16_t rx_crc_errors; /*<  Paquetes descartados por CRC incorrecto.*/
 uint16_t uart_overruns; /*<  Desbordes del FIFO de la UART del datalink.*/
 uint16_t tx_dropped; /*<  Mensajes que el vehículo no pudo enviar (buffer de salida lleno).*/
 uint8_t tx_buffer_peak; /*< [%] Ocupación máxima del buffer de salida en el último segundo.*/
} mavlink_grifo_link_stats_t;

#define MAVLINK_MSG_ID_GRIFO_LINK_STATS_LEN 19
#define MAVLINK_MSG_ID_GRIFO_LINK_STATS_MIN_LEN 19
#define MAVLINK_MSG_ID_42505_LEN 19
#define MAVLINK_MSG_ID_42505_MIN_LEN 19

#define MAVLINK_MSG_ID_GRIFO_LINK_STATS_CRC 25
#define MAVLINK_MSG_ID_42505_CRC 25



#if MAVLINK_COMMAND_24BIT
#define MAVLINK_MESSAGE_INFO_GRIFO_LINK_STATS { \
    42505, \
    "GRIFO_LINK_STATS", \
    7, \
    {  { "time_boot_ms", NULL, MAVLINK_TYPE_UINT32_T, 0, 0, offsetof(mavlink_grifo_link_stats_t, time_boot_ms) }, \
         { "rx_packets", NULL, MAVLINK_TYPE_UINT32_T, 0, 4, offsetof(mavlink_grifo_link_stats_t, rx_packets) }, \
         { "rx_lost", NULL, MAVLINK_TYPE_UINT32_T, 0, 8, offsetof(mavlink_grifo_link_stats_t, rx_lost) }, \
         { "rx_crc_errors", NULL, MAVLINK_TYPE_UINT16_T, 0, 12, offsetof(mavlink_grifo_link_stats_t, rx_crc_errors) }, \
         { "uart_overruns", NULL, MAVLINK_TYPE_UINT16_T, 0, 14, offsetof(mavlink_grifo_link_stats_t, uart_overruns) }, \
         { "tx_dropped", NULL, MAVLINK_TYPE_UINT16_T, 0, 16, offsetof(mavlink_grifo_link_stats_t, tx_dropped) }, \
         { "tx_buffer_peak", NULL, MAVLINK_TYPE_UINT8_T, 0, 18, offsetof(mavlink_grifo_link_stats_t, tx_buffer_peak) }, \
         } \
}
#else
#define MAVLINK_MESSAGE_INFO_GRIFO_LINK_STATS { \
    "GRIFO_LINK_STATS", \
    7, \
    {  { "time_boot_ms", NULL, MAVLINK_TYPE_UINT32_T, 0, 0, offsetof(mavlink_grifo_link_stats_t, time_boot_ms) }, \
         { "rx_packets", NULL, MAVLINK_TYPE_UINT32_T, 0, 4, offsetof(mavlink_grifo_link_stats_t, rx_packets) }, \
         { "rx_lost", NULL, MAVLINK_TYPE_UINT32_T, 0, 8, offsetof(mavlink_grifo_link_stats_t, rx_lost) }, \
         { "rx_crc_errors", NULL, MAVLINK_TYPE_UINT16_T, 0, 12, offsetof(mavlink_grifo_link_stats_t, rx_crc_errors) }, \
         { "uart_overruns", NULL, MAVLINK_TYPE_UINT16_T, 0, 14, offsetof(mavlink_grifo_link_stats_t, uart_overruns) }, \
         { "tx_dropped", NULL, MAVLINK_TYPE_UINT16_T, 0, 16, offsetof(mavlink_grifo_link_stats_t, tx_dropped) }, \
         { "tx_buffer_peak", NULL, MAVLINK_TYPE_UINT8_T, 0, 18, offsetof(mavlink_grifo_link_stats_t, tx_buffer_peak) }, \
         } \
}
#endif

/**
 * @brief Pack a grifo_link_stats message
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param msg The MAVLink message to compress the data into
 *
 * @param time_boot_ms [ms] Tiempo desde el arranque.
 * @param rx_packets  Paquetes MAVLink válidos recibidos de la GCS.
 * @param rx_lost  Paquetes perdidos de la GCS (saltos en el número de secuencia).
 * @param rx_crc_errors  Paquetes descartados por CRC incorrecto.
 * @param uart_overruns  Desbordes del FIFO de la UART del datalink.
 * @param tx_dropped  Mensajes que el vehículo no pudo enviar (buffer de salida lleno).
 * @param tx_buffer_peak [%] Ocupación máxima del buffer de salida en el último segundo.
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_grifo_link_stats_pack(uint8_t system_id, uint8_t component_id, mavlink_message_t* msg,
                               uint32_t time_boot_ms, uint32_t rx_packets, uint32_t rx_lost, uint16_t rx_crc_errors, uint16_t uart_overruns, uint16_t tx_dropped, uint8_t tx_buffer_peak)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_GRIFO_LINK_STATS_LEN];
    _mav_put_uint32_t(buf, 0, time_boot_ms);
    _mav_put_uint32_t(buf, 4, rx_packets);
    _mav_put_uint32_t(buf, 8, rx_lost);
    _mav_put_uint16_t(buf, 12, rx_crc_errors);
    _mav_put_uint16_t(buf, 14, uart_overruns);
    _mav_put_uint16_t(buf, 16, tx_dropped);
    _mav_put_uint8_t(buf, 18, tx_buffer_peak);

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_GRIFO_LINK_STATS_LEN);
#else
    mavlink_grifo_link_stats_t packet;
    packet.time_boot_ms = time_boot_ms;
    packet.rx_packets = rx_packets;
    packet.rx_lost = rx_lost;
    packet.rx_crc_errors = rx_crc_errors;
    packet.uart_overruns = uart_overruns;
    packet.tx_dropped = tx_dropped;
    packet.tx_buffer_peak = tx_buffer_peak;

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_GRIFO_LINK_STATS_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_GRIFO_LINK_STATS;
    return mavlink_finalize_message(msg, system_id, component_id, MAVLINK_MSG_ID_GRIFO_LINK_STATS_MIN_LEN, MAVLINK_MSG_ID_GRIFO_LINK_STATS_LEN, MAVLINK_MSG_ID_GRIFO_LINK_STATS_CRC);
}

/**
 * @brief Pack a grifo_link_stats message
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param status MAVLink status structure
 * @param msg The MAVLink message to compress the data into
 *
 * @param time_boot_ms [ms] Tiempo desde el arranque.
 * @param rx_packets  Paquetes MAVLink válidos recibidos de la GCS.
 * @param rx_lost  Paquetes perdidos de la GCS (saltos en el número de secuencia).
 * @param rx_crc_errors  Paquetes descartados por CRC incorrecto.
 * @param uart_overruns  Desbordes del FIFO de la UART del datalink.
 * @param tx_dropped  Mensajes que el vehículo no pudo enviar (buffer de salida lleno).
 * @param tx_buffer_peak [%] Ocupación máxima del buffer de salida en el último segundo.
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_grifo_link_stats_pack_status(uint8_t system_id, uint8_t component_id, mavlink_status_t *_status, mavlink_message_t* msg,
                               uint32_t time_boot_ms, uint32_t rx_packets, uint32_t rx_lost, uint16_t rx_crc_errors, uint16_t uart_overruns, uint16_t tx_dropped, uint8_t tx_buffer_peak)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_GRIFO_LINK_STATS_LEN];
    _mav_put_uint32_t(buf, 0, time_boot_ms);
    _mav_put_uint32_t(buf, 4, rx_packets);
    _mav_put_uint32_t(buf, 8, rx_lost);
    _mav_put_uint16_t(buf, 12, rx_crc_errors);
    _mav_put_uint16_t(buf, 14, uart_overruns);
    _mav_put_uint16_t(buf, 16, tx_dropped);
    _mav_put_uint8_t(buf, 18, tx_buffer_peak);

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_GRIFO_LINK_STATS_LEN);
#else
    mavlink_grifo_link_stats_t packet;
    packet.time_boot_ms = time_boot_ms;
    packet.rx_packets = rx_packets;
    packet.rx_lost = rx_lost;
    packet.rx_crc_errors = rx_crc_errors;
    packet.uart_overruns = uart_overruns;
    packet.tx_dropped = tx_dropped;
    packet.tx_buffer_peak = tx_buffer_peak;

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_GRIFO_LINK_STATS_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_GRIFO_LINK_STATS;
#if MAVLINK_CRC_EXTRA
    return mavlink_finalize_message_buffer(msg, system_id, component_id, _status, MAVLINK_MSG_ID_GRIFO_LINK_STATS_MIN_LEN, MAVLINK_MSG_ID_GRIFO_LINK_STATS_LEN, MAVLINK_MSG_ID_GRIFO_LINK_STATS_CRC);
#else
    return mavlink_finalize_message_buffer(msg, system_id, component_id, _status, MAVLINK_MSG_ID_GRIFO_LINK_STATS_MIN_LEN, MAVLINK_MSG_ID_GRIFO_LINK_STATS_LEN);
#endif
}

/**
 * @brief Pack a grifo_link_stats message on a channel
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param chan The MAVLink channel this message will be sent over
 * @param msg The MAVLink message to compress the data into
 * @param time_boot_ms [ms] Tiempo desde el arranque.
 * @param rx_packets  Paquetes MAVLink válidos recibidos de la GCS.
 * @param rx_lost  Paquetes perdidos de la GCS (saltos en el número de secuencia).
 * @param rx_crc_errors  Paquetes descartados por CRC incorrecto.
 * @param uart_overruns  Desbordes del FIFO de la UART del datalink.
 * @param tx_dropped  Mensajes que el vehículo no pudo enviar (buffer de salida lleno).
 * @param tx_buffer_peak [%] Ocupación máxima del buffer de salida en el último segundo.
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_grifo_link_stats_pack_chan(uint8_t system_id, uint8_t component_id, uint8_t chan,
                               mavlink_message_t* msg,
                                   uint32_t time_boot_ms,uint32_t rx_packets,uint32_t rx_lost,uint16_t rx_crc_errors,uint16_t uart_overruns,uint16_t tx_dropped,uint8_t tx_buffer_peak)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_GRIFO_LINK_STATS_LEN];
    _mav_put_uint32_t(buf, 0, time_boot_ms);
    _mav_put_uint32_t(buf, 4, rx_packets);
    _mav_put_uint32_t(buf, 8, rx_lost);
    _mav_put_uint16_t(buf, 12, rx_crc_errors);
    _mav_put_uint16_t(buf, 14, uart_overruns);
    _mav_put_uint16_t(buf, 16, tx_dropped);
    _mav_put_uint8_t(buf, 18, tx_buffer_peak);

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_GRIFO_LINK_STATS_LEN);
#else
    mavlink_grifo_link_stats_t packet;
    packet.time_boot_ms = time_boot_ms;
    packet.rx_packets = rx_packets;
    packet.rx_lost = rx_lost;
    packet.rx_crc_errors = rx_crc_errors;
    packet.uart_overruns = uart_overruns;
    packet.tx_dropped = tx_dropped;
    packet.tx_buffer_peak = tx_buffer_peak;

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_GRIFO_LINK_STATS_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_GRIFO_LINK_STATS;
    return mavlink_finalize_message_chan(msg, system_id, component_id, chan, MAVLINK_MSG_ID_GRIFO_LINK_STATS_MIN_LEN, MAVLINK_MSG_ID_GRIFO_LINK_STATS_LEN, MAVLINK_MSG_ID_GRIFO_LINK_STATS_CRC);
}

/**
 * @brief Encode a grifo_link_stats struct
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param msg The MAVLink message to compress the data into
 * @param grifo_link_stats C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_grifo_link_stats_encode(uint8_t system_id, uint8_t component_id, mavlink_message_t* msg, const mavlink_grifo_link_stats_t* grifo_link_stats)
{
    return mavlink_msg_grifo_link_stats_pack(system_id, component_id, msg, grifo_link_stats->time_boot_ms, grifo_link_stats->rx_packets, grifo_link_stats->rx_lost, grifo_link_stats->rx_crc_errors, grifo_link_stats->uart_overruns, grifo_link_stats->tx_dropped, grifo_link_stats->tx_buffer_peak);
}

/**
 * @brief Encode a grifo_link_stats struct on a channel
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param chan The MAVLink channel this message will be sent over
 * @param msg The MAVLink message to compress the data into
 * @param grifo_link_stats C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_grifo_link_stats_encode_chan(uint8_t system_id, uint8_t component_id, uint8_t chan, mavlink_message_t* msg, const mavlink_grifo_link_stats_t* grifo_link_stats)
{
    return mavlink_msg_grifo_link_stats_pack_chan(system_id, component_id, chan, msg, grifo_link_stats->time_boot_ms, grifo_link_stats->rx_packets, grifo_link_stats->rx_lost, grifo_link_stats->rx_crc_errors, grifo_link_stats->uart_overruns, grifo_link_stats->tx_dropped, grifo_link_stats->tx_buffer_peak);
}

/**
 * @brief Encode a grifo_link_stats struct with provided status structure
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param status MAVLink status structure
 * @param msg The MAVLink message to compress the data into
 * @param grifo_link_stats C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_grifo_link_stats_encode_status(uint8_t system_id, uint8_t component_id, mavlink_status_t* _status, mavlink_message_t* msg, const mavlink_grifo_link_stats_t* grifo_link_stats)
{
    return mavlink_msg_grifo_link_stats_pack_status(system_id, component_id, _status, msg,  grifo_link_stats->time_boot_ms, grifo_link_stats->rx_packets, grifo_link_stats->rx_lost, grifo_link_stats->rx_crc_errors, grifo_link_stats->uart_overruns, grifo_link_stats->tx_dropped, grifo_link_stats->tx_buffer_peak);
}

/**
 * @brief Send a grifo_link_stats message
 * @param chan MAVLink channel to send the message
 *
 * @param time_boot_ms [ms] Tiempo desde el arranque.
 * @param rx_packets  Paquetes MAVLink válidos recibidos de la GCS.
 * @param rx_lost  Paquetes perdidos de la GCS (saltos en el número de secuencia).
 * @param rx_crc_errors  Paquetes descartados por CRC incorrecto.
 * @param uart_overruns  Desbordes del FIFO de la UART del datalink.
 * @param tx_dropped  Mensajes que el vehículo no pudo enviar (buffer de salida lleno).
 * @param tx_buffer_peak [%] Ocupación máxima del buffer de salida en el último segundo.
 */
#ifdef MAVLINK_USE_CONVENIENCE_FUNCTIONS

static inline void mavlink_msg_grifo_link_stats_send(mavlink_channel_t chan, uint32_t time_boot_ms, uint32_t rx_packets, uint32_t rx_lost, uint16_t rx_crc_errors, uint16_t uart_overruns, uint16_t tx_dropped, uint8_t tx_buffer_peak)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_GRIFO_LINK_STATS_LEN];
    _mav_put_uint32_t(buf, 0, time_boot_ms);
    _mav_put_uint32_t(buf, 4, rx_packets);
    _mav_put_uint32_t(buf, 8, rx_lost);
    _mav_put_uint16_t(buf, 12, rx_crc_errors);
    _mav_put_uint16_t(buf, 14, uart_overruns);
    _mav_put_uint16_t(buf, 16, tx_dropped);
    _mav_put_uint8_t(buf, 18, tx_buffer_peak);

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_GRIFO_LINK_STATS, buf, MAVLINK_MSG_ID_GRIFO_LINK_STATS_MIN_LEN, MAVLINK_MSG_ID_GRIFO_LINK_STATS_LEN, MAVLINK_MSG_ID_GRIFO_LINK_STATS_CRC);
#else
    mavlink_grifo_link_stats_t packet;
    packet.time_boot_ms = time_boot_ms;
    packet.rx_packets = rx_packets;
    packet.rx_lost = rx_lost;
    packet.rx_crc_errors = rx_crc_errors;
    packet.uart_overruns = uart_overruns;
    packet.tx_dropped = tx_dropped;
    packet.tx_buffer_peak = tx_buffer_peak;

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_GRIFO_LINK_STATS, (const char *)&packet, MAVLINK_MSG_ID_GRIFO_LINK_STATS_MIN_LEN, MAVLINK_MSG_ID_GRIFO_LINK_STATS_LEN, MAVLINK_MSG_ID_GRIFO_LINK_STATS_CRC);
#endif
}

/**
 * @brief Send a grifo_link_stats message
 * @param chan MAVLink channel to send the message
 * @param struct The MAVLink struct to serialize
 */
static inline void mavlink_msg_grifo_link_stats_send_struct(mavlink_channel_t chan, const mavlink_grifo_link_stats_t* grifo_link_stats)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    mavlink_msg_grifo_link_stats_send(chan, grifo_link_stats->time_boot_ms, grifo_link_stats->rx_packets, grifo_link_stats->rx_lost, grifo_link_stats->rx_crc_errors, grifo_link_stats->uart_overruns, grifo_link_stats->tx_dropped, grifo_link_stats->tx_buffer_peak);
#else
    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_GRIFO_LINK_STATS, (const char *)grifo_link_stats, MAVLINK_MSG_ID_GRIFO_LINK_STATS_MIN_LEN, MAVLINK_MSG_ID_GRIFO_LINK_STATS_LEN, MAVLINK_MSG_ID_GRIFO_LINK_STATS_CRC);
#endif
}

#if MAVLINK_MSG_ID_GRIFO_LINK_STATS_LEN <= MAVLINK_MAX_PAYLOAD_LEN
/*
  This variant of _send() can be used to save stack space by reusing
  memory from the receive buffer.  The caller provides a
  mavlink_message_t which is the size of a full mavlink message. This
  is usually the receive buffer for the channel, and allows a reply to an
  incoming message with minimum stack space usage.
 */
static inline void mavlink_msg_grifo_link_stats_send_buf(mavlink_message_t *msgbuf, mavlink_channel_t chan,  uint32_t time_boot_ms, uint32_t rx_packets, uint32_t rx_lost, uint16_t rx_crc_errors, uint16_t uart_overruns, uint16_t tx_dropped, uint8_t tx_buffer_peak)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char *buf = (char *)msgbuf;
    _mav_put_uint32_t(buf, 0, time_boot_ms);
    _mav_put_uint32_t(buf, 4, rx_packets);
    _mav_put_uint32_t(buf, 8, rx_lost);
    _mav_put_uint16_t(buf, 12, rx_crc_errors);
    _mav_put_uint16_t(buf, 14, uart_overruns);
    _mav_put_uint16_t(buf, 16, tx_dropped);
    _mav_put_uint8_t(buf, 18, tx_buffer_peak);

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_GRIFO_LINK_STATS, buf, MAVLINK_MSG_ID_GRIFO_LINK_STATS_MIN_LEN, MAVLINK_MSG_ID_GRIFO_LINK_STATS_LEN, MAVLINK_MSG_ID_GRIFO_LINK_STATS_CRC);
#else
    mavlink_grifo_link_stats_t *packet = (mavlink_grifo_link_stats_t *)msgbuf;
    packet->time_boot_ms = time_boot_ms;
    packet->rx_packets = rx_packets;
    packet->rx_lost = rx_lost;
    packet->rx_crc_errors = rx_crc_errors;
    packet->uart_overruns = uart_overruns;
    packet->tx_dropped = tx_dropped;
    packet->tx_buffer_peak = tx_buffer_peak;

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_GRIFO_LINK_STATS, (const char *)packet, MAVLINK_MSG_ID_GRIFO_LINK_STATS_MIN_LEN, MAVLINK_MSG_ID_GRIFO_LINK_STATS_LEN, MAVLINK_MSG_ID_GRIFO_LINK_STATS_CRC);
#endif
}
#endif

#endif

// MESSAGE GRIFO_LINK_STATS UNPACKING


/**
 * @brief Get field time_boot_ms from grifo_link_stats message
 *
 * @return [ms] Tiempo desde el arranque.
 */
static inline uint32_t mavlink_msg_grifo_link_stats_get_time_boot_ms(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint32_t(msg,  0);
}

/**
 * @brief Get field rx_packets from grifo_link_stats message
 *
 * @return  Paquetes MAVLink válidos recibidos de la GCS.
 */
static inline uint32_t mavlink_msg_grifo_link_stats_get_rx_packets(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint32_t(msg,  4);
}

/**
 * @brief Get field rx_lost from grifo_link_stats message
 *
 * @return  Paquetes perdidos de la GCS (saltos en el número de secuencia).
 */
static inline uint32_t mavlink_msg_grifo_link_stats_get_rx_lost(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint32_t(msg,  8);
}

/**
 * @brief Get field rx_crc_errors from grifo_link_stats message
 *
 * @return  Paquetes descartados por CRC incorrecto.
 */
static inline uint16_t mavlink_msg_grifo_link_stats_get_rx_crc_errors(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint16_t(msg,  12);
}

/**
 * @brief Get field uart_overruns from grifo_link_stats message
 *
 * @return  Desbordes del FIFO de la UART del datalink.
 */
static inline uint16_t mavlink_msg_grifo_link_stats_get_uart_overruns(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint16_t(msg,  14);
}

/**
 * @brief Get field tx_dropped from grifo_link_stats message
 *
 * @return  Mensajes que el vehículo no pudo enviar (buffer de salida lleno).
 */
static inline uint16_t mavlink_msg_grifo_link_stats_get_tx_dropped(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint16_t(msg,  16);
}

/**
 * @brief Get field tx_buffer_peak from grifo_link_stats message
 *
 * @return [%] Ocupación máxima del buffer de salida en el último segundo.
 */
static inline uint8_t mavlink_msg_grifo_link_stats_get_tx_buffer_peak(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint8_t(msg,  18);
}

/**
 * @brief Decode a grifo_link_stats message into a struct
 *
 * @param msg The message to decode
 * @param grifo_link_stats C-struct to decode the message contents into
 */
static inline void mavlink_msg_grifo_link_stats_decode(const mavlink_message_t* msg, mavlink_grifo_link_stats_t* grifo_link_stats)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    grifo_link_stats->time_boot_ms = mavlink_msg_grifo_link_stats_get_time_boot_ms(msg);
    grifo_link_stats->rx_packets = mavlink_msg_grifo_link_stats_get_rx_packets(msg);
    grifo_link_stats->rx_lost = mavlink_msg_grifo_link_stats_get_rx_lost(msg);
    grifo_link_stats->rx_crc_errors = mavlink_msg_grifo_link_stats_get_rx_crc_errors(msg);
    grifo_link_stats->uart_overruns = mavlink_msg_grifo_link_stats_get_uart_overruns(msg);
    grifo_link_stats->tx_dropped = mavlink_msg_grifo_link_stats_get_tx_dropped(msg);
    grifo_link_stats->tx_buffer_peak = mavlink_msg_grifo_link_stats_get_tx_buffer_peak(msg);
#else
        uint8_t len = msg->len < MAVLINK_MSG_ID_GRIFO_LINK_STATS_LEN? msg->len : MAVLINK_MSG_ID_GRIFO_LINK_STATS_LEN;
        memset(grifo_link_stats, 0, MAVLINK_MSG_ID_GRIFO_LINK_STATS_LEN);
    memcpy(grifo_link_stats, _MAV_PAYLOAD(msg), len);
#endif
}
