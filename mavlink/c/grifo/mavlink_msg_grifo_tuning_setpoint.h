#pragma once
// MESSAGE GRIFO_TUNING_SETPOINT PACKING

#include <stdint.h>

#define MAVLINK_MSG_ID_GRIFO_TUNING_SETPOINT 42508


typedef struct __mavlink_grifo_tuning_setpoint_t {
 float reference; /*<  Consigna, en las unidades del lazo (m/s, deg o deg/s).*/
 float aux; /*< [m/s] Velocidad de avance durante las pruebas de dirección del UGV (rumbo / guiñada). 0 en los demás lazos.*/
 uint16_t test_id; /*<  Número de prueba de GRIFO (1..65535). El vehículo lo escribe en el log de la SD para encontrar la prueba después.*/
 uint16_t seq; /*<  Contador de consignas dentro de la prueba (para detectar pérdidas).*/
 uint8_t target_system; /*<  ID de sistema del vehículo.*/
 uint8_t target_component; /*<  ID de componente del vehículo.*/
 uint8_t loop; /*<  Lazo que recibe la consigna (255 = fin del bypass).*/
} mavlink_grifo_tuning_setpoint_t;

#define MAVLINK_MSG_ID_GRIFO_TUNING_SETPOINT_LEN 15
#define MAVLINK_MSG_ID_GRIFO_TUNING_SETPOINT_MIN_LEN 15
#define MAVLINK_MSG_ID_42508_LEN 15
#define MAVLINK_MSG_ID_42508_MIN_LEN 15

#define MAVLINK_MSG_ID_GRIFO_TUNING_SETPOINT_CRC 160
#define MAVLINK_MSG_ID_42508_CRC 160



#if MAVLINK_COMMAND_24BIT
#define MAVLINK_MESSAGE_INFO_GRIFO_TUNING_SETPOINT { \
    42508, \
    "GRIFO_TUNING_SETPOINT", \
    7, \
    {  { "target_system", NULL, MAVLINK_TYPE_UINT8_T, 0, 12, offsetof(mavlink_grifo_tuning_setpoint_t, target_system) }, \
         { "target_component", NULL, MAVLINK_TYPE_UINT8_T, 0, 13, offsetof(mavlink_grifo_tuning_setpoint_t, target_component) }, \
         { "test_id", NULL, MAVLINK_TYPE_UINT16_T, 0, 8, offsetof(mavlink_grifo_tuning_setpoint_t, test_id) }, \
         { "seq", NULL, MAVLINK_TYPE_UINT16_T, 0, 10, offsetof(mavlink_grifo_tuning_setpoint_t, seq) }, \
         { "loop", NULL, MAVLINK_TYPE_UINT8_T, 0, 14, offsetof(mavlink_grifo_tuning_setpoint_t, loop) }, \
         { "reference", NULL, MAVLINK_TYPE_FLOAT, 0, 0, offsetof(mavlink_grifo_tuning_setpoint_t, reference) }, \
         { "aux", NULL, MAVLINK_TYPE_FLOAT, 0, 4, offsetof(mavlink_grifo_tuning_setpoint_t, aux) }, \
         } \
}
#else
#define MAVLINK_MESSAGE_INFO_GRIFO_TUNING_SETPOINT { \
    "GRIFO_TUNING_SETPOINT", \
    7, \
    {  { "target_system", NULL, MAVLINK_TYPE_UINT8_T, 0, 12, offsetof(mavlink_grifo_tuning_setpoint_t, target_system) }, \
         { "target_component", NULL, MAVLINK_TYPE_UINT8_T, 0, 13, offsetof(mavlink_grifo_tuning_setpoint_t, target_component) }, \
         { "test_id", NULL, MAVLINK_TYPE_UINT16_T, 0, 8, offsetof(mavlink_grifo_tuning_setpoint_t, test_id) }, \
         { "seq", NULL, MAVLINK_TYPE_UINT16_T, 0, 10, offsetof(mavlink_grifo_tuning_setpoint_t, seq) }, \
         { "loop", NULL, MAVLINK_TYPE_UINT8_T, 0, 14, offsetof(mavlink_grifo_tuning_setpoint_t, loop) }, \
         { "reference", NULL, MAVLINK_TYPE_FLOAT, 0, 0, offsetof(mavlink_grifo_tuning_setpoint_t, reference) }, \
         { "aux", NULL, MAVLINK_TYPE_FLOAT, 0, 4, offsetof(mavlink_grifo_tuning_setpoint_t, aux) }, \
         } \
}
#endif

