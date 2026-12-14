#pragma once
// MESSAGE UGV_CONFIG_GEOMETRY PACKING

#include <stdint.h>

#define MAVLINK_MSG_ID_UGV_CONFIG_GEOMETRY 42510


typedef struct __mavlink_ugv_config_geometry_t {
 float radio_rueda; /*< [m] Radio de las ruedas de tracción (RADIORUEDA).*/
 float batalla; /*< [m] Batalla: distancia entre ejes (BATALLA).*/
 float via; /*< [m] Ancho de vía trasero (VIA).*/
 uint32_t encoder_cpr; /*<  Pulsos por vuelta del eje del motor, por canal (ENCODERCPR).*/
 float reduccion; /*<  Reducción motor:rueda (REDUCCION).*/
 uint16_t largo; /*< [mm] Largo total (LARGO).*/
 uint16_t ancho; /*< [mm] Ancho total (ANCHO).*/
 uint16_t alto; /*< [mm] Alto total (ALTO).*/
 uint8_t target_system; /*<  Destino: ID de sistema (vehículo, o 255 = GCS en el eco).*/
 uint8_t target_component; /*<  Destino: ID de componente.*/
 uint8_t result; /*<  Solo en el eco. La GCS envía 3 (se ignora).*/
} mavlink_ugv_config_geometry_t;

#define MAVLINK_MSG_ID_UGV_CONFIG_GEOMETRY_LEN 29
#define MAVLINK_MSG_ID_UGV_CONFIG_GEOMETRY_MIN_LEN 29
#define MAVLINK_MSG_ID_42510_LEN 29
#define MAVLINK_MSG_ID_42510_MIN_LEN 29

#define MAVLINK_MSG_ID_UGV_CONFIG_GEOMETRY_CRC 132
#define MAVLINK_MSG_ID_42510_CRC 132



#if MAVLINK_COMMAND_24BIT
#define MAVLINK_MESSAGE_INFO_UGV_CONFIG_GEOMETRY { \
    42510, \
    "UGV_CONFIG_GEOMETRY", \
    11, \
    {  { "target_system", NULL, MAVLINK_TYPE_UINT8_T, 0, 26, offsetof(mavlink_ugv_config_geometry_t, target_system) }, \
         { "target_component", NULL, MAVLINK_TYPE_UINT8_T, 0, 27, offsetof(mavlink_ugv_config_geometry_t, target_component) }, \
         { "result", NULL, MAVLINK_TYPE_UINT8_T, 0, 28, offsetof(mavlink_ugv_config_geometry_t, result) }, \
         { "largo", NULL, MAVLINK_TYPE_UINT16_T, 0, 20, offsetof(mavlink_ugv_config_geometry_t, largo) }, \
         { "ancho", NULL, MAVLINK_TYPE_UINT16_T, 0, 22, offsetof(mavlink_ugv_config_geometry_t, ancho) }, \
         { "alto", NULL, MAVLINK_TYPE_UINT16_T, 0, 24, offsetof(mavlink_ugv_config_geometry_t, alto) }, \
         { "radio_rueda", NULL, MAVLINK_TYPE_FLOAT, 0, 0, offsetof(mavlink_ugv_config_geometry_t, radio_rueda) }, \
         { "batalla", NULL, MAVLINK_TYPE_FLOAT, 0, 4, offsetof(mavlink_ugv_config_geometry_t, batalla) }, \
         { "via", NULL, MAVLINK_TYPE_FLOAT, 0, 8, offsetof(mavlink_ugv_config_geometry_t, via) }, \
         { "encoder_cpr", NULL, MAVLINK_TYPE_UINT32_T, 0, 12, offsetof(mavlink_ugv_config_geometry_t, encoder_cpr) }, \
         { "reduccion", NULL, MAVLINK_TYPE_FLOAT, 0, 16, offsetof(mavlink_ugv_config_geometry_t, reduccion) }, \
         } \
}
#else
#define MAVLINK_MESSAGE_INFO_UGV_CONFIG_GEOMETRY { \
    "UGV_CONFIG_GEOMETRY", \
    11, \
    {  { "target_system", NULL, MAVLINK_TYPE_UINT8_T, 0, 26, offsetof(mavlink_ugv_config_geometry_t, target_system) }, \
         { "target_component", NULL, MAVLINK_TYPE_UINT8_T, 0, 27, offsetof(mavlink_ugv_config_geometry_t, target_component) }, \
         { "result", NULL, MAVLINK_TYPE_UINT8_T, 0, 28, offsetof(mavlink_ugv_config_geometry_t, result) }, \
         { "largo", NULL, MAVLINK_TYPE_UINT16_T, 0, 20, offsetof(mavlink_ugv_config_geometry_t, largo) }, \
         { "ancho", NULL, MAVLINK_TYPE_UINT16_T, 0, 22, offsetof(mavlink_ugv_config_geometry_t, ancho) }, \
         { "alto", NULL, MAVLINK_TYPE_UINT16_T, 0, 24, offsetof(mavlink_ugv_config_geometry_t, alto) }, \
         { "radio_rueda", NULL, MAVLINK_TYPE_FLOAT, 0, 0, offsetof(mavlink_ugv_config_geometry_t, radio_rueda) }, \
         { "batalla", NULL, MAVLINK_TYPE_FLOAT, 0, 4, offsetof(mavlink_ugv_config_geometry_t, batalla) }, \
         { "via", NULL, MAVLINK_TYPE_FLOAT, 0, 8, offsetof(mavlink_ugv_config_geometry_t, via) }, \
         { "encoder_cpr", NULL, MAVLINK_TYPE_UINT32_T, 0, 12, offsetof(mavlink_ugv_config_geometry_t, encoder_cpr) }, \
         { "reduccion", NULL, MAVLINK_TYPE_FLOAT, 0, 16, offsetof(mavlink_ugv_config_geometry_t, reduccion) }, \
         } \
}
#endif

/**
 * @brief Pack a ugv_config_geometry message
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
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_ugv_config_geometry_pack(uint8_t system_id, uint8_t component_id, mavlink_message_t* msg,
                               uint8_t target_system, uint8_t target_component, uint8_t result, uint16_t largo, uint16_t ancho, uint16_t alto, float radio_rueda, float batalla, float via, uint32_t encoder_cpr, float reduccion)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_UGV_CONFIG_GEOMETRY_LEN];
    _mav_put_float(buf, 0, radio_rueda);
    _mav_put_float(buf, 4, batalla);
    _mav_put_float(buf, 8, via);
    _mav_put_uint32_t(buf, 12, encoder_cpr);
    _mav_put_float(buf, 16, reduccion);
    _mav_put_uint16_t(buf, 20, largo);
    _mav_put_uint16_t(buf, 22, ancho);
    _mav_put_uint16_t(buf, 24, alto);
    _mav_put_uint8_t(buf, 26, target_system);
    _mav_put_uint8_t(buf, 27, target_component);
    _mav_put_uint8_t(buf, 28, result);

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_UGV_CONFIG_GEOMETRY_LEN);
#else
    mavlink_ugv_config_geometry_t packet;
    packet.radio_rueda = radio_rueda;
    packet.batalla = batalla;
    packet.via = via;
    packet.encoder_cpr = encoder_cpr;
    packet.reduccion = reduccion;
    packet.largo = largo;
    packet.ancho = ancho;
    packet.alto = alto;
    packet.target_system = target_system;
    packet.target_component = target_component;
    packet.result = result;

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_UGV_CONFIG_GEOMETRY_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_UGV_CONFIG_GEOMETRY;
    return mavlink_finalize_message(msg, system_id, component_id, MAVLINK_MSG_ID_UGV_CONFIG_GEOMETRY_MIN_LEN, MAVLINK_MSG_ID_UGV_CONFIG_GEOMETRY_LEN, MAVLINK_MSG_ID_UGV_CONFIG_GEOMETRY_CRC);
}

/**
 * @brief Pack a ugv_config_geometry message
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
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_ugv_config_geometry_pack_status(uint8_t system_id, uint8_t component_id, mavlink_status_t *_status, mavlink_message_t* msg,
                               uint8_t target_system, uint8_t target_component, uint8_t result, uint16_t largo, uint16_t ancho, uint16_t alto, float radio_rueda, float batalla, float via, uint32_t encoder_cpr, float reduccion)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_UGV_CONFIG_GEOMETRY_LEN];
    _mav_put_float(buf, 0, radio_rueda);
    _mav_put_float(buf, 4, batalla);
    _mav_put_float(buf, 8, via);
    _mav_put_uint32_t(buf, 12, encoder_cpr);
    _mav_put_float(buf, 16, reduccion);
    _mav_put_uint16_t(buf, 20, largo);
    _mav_put_uint16_t(buf, 22, ancho);
    _mav_put_uint16_t(buf, 24, alto);
    _mav_put_uint8_t(buf, 26, target_system);
    _mav_put_uint8_t(buf, 27, target_component);
    _mav_put_uint8_t(buf, 28, result);

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_UGV_CONFIG_GEOMETRY_LEN);
#else
    mavlink_ugv_config_geometry_t packet;
    packet.radio_rueda = radio_rueda;
    packet.batalla = batalla;
    packet.via = via;
    packet.encoder_cpr = encoder_cpr;
    packet.reduccion = reduccion;
    packet.largo = largo;
    packet.ancho = ancho;
    packet.alto = alto;
    packet.target_system = target_system;
    packet.target_component = target_component;
    packet.result = result;

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_UGV_CONFIG_GEOMETRY_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_UGV_CONFIG_GEOMETRY;
#if MAVLINK_CRC_EXTRA
    return mavlink_finalize_message_buffer(msg, system_id, component_id, _status, MAVLINK_MSG_ID_UGV_CONFIG_GEOMETRY_MIN_LEN, MAVLINK_MSG_ID_UGV_CONFIG_GEOMETRY_LEN, MAVLINK_MSG_ID_UGV_CONFIG_GEOMETRY_CRC);
#else
    return mavlink_finalize_message_buffer(msg, system_id, component_id, _status, MAVLINK_MSG_ID_UGV_CONFIG_GEOMETRY_MIN_LEN, MAVLINK_MSG_ID_UGV_CONFIG_GEOMETRY_LEN);
#endif
}

/**
 * @brief Pack a ugv_config_geometry message on a channel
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
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_ugv_config_geometry_pack_chan(uint8_t system_id, uint8_t component_id, uint8_t chan,
                               mavlink_message_t* msg,
                                   uint8_t target_system,uint8_t target_component,uint8_t result,uint16_t largo,uint16_t ancho,uint16_t alto,float radio_rueda,float batalla,float via,uint32_t encoder_cpr,float reduccion)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_UGV_CONFIG_GEOMETRY_LEN];
    _mav_put_float(buf, 0, radio_rueda);
    _mav_put_float(buf, 4, batalla);
    _mav_put_float(buf, 8, via);
    _mav_put_uint32_t(buf, 12, encoder_cpr);
    _mav_put_float(buf, 16, reduccion);
    _mav_put_uint16_t(buf, 20, largo);
    _mav_put_uint16_t(buf, 22, ancho);
    _mav_put_uint16_t(buf, 24, alto);
    _mav_put_uint8_t(buf, 26, target_system);
    _mav_put_uint8_t(buf, 27, target_component);
    _mav_put_uint8_t(buf, 28, result);

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_UGV_CONFIG_GEOMETRY_LEN);
#else
    mavlink_ugv_config_geometry_t packet;
    packet.radio_rueda = radio_rueda;
    packet.batalla = batalla;
    packet.via = via;
    packet.encoder_cpr = encoder_cpr;
    packet.reduccion = reduccion;
    packet.largo = largo;
    packet.ancho = ancho;
    packet.alto = alto;
    packet.target_system = target_system;
    packet.target_component = target_component;
    packet.result = result;

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_UGV_CONFIG_GEOMETRY_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_UGV_CONFIG_GEOMETRY;
    return mavlink_finalize_message_chan(msg, system_id, component_id, chan, MAVLINK_MSG_ID_UGV_CONFIG_GEOMETRY_MIN_LEN, MAVLINK_MSG_ID_UGV_CONFIG_GEOMETRY_LEN, MAVLINK_MSG_ID_UGV_CONFIG_GEOMETRY_CRC);
}

/**
 * @brief Encode a ugv_config_geometry struct
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param msg The MAVLink message to compress the data into
 * @param ugv_config_geometry C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_ugv_config_geometry_encode(uint8_t system_id, uint8_t component_id, mavlink_message_t* msg, const mavlink_ugv_config_geometry_t* ugv_config_geometry)
{
    return mavlink_msg_ugv_config_geometry_pack(system_id, component_id, msg, ugv_config_geometry->target_system, ugv_config_geometry->target_component, ugv_config_geometry->result, ugv_config_geometry->largo, ugv_config_geometry->ancho, ugv_config_geometry->alto, ugv_config_geometry->radio_rueda, ugv_config_geometry->batalla, ugv_config_geometry->via, ugv_config_geometry->encoder_cpr, ugv_config_geometry->reduccion);
}

/**
 * @brief Encode a ugv_config_geometry struct on a channel
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param chan The MAVLink channel this message will be sent over
 * @param msg The MAVLink message to compress the data into
 * @param ugv_config_geometry C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_ugv_config_geometry_encode_chan(uint8_t system_id, uint8_t component_id, uint8_t chan, mavlink_message_t* msg, const mavlink_ugv_config_geometry_t* ugv_config_geometry)
{
    return mavlink_msg_ugv_config_geometry_pack_chan(system_id, component_id, chan, msg, ugv_config_geometry->target_system, ugv_config_geometry->target_component, ugv_config_geometry->result, ugv_config_geometry->largo, ugv_config_geometry->ancho, ugv_config_geometry->alto, ugv_config_geometry->radio_rueda, ugv_config_geometry->batalla, ugv_config_geometry->via, ugv_config_geometry->encoder_cpr, ugv_config_geometry->reduccion);
}

/**
 * @brief Encode a ugv_config_geometry struct with provided status structure
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param status MAVLink status structure
 * @param msg The MAVLink message to compress the data into
 * @param ugv_config_geometry C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_ugv_config_geometry_encode_status(uint8_t system_id, uint8_t component_id, mavlink_status_t* _status, mavlink_message_t* msg, const mavlink_ugv_config_geometry_t* ugv_config_geometry)
{
    return mavlink_msg_ugv_config_geometry_pack_status(system_id, component_id, _status, msg,  ugv_config_geometry->target_system, ugv_config_geometry->target_component, ugv_config_geometry->result, ugv_config_geometry->largo, ugv_config_geometry->ancho, ugv_config_geometry->alto, ugv_config_geometry->radio_rueda, ugv_config_geometry->batalla, ugv_config_geometry->via, ugv_config_geometry->encoder_cpr, ugv_config_geometry->reduccion);
}

/**
 * @brief Send a ugv_config_geometry message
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
 */