/**
 * @brief Pack a grifo_tuning_setpoint message
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param msg The MAVLink message to compress the data into
 *
 * @param target_system  ID de sistema del vehículo.
 * @param target_component  ID de componente del vehículo.
 * @param test_id  Número de prueba de GRIFO (1..65535). El vehículo lo escribe en el log de la SD para encontrar la prueba después.
 * @param seq  Contador de consignas dentro de la prueba (para detectar pérdidas).
 * @param loop  Lazo que recibe la consigna (255 = fin del bypass).
 * @param reference  Consigna, en las unidades del lazo (m/s, deg o deg/s).
 * @param aux [m/s] Velocidad de avance durante las pruebas de dirección del UGV (rumbo / guiñada). 0 en los demás lazos.
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_grifo_tuning_setpoint_pack(uint8_t system_id, uint8_t component_id, mavlink_message_t* msg,
                               uint8_t target_system, uint8_t target_component, uint16_t test_id, uint16_t seq, uint8_t loop, float reference, float aux)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_GRIFO_TUNING_SETPOINT_LEN];
    _mav_put_float(buf, 0, reference);
    _mav_put_float(buf, 4, aux);
    _mav_put_uint16_t(buf, 8, test_id);
    _mav_put_uint16_t(buf, 10, seq);
    _mav_put_uint8_t(buf, 12, target_system);
    _mav_put_uint8_t(buf, 13, target_component);
    _mav_put_uint8_t(buf, 14, loop);

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_GRIFO_TUNING_SETPOINT_LEN);
#else
    mavlink_grifo_tuning_setpoint_t packet;
    packet.reference = reference;
    packet.aux = aux;
    packet.test_id = test_id;
    packet.seq = seq;
    packet.target_system = target_system;
    packet.target_component = target_component;
    packet.loop = loop;

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_GRIFO_TUNING_SETPOINT_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_GRIFO_TUNING_SETPOINT;
    return mavlink_finalize_message(msg, system_id, component_id, MAVLINK_MSG_ID_GRIFO_TUNING_SETPOINT_MIN_LEN, MAVLINK_MSG_ID_GRIFO_TUNING_SETPOINT_LEN, MAVLINK_MSG_ID_GRIFO_TUNING_SETPOINT_CRC);
}

/**
 * @brief Pack a grifo_tuning_setpoint message
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param status MAVLink status structure
 * @param msg The MAVLink message to compress the data into
 *
 * @param target_system  ID de sistema del vehículo.
 * @param target_component  ID de componente del vehículo.
 * @param test_id  Número de prueba de GRIFO (1..65535). El vehículo lo escribe en el log de la SD para encontrar la prueba después.
 * @param seq  Contador de consignas dentro de la prueba (para detectar pérdidas).
 * @param loop  Lazo que recibe la consigna (255 = fin del bypass).
 * @param reference  Consigna, en las unidades del lazo (m/s, deg o deg/s).
 * @param aux [m/s] Velocidad de avance durante las pruebas de dirección del UGV (rumbo / guiñada). 0 en los demás lazos.
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_grifo_tuning_setpoint_pack_status(uint8_t system_id, uint8_t component_id, mavlink_status_t *_status, mavlink_message_t* msg,
                               uint8_t target_system, uint8_t target_component, uint16_t test_id, uint16_t seq, uint8_t loop, float reference, float aux)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_GRIFO_TUNING_SETPOINT_LEN];
    _mav_put_float(buf, 0, reference);
    _mav_put_float(buf, 4, aux);
    _mav_put_uint16_t(buf, 8, test_id);
    _mav_put_uint16_t(buf, 10, seq);
    _mav_put_uint8_t(buf, 12, target_system);
    _mav_put_uint8_t(buf, 13, target_component);
    _mav_put_uint8_t(buf, 14, loop);

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_GRIFO_TUNING_SETPOINT_LEN);
#else
    mavlink_grifo_tuning_setpoint_t packet;
    packet.reference = reference;
    packet.aux = aux;
    packet.test_id = test_id;
    packet.seq = seq;
    packet.target_system = target_system;
    packet.target_component = target_component;
    packet.loop = loop;

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_GRIFO_TUNING_SETPOINT_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_GRIFO_TUNING_SETPOINT;
#if MAVLINK_CRC_EXTRA
    return mavlink_finalize_message_buffer(msg, system_id, component_id, _status, MAVLINK_MSG_ID_GRIFO_TUNING_SETPOINT_MIN_LEN, MAVLINK_MSG_ID_GRIFO_TUNING_SETPOINT_LEN, MAVLINK_MSG_ID_GRIFO_TUNING_SETPOINT_CRC);
#else
    return mavlink_finalize_message_buffer(msg, system_id, component_id, _status, MAVLINK_MSG_ID_GRIFO_TUNING_SETPOINT_MIN_LEN, MAVLINK_MSG_ID_GRIFO_TUNING_SETPOINT_LEN);
#endif
}

/**
 * @brief Pack a grifo_tuning_setpoint message on a channel
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param chan The MAVLink channel this message will be sent over
 * @param msg The MAVLink message to compress the data into
 * @param target_system  ID de sistema del vehículo.
 * @param target_component  ID de componente del vehículo.
 * @param test_id  Número de prueba de GRIFO (1..65535). El vehículo lo escribe en el log de la SD para encontrar la prueba después.
 * @param seq  Contador de consignas dentro de la prueba (para detectar pérdidas).
 * @param loop  Lazo que recibe la consigna (255 = fin del bypass).
 * @param reference  Consigna, en las unidades del lazo (m/s, deg o deg/s).
 * @param aux [m/s] Velocidad de avance durante las pruebas de dirección del UGV (rumbo / guiñada). 0 en los demás lazos.
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_grifo_tuning_setpoint_pack_chan(uint8_t system_id, uint8_t component_id, uint8_t chan,
                               mavlink_message_t* msg,
                                   uint8_t target_system,uint8_t target_component,uint16_t test_id,uint16_t seq,uint8_t loop,float reference,float aux)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_GRIFO_TUNING_SETPOINT_LEN];
    _mav_put_float(buf, 0, reference);
    _mav_put_float(buf, 4, aux);
    _mav_put_uint16_t(buf, 8, test_id);
    _mav_put_uint16_t(buf, 10, seq);
    _mav_put_uint8_t(buf, 12, target_system);
    _mav_put_uint8_t(buf, 13, target_component);
    _mav_put_uint8_t(buf, 14, loop);

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_GRIFO_TUNING_SETPOINT_LEN);
#else
    mavlink_grifo_tuning_setpoint_t packet;
    packet.reference = reference;
    packet.aux = aux;
    packet.test_id = test_id;
    packet.seq = seq;
    packet.target_system = target_system;
    packet.target_component = target_component;
    packet.loop = loop;

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_GRIFO_TUNING_SETPOINT_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_GRIFO_TUNING_SETPOINT;
    return mavlink_finalize_message_chan(msg, system_id, component_id, chan, MAVLINK_MSG_ID_GRIFO_TUNING_SETPOINT_MIN_LEN, MAVLINK_MSG_ID_GRIFO_TUNING_SETPOINT_LEN, MAVLINK_MSG_ID_GRIFO_TUNING_SETPOINT_CRC);
}

/**
 * @brief Encode a grifo_tuning_setpoint struct
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param msg The MAVLink message to compress the data into
 * @param grifo_tuning_setpoint C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_grifo_tuning_setpoint_encode(uint8_t system_id, uint8_t component_id, mavlink_message_t* msg, const mavlink_grifo_tuning_setpoint_t* grifo_tuning_setpoint)
{
    return mavlink_msg_grifo_tuning_setpoint_pack(system_id, component_id, msg, grifo_tuning_setpoint->target_system, grifo_tuning_setpoint->target_component, grifo_tuning_setpoint->test_id, grifo_tuning_setpoint->seq, grifo_tuning_setpoint->loop, grifo_tuning_setpoint->reference, grifo_tuning_setpoint->aux);
}

/**
 * @brief Encode a grifo_tuning_setpoint struct on a channel
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param chan The MAVLink channel this message will be sent over
 * @param msg The MAVLink message to compress the data into
 * @param grifo_tuning_setpoint C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_grifo_tuning_setpoint_encode_chan(uint8_t system_id, uint8_t component_id, uint8_t chan, mavlink_message_t* msg, const mavlink_grifo_tuning_setpoint_t* grifo_tuning_setpoint)
{
    return mavlink_msg_grifo_tuning_setpoint_pack_chan(system_id, component_id, chan, msg, grifo_tuning_setpoint->target_system, grifo_tuning_setpoint->target_component, grifo_tuning_setpoint->test_id, grifo_tuning_setpoint->seq, grifo_tuning_setpoint->loop, grifo_tuning_setpoint->reference, grifo_tuning_setpoint->aux);
}

/**
 * @brief Encode a grifo_tuning_setpoint struct with provided status structure
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param status MAVLink status structure
 * @param msg The MAVLink message to compress the data into
 * @param grifo_tuning_setpoint C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_grifo_tuning_setpoint_encode_status(uint8_t system_id, uint8_t component_id, mavlink_status_t* _status, mavlink_message_t* msg, const mavlink_grifo_tuning_setpoint_t* grifo_tuning_setpoint)
{
    return mavlink_msg_grifo_tuning_setpoint_pack_status(system_id, component_id, _status, msg,  grifo_tuning_setpoint->target_system, grifo_tuning_setpoint->target_component, grifo_tuning_setpoint->test_id, grifo_tuning_setpoint->seq, grifo_tuning_setpoint->loop, grifo_tuning_setpoint->reference, grifo_tuning_setpoint->aux);
}

/**
 * @brief Send a grifo_tuning_setpoint message
 * @param chan MAVLink channel to send the message
 *
 * @param target_system  ID de sistema del vehículo.
 * @param target_component  ID de componente del vehículo.
 * @param test_id  Número de prueba de GRIFO (1..65535). El vehículo lo escribe en el log de la SD para encontrar la prueba después.
 * @param seq  Contador de consignas dentro de la prueba (para detectar pérdidas).
 * @param loop  Lazo que recibe la consigna (255 = fin del bypass).
 * @param reference  Consigna, en las unidades del lazo (m/s, deg o deg/s).
 * @param aux [m/s] Velocidad de avance durante las pruebas de dirección del UGV (rumbo / guiñada). 0 en los demás lazos.
 */
#ifdef MAVLINK_USE_CONVENIENCE_FUNCTIONS

static inline void mavlink_msg_grifo_tuning_setpoint_send(mavlink_channel_t chan, uint8_t target_system, uint8_t target_component, uint16_t test_id, uint16_t seq, uint8_t loop, float reference, float aux)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_GRIFO_TUNING_SETPOINT_LEN];
    _mav_put_float(buf, 0, reference);
    _mav_put_float(buf, 4, aux);
    _mav_put_uint16_t(buf, 8, test_id);
    _mav_put_uint16_t(buf, 10, seq);
    _mav_put_uint8_t(buf, 12, target_system);
    _mav_put_uint8_t(buf, 13, target_component);
    _mav_put_uint8_t(buf, 14, loop);

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_GRIFO_TUNING_SETPOINT, buf, MAVLINK_MSG_ID_GRIFO_TUNING_SETPOINT_MIN_LEN, MAVLINK_MSG_ID_GRIFO_TUNING_SETPOINT_LEN, MAVLINK_MSG_ID_GRIFO_TUNING_SETPOINT_CRC);
#else
    mavlink_grifo_tuning_setpoint_t packet;
    packet.reference = reference;
    packet.aux = aux;
    packet.test_id = test_id;
    packet.seq = seq;
    packet.target_system = target_system;
    packet.target_component = target_component;
    packet.loop = loop;

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_GRIFO_TUNING_SETPOINT, (const char *)&packet, MAVLINK_MSG_ID_GRIFO_TUNING_SETPOINT_MIN_LEN, MAVLINK_MSG_ID_GRIFO_TUNING_SETPOINT_LEN, MAVLINK_MSG_ID_GRIFO_TUNING_SETPOINT_CRC);
#endif
}