#ifdef MAVLINK_USE_CONVENIENCE_FUNCTIONS

static inline void mavlink_msg_ugv_config_geometry_send(mavlink_channel_t chan, uint8_t target_system, uint8_t target_component, uint8_t result, uint16_t largo, uint16_t ancho, uint16_t alto, float radio_rueda, float batalla, float via, uint32_t encoder_cpr, float reduccion)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_UGV_CONFIG_GEOMETRY_LEN];
    _mav_put_float(buf, 0, radio_rueda);
    _mav_put_float(buf, 4, batalla);
    _mav_put_float(buf, 8, via);
    _mav_put_uint32_t(buf, 12, encoder_cpr);
    _mav_put_float(buf, 16, reduccion);
    _mav_put_uint16_t(buf, 20, largo);
    _mav_put_uint16_t(buf, 22, ancho);
    _mav_put_uint16_t(buf, 24, alto);
    _mav_put_uint8_t(buf, 26, target_system);
    _mav_put_uint8_t(buf, 27, target_component);
    _mav_put_uint8_t(buf, 28, result);

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UGV_CONFIG_GEOMETRY, buf, MAVLINK_MSG_ID_UGV_CONFIG_GEOMETRY_MIN_LEN, MAVLINK_MSG_ID_UGV_CONFIG_GEOMETRY_LEN, MAVLINK_MSG_ID_UGV_CONFIG_GEOMETRY_CRC);
#else
    mavlink_ugv_config_geometry_t packet;
    packet.radio_rueda = radio_rueda;
    packet.batalla = batalla;
    packet.via = via;
    packet.encoder_cpr = encoder_cpr;
    packet.reduccion = reduccion;
    packet.largo = largo;
    packet.ancho = ancho;
    packet.alto = alto;
    packet.target_system = target_system;
    packet.target_component = target_component;
    packet.result = result;

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UGV_CONFIG_GEOMETRY, (const char *)&packet, MAVLINK_MSG_ID_UGV_CONFIG_GEOMETRY_MIN_LEN, MAVLINK_MSG_ID_UGV_CONFIG_GEOMETRY_LEN, MAVLINK_MSG_ID_UGV_CONFIG_GEOMETRY_CRC);
#endif
}