/**
 * @brief Send a grifo_tuning_setpoint message
 * @param chan MAVLink channel to send the message
 * @param struct The MAVLink struct to serialize
 */
static inline void mavlink_msg_grifo_tuning_setpoint_send_struct(mavlink_channel_t chan, const mavlink_grifo_tuning_setpoint_t* grifo_tuning_setpoint)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    mavlink_msg_grifo_tuning_setpoint_send(chan, grifo_tuning_setpoint->target_system, grifo_tuning_setpoint->target_component, grifo_tuning_setpoint->test_id, grifo_tuning_setpoint->seq, grifo_tuning_setpoint->loop, grifo_tuning_setpoint->reference, grifo_tuning_setpoint->aux);
#else
    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_GRIFO_TUNING_SETPOINT, (const char *)grifo_tuning_setpoint, MAVLINK_MSG_ID_GRIFO_TUNING_SETPOINT_MIN_LEN, MAVLINK_MSG_ID_GRIFO_TUNING_SETPOINT_LEN, MAVLINK_MSG_ID_GRIFO_TUNING_SETPOINT_CRC);
#endif
}

#if MAVLINK_MSG_ID_GRIFO_TUNING_SETPOINT_LEN <= MAVLINK_MAX_PAYLOAD_LEN
/*
  This variant of _send() can be used to save stack space by reusing
  memory from the receive buffer.  The caller provides a
  mavlink_message_t which is the size of a full mavlink message. This
  is usually the receive buffer for the channel, and allows a reply to an
  incoming message with minimum stack space usage.
 */
static inline void mavlink_msg_grifo_tuning_setpoint_send_buf(mavlink_message_t *msgbuf, mavlink_channel_t chan,  uint8_t target_system, uint8_t target_component, uint16_t test_id, uint16_t seq, uint8_t loop, float reference, float aux)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char *buf = (char *)msgbuf;
    _mav_put_float(buf, 0, reference);
    _mav_put_float(buf, 4, aux);
    _mav_put_uint16_t(buf, 8, test_id);
    _mav_put_uint16_t(buf, 10, seq);
    _mav_put_uint8_t(buf, 12, target_system);
    _mav_put_uint8_t(buf, 13, target_component);
    _mav_put_uint8_t(buf, 14, loop);

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_GRIFO_TUNING_SETPOINT, buf, MAVLINK_MSG_ID_GRIFO_TUNING_SETPOINT_MIN_LEN, MAVLINK_MSG_ID_GRIFO_TUNING_SETPOINT_LEN, MAVLINK_MSG_ID_GRIFO_TUNING_SETPOINT_CRC);
#else
    mavlink_grifo_tuning_setpoint_t *packet = (mavlink_grifo_tuning_setpoint_t *)msgbuf;
    packet->reference = reference;
    packet->aux = aux;
    packet->test_id = test_id;
    packet->seq = seq;
    packet->target_system = target_system;
    packet->target_component = target_component;
    packet->loop = loop;

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_GRIFO_TUNING_SETPOINT, (const char *)packet, MAVLINK_MSG_ID_GRIFO_TUNING_SETPOINT_MIN_LEN, MAVLINK_MSG_ID_GRIFO_TUNING_SETPOINT_LEN, MAVLINK_MSG_ID_GRIFO_TUNING_SETPOINT_CRC);
#endif
}
#endif