/**
 * @brief Send a ugv_config_geometry message
 * @param chan MAVLink channel to send the message
 * @param struct The MAVLink struct to serialize
 */
static inline void mavlink_msg_ugv_config_geometry_send_struct(mavlink_channel_t chan, const mavlink_ugv_config_geometry_t* ugv_config_geometry)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    mavlink_msg_ugv_config_geometry_send(chan, ugv_config_geometry->target_system, ugv_config_geometry->target_component, ugv_config_geometry->result, ugv_config_geometry->largo, ugv_config_geometry->ancho, ugv_config_geometry->alto, ugv_config_geometry->radio_rueda, ugv_config_geometry->batalla, ugv_config_geometry->via, ugv_config_geometry->encoder_cpr, ugv_config_geometry->reduccion);
#else
    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UGV_CONFIG_GEOMETRY, (const char *)ugv_config_geometry, MAVLINK_MSG_ID_UGV_CONFIG_GEOMETRY_MIN_LEN, MAVLINK_MSG_ID_UGV_CONFIG_GEOMETRY_LEN, MAVLINK_MSG_ID_UGV_CONFIG_GEOMETRY_CRC);
#endif
}

#if MAVLINK_MSG_ID_UGV_CONFIG_GEOMETRY_LEN <= MAVLINK_MAX_PAYLOAD_LEN
/*
  This variant of _send() can be used to save stack space by reusing
  memory from the receive buffer.  The caller provides a
  mavlink_message_t which is the size of a full mavlink message. This
  is usually the receive buffer for the channel, and allows a reply to an
  incoming message with minimum stack space usage.
 */