#endif

// MESSAGE GRIFO_TUNING_SETPOINT UNPACKING


/**
 * @brief Get field target_system from grifo_tuning_setpoint message
 *
 * @return  ID de sistema del vehículo.
 */
static inline uint8_t mavlink_msg_grifo_tuning_setpoint_get_target_system(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint8_t(msg,  12);
}

/**
 * @brief Get field target_component from grifo_tuning_setpoint message
 *
 * @return  ID de componente del vehículo.
 */
static inline uint8_t mavlink_msg_grifo_tuning_setpoint_get_target_component(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint8_t(msg,  13);
}

/**
 * @brief Get field test_id from grifo_tuning_setpoint message
 *
 * @return  Número de prueba de GRIFO (1..65535). El vehículo lo escribe en el log de la SD para encontrar la prueba después.
 */
static inline uint16_t mavlink_msg_grifo_tuning_setpoint_get_test_id(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint16_t(msg,  8);
}

/**
 * @brief Get field seq from grifo_tuning_setpoint message
 *
 * @return  Contador de consignas dentro de la prueba (para detectar pérdidas).
 */
static inline uint16_t mavlink_msg_grifo_tuning_setpoint_get_seq(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint16_t(msg,  10);
}

/**
 * @brief Get field loop from grifo_tuning_setpoint message
 *
 * @return  Lazo que recibe la consigna (255 = fin del bypass).
 */
static inline uint8_t mavlink_msg_grifo_tuning_setpoint_get_loop(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint8_t(msg,  14);
}

/**
 * @brief Get field reference from grifo_tuning_setpoint message
 *
 * @return  Consigna, en las unidades del lazo (m/s, deg o deg/s).
 */
static inline float mavlink_msg_grifo_tuning_setpoint_get_reference(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  0);
}

/**
 * @brief Get field aux from grifo_tuning_setpoint message
 *
 * @return [m/s] Velocidad de avance durante las pruebas de dirección del UGV (rumbo / guiñada). 0 en los demás lazos.
 */
static inline float mavlink_msg_grifo_tuning_setpoint_get_aux(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  4);
}

/**
 * @brief Decode a grifo_tuning_setpoint message into a struct
 *
 * @param msg The message to decode
 * @param grifo_tuning_setpoint C-struct to decode the message contents into
 */
static inline void mavlink_msg_grifo_tuning_setpoint_decode(const mavlink_message_t* msg, mavlink_grifo_tuning_setpoint_t* grifo_tuning_setpoint)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    grifo_tuning_setpoint->reference = mavlink_msg_grifo_tuning_setpoint_get_reference(msg);
    grifo_tuning_setpoint->aux = mavlink_msg_grifo_tuning_setpoint_get_aux(msg);
    grifo_tuning_setpoint->test_id = mavlink_msg_grifo_tuning_setpoint_get_test_id(msg);
    grifo_tuning_setpoint->seq = mavlink_msg_grifo_tuning_setpoint_get_seq(msg);
    grifo_tuning_setpoint->target_system = mavlink_msg_grifo_tuning_setpoint_get_target_system(msg);
    grifo_tuning_setpoint->target_component = mavlink_msg_grifo_tuning_setpoint_get_target_component(msg);
    grifo_tuning_setpoint->loop = mavlink_msg_grifo_tuning_setpoint_get_loop(msg);
#else
        uint8_t len = msg->len < MAVLINK_MSG_ID_GRIFO_TUNING_SETPOINT_LEN? msg->len : MAVLINK_MSG_ID_GRIFO_TUNING_SETPOINT_LEN;
        memset(grifo_tuning_setpoint, 0, MAVLINK_MSG_ID_GRIFO_TUNING_SETPOINT_LEN);
    memcpy(grifo_tuning_setpoint, _MAV_PAYLOAD(msg), len);
#endif
}