static inline void mavlink_msg_ugv_config_geometry_send_buf(mavlink_message_t *msgbuf, mavlink_channel_t chan,  uint8_t target_system, uint8_t target_component, uint8_t result, uint16_t largo, uint16_t ancho, uint16_t alto, float radio_rueda, float batalla, float via, uint32_t encoder_cpr, float reduccion)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char *buf = (char *)msgbuf;
    _mav_put_float(buf, 0, radio_rueda);
    _mav_put_float(buf, 4, batalla);
    _mav_put_float(buf, 8, via);
    _mav_put_uint32_t(buf, 12, encoder_cpr);
    _mav_put_float(buf, 16, reduccion);
    _mav_put_uint16_t(buf, 20, largo);
    _mav_put_uint16_t(buf, 22, ancho);
    _mav_put_uint16_t(buf, 24, alto);
    _mav_put_uint8_t(buf, 26, target_system);
    _mav_put_uint8_t(buf, 27, target_component);
    _mav_put_uint8_t(buf, 28, result);

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UGV_CONFIG_GEOMETRY, buf, MAVLINK_MSG_ID_UGV_CONFIG_GEOMETRY_MIN_LEN, MAVLINK_MSG_ID_UGV_CONFIG_GEOMETRY_LEN, MAVLINK_MSG_ID_UGV_CONFIG_GEOMETRY_CRC);
#else
    mavlink_ugv_config_geometry_t *packet = (mavlink_ugv_config_geometry_t *)msgbuf;
    packet->radio_rueda = radio_rueda;
    packet->batalla = batalla;
    packet->via = via;
    packet->encoder_cpr = encoder_cpr;
    packet->reduccion = reduccion;
    packet->largo = largo;
    packet->ancho = ancho;
    packet->alto = alto;
    packet->target_system = target_system;
    packet->target_component = target_component;
    packet->result = result;

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UGV_CONFIG_GEOMETRY, (const char *)packet, MAVLINK_MSG_ID_UGV_CONFIG_GEOMETRY_MIN_LEN, MAVLINK_MSG_ID_UGV_CONFIG_GEOMETRY_LEN, MAVLINK_MSG_ID_UGV_CONFIG_GEOMETRY_CRC);
#endif
}
#endif

#endif

// MESSAGE UGV_CONFIG_GEOMETRY UNPACKING


/**
 * @brief Get field target_system from ugv_config_geometry message
 *
 * @return  Destino: ID de sistema (vehículo, o 255 = GCS en el eco).
 */
static inline uint8_t mavlink_msg_ugv_config_geometry_get_target_system(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint8_t(msg,  26);
}

/**
 * @brief Get field target_component from ugv_config_geometry message
 *
 * @return  Destino: ID de componente.
 */
static inline uint8_t mavlink_msg_ugv_config_geometry_get_target_component(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint8_t(msg,  27);
}

/**
 * @brief Get field result from ugv_config_geometry message
 *
 * @return  Solo en el eco. La GCS envía 3 (se ignora).
 */
static inline uint8_t mavlink_msg_ugv_config_geometry_get_result(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint8_t(msg,  28);
}

/**
 * @brief Get field largo from ugv_config_geometry message
 *
 * @return [mm] Largo total (LARGO).
 */
static inline uint16_t mavlink_msg_ugv_config_geometry_get_largo(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint16_t(msg,  20);
}

/**
 * @brief Get field ancho from ugv_config_geometry message
 *
 * @return [mm] Ancho total (ANCHO).
 */
static inline uint16_t mavlink_msg_ugv_config_geometry_get_ancho(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint16_t(msg,  22);
}

/**
 * @brief Get field alto from ugv_config_geometry message
 *
 * @return [mm] Alto total (ALTO).
 */
static inline uint16_t mavlink_msg_ugv_config_geometry_get_alto(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint16_t(msg,  24);
}

/**
 * @brief Get field radio_rueda from ugv_config_geometry message
 *
 * @return [m] Radio de las ruedas de tracción (RADIORUEDA).
 */
static inline float mavlink_msg_ugv_config_geometry_get_radio_rueda(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  0);
}

/**
 * @brief Get field batalla from ugv_config_geometry message
 *
 * @return [m] Batalla: distancia entre ejes (BATALLA).
 */
static inline float mavlink_msg_ugv_config_geometry_get_batalla(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  4);
}

/**
 * @brief Get field via from ugv_config_geometry message
 *
 * @return [m] Ancho de vía trasero (VIA).
 */
static inline float mavlink_msg_ugv_config_geometry_get_via(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  8);
}

/**
 * @brief Get field encoder_cpr from ugv_config_geometry message
 *
 * @return  Pulsos por vuelta del eje del motor, por canal (ENCODERCPR).
 */
static inline uint32_t mavlink_msg_ugv_config_geometry_get_encoder_cpr(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint32_t(msg,  12);
}

/**
 * @brief Get field reduccion from ugv_config_geometry message
 *
 * @return  Reducción motor:rueda (REDUCCION).
 */
static inline float mavlink_msg_ugv_config_geometry_get_reduccion(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  16);
}

/**
 * @brief Decode a ugv_config_geometry message into a struct
 *
 * @param msg The message to decode
 * @param ugv_config_geometry C-struct to decode the message contents into
 */
static inline void mavlink_msg_ugv_config_geometry_decode(const mavlink_message_t* msg, mavlink_ugv_config_geometry_t* ugv_config_geometry)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    ugv_config_geometry->radio_rueda = mavlink_msg_ugv_config_geometry_get_radio_rueda(msg);
    ugv_config_geometry->batalla = mavlink_msg_ugv_config_geometry_get_batalla(msg);
    ugv_config_geometry->via = mavlink_msg_ugv_config_geometry_get_via(msg);
    ugv_config_geometry->encoder_cpr = mavlink_msg_ugv_config_geometry_get_encoder_cpr(msg);
    ugv_config_geometry->reduccion = mavlink_msg_ugv_config_geometry_get_reduccion(msg);
    ugv_config_geometry->largo = mavlink_msg_ugv_config_geometry_get_largo(msg);
    ugv_config_geometry->ancho = mavlink_msg_ugv_config_geometry_get_ancho(msg);
    ugv_config_geometry->alto = mavlink_msg_ugv_config_geometry_get_alto(msg);
    ugv_config_geometry->target_system = mavlink_msg_ugv_config_geometry_get_target_system(msg);
    ugv_config_geometry->target_component = mavlink_msg_ugv_config_geometry_get_target_component(msg);
    ugv_config_geometry->result = mavlink_msg_ugv_config_geometry_get_result(msg);
#else
        uint8_t len = msg->len < MAVLINK_MSG_ID_UGV_CONFIG_GEOMETRY_LEN? msg->len : MAVLINK_MSG_ID_UGV_CONFIG_GEOMETRY_LEN;
        memset(ugv_config_geometry, 0, MAVLINK_MSG_ID_UGV_CONFIG_GEOMETRY_LEN);
    memcpy(ugv_config_geometry, _MAV_PAYLOAD(msg), len);
#endif
}
