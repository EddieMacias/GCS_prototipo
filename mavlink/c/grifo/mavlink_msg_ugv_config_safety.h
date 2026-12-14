#pragma once
// MESSAGE UGV_CONFIG_SAFETY PACKING

#include <stdint.h>

#define MAVLINK_MSG_ID_UGV_CONFIG_SAFETY 42514


typedef struct __mavlink_ugv_config_safety_t {
 float fs_datalink; /*< [s] Sin datalink → HOLD tras (FSDATALINK).*/
 float fs_rc; /*< [s] Sin radio → acción tras (FSRC).*/
 float vcelda_aviso; /*< [V] Aviso de batería, por celda (VCELDAAVISO).*/
 float vcelda_crit; /*< [V] Batería crítica → volver a Home, por celda (VCELDACRIT).*/
 float vcelda_hold; /*< [V] Protección → HOLD, por celda (VCELDAHOLD).*/
 float motor_vnom; /*< [V] Voltaje nominal de los motores, compensación de voltaje (MOTORVNOM).*/
 uint16_t capacidad; /*< [mAh] Capacidad de la batería (CAPACIDAD).*/
 uint8_t target_system; /*<  Destino: ID de sistema (vehículo, o 255 = GCS en el eco).*/
 uint8_t target_component; /*<  Destino: ID de componente.*/
 uint8_t result; /*<  Solo en el eco. La GCS envía 3 (se ignora).*/
 uint8_t celdas; /*<  Celdas de la batería: 0 = detectar al arrancar, 3 o 6 (CELDAS).*/
} mavlink_ugv_config_safety_t;

#define MAVLINK_MSG_ID_UGV_CONFIG_SAFETY_LEN 30
#define MAVLINK_MSG_ID_UGV_CONFIG_SAFETY_MIN_LEN 30
#define MAVLINK_MSG_ID_42514_LEN 30
#define MAVLINK_MSG_ID_42514_MIN_LEN 30

#define MAVLINK_MSG_ID_UGV_CONFIG_SAFETY_CRC 107
#define MAVLINK_MSG_ID_42514_CRC 107



#if MAVLINK_COMMAND_24BIT
#define MAVLINK_MESSAGE_INFO_UGV_CONFIG_SAFETY { \
    42514, \
    "UGV_CONFIG_SAFETY", \
    11, \
    {  { "target_system", NULL, MAVLINK_TYPE_UINT8_T, 0, 26, offsetof(mavlink_ugv_config_safety_t, target_system) }, \
         { "target_component", NULL, MAVLINK_TYPE_UINT8_T, 0, 27, offsetof(mavlink_ugv_config_safety_t, target_component) }, \
         { "result", NULL, MAVLINK_TYPE_UINT8_T, 0, 28, offsetof(mavlink_ugv_config_safety_t, result) }, \
         { "fs_datalink", NULL, MAVLINK_TYPE_FLOAT, 0, 0, offsetof(mavlink_ugv_config_safety_t, fs_datalink) }, \
         { "fs_rc", NULL, MAVLINK_TYPE_FLOAT, 0, 4, offsetof(mavlink_ugv_config_safety_t, fs_rc) }, \
         { "celdas", NULL, MAVLINK_TYPE_UINT8_T, 0, 29, offsetof(mavlink_ugv_config_safety_t, celdas) }, \
         { "capacidad", NULL, MAVLINK_TYPE_UINT16_T, 0, 24, offsetof(mavlink_ugv_config_safety_t, capacidad) }, \
         { "vcelda_aviso", NULL, MAVLINK_TYPE_FLOAT, 0, 8, offsetof(mavlink_ugv_config_safety_t, vcelda_aviso) }, \
         { "vcelda_crit", NULL, MAVLINK_TYPE_FLOAT, 0, 12, offsetof(mavlink_ugv_config_safety_t, vcelda_crit) }, \
         { "vcelda_hold", NULL, MAVLINK_TYPE_FLOAT, 0, 16, offsetof(mavlink_ugv_config_safety_t, vcelda_hold) }, \
         { "motor_vnom", NULL, MAVLINK_TYPE_FLOAT, 0, 20, offsetof(mavlink_ugv_config_safety_t, motor_vnom) }, \
         } \
}
#else
#define MAVLINK_MESSAGE_INFO_UGV_CONFIG_SAFETY { \
    "UGV_CONFIG_SAFETY", \
    11, \
    {  { "target_system", NULL, MAVLINK_TYPE_UINT8_T, 0, 26, offsetof(mavlink_ugv_config_safety_t, target_system) }, \
         { "target_component", NULL, MAVLINK_TYPE_UINT8_T, 0, 27, offsetof(mavlink_ugv_config_safety_t, target_component) }, \
         { "result", NULL, MAVLINK_TYPE_UINT8_T, 0, 28, offsetof(mavlink_ugv_config_safety_t, result) }, \
         { "fs_datalink", NULL, MAVLINK_TYPE_FLOAT, 0, 0, offsetof(mavlink_ugv_config_safety_t, fs_datalink) }, \
         { "fs_rc", NULL, MAVLINK_TYPE_FLOAT, 0, 4, offsetof(mavlink_ugv_config_safety_t, fs_rc) }, \
         { "celdas", NULL, MAVLINK_TYPE_UINT8_T, 0, 29, offsetof(mavlink_ugv_config_safety_t, celdas) }, \
         { "capacidad", NULL, MAVLINK_TYPE_UINT16_T, 0, 24, offsetof(mavlink_ugv_config_safety_t, capacidad) }, \
         { "vcelda_aviso", NULL, MAVLINK_TYPE_FLOAT, 0, 8, offsetof(mavlink_ugv_config_safety_t, vcelda_aviso) }, \
         { "vcelda_crit", NULL, MAVLINK_TYPE_FLOAT, 0, 12, offsetof(mavlink_ugv_config_safety_t, vcelda_crit) }, \
         { "vcelda_hold", NULL, MAVLINK_TYPE_FLOAT, 0, 16, offsetof(mavlink_ugv_config_safety_t, vcelda_hold) }, \
         { "motor_vnom", NULL, MAVLINK_TYPE_FLOAT, 0, 20, offsetof(mavlink_ugv_config_safety_t, motor_vnom) }, \
         } \
}
#endif

/**
 * @brief Pack a ugv_config_safety message
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param msg The MAVLink message to compress the data into
 *
 * @param target_system  Destino: ID de sistema (vehículo, o 255 = GCS en el eco).
 * @param target_component  Destino: ID de componente.
 * @param result  Solo en el eco. La GCS envía 3 (se ignora).
 * @param fs_datalink [s] Sin datalink → HOLD tras (FSDATALINK).
 * @param fs_rc [s] Sin radio → acción tras (FSRC).
 * @param celdas  Celdas de la batería: 0 = detectar al arrancar, 3 o 6 (CELDAS).
 * @param capacidad [mAh] Capacidad de la batería (CAPACIDAD).
 * @param vcelda_aviso [V] Aviso de batería, por celda (VCELDAAVISO).
 * @param vcelda_crit [V] Batería crítica → volver a Home, por celda (VCELDACRIT).
 * @param vcelda_hold [V] Protección → HOLD, por celda (VCELDAHOLD).
 * @param motor_vnom [V] Voltaje nominal de los motores, compensación de voltaje (MOTORVNOM).
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_ugv_config_safety_pack(uint8_t system_id, uint8_t component_id, mavlink_message_t* msg,
                               uint8_t target_system, uint8_t target_component, uint8_t result, float fs_datalink, float fs_rc, uint8_t celdas, uint16_t capacidad, float vcelda_aviso, float vcelda_crit, float vcelda_hold, float motor_vnom)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_UGV_CONFIG_SAFETY_LEN];
    _mav_put_float(buf, 0, fs_datalink);
    _mav_put_float(buf, 4, fs_rc);
    _mav_put_float(buf, 8, vcelda_aviso);
    _mav_put_float(buf, 12, vcelda_crit);
    _mav_put_float(buf, 16, vcelda_hold);
    _mav_put_float(buf, 20, motor_vnom);
    _mav_put_uint16_t(buf, 24, capacidad);
    _mav_put_uint8_t(buf, 26, target_system);
    _mav_put_uint8_t(buf, 27, target_component);
    _mav_put_uint8_t(buf, 28, result);
    _mav_put_uint8_t(buf, 29, celdas);

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_UGV_CONFIG_SAFETY_LEN);
#else
    mavlink_ugv_config_safety_t packet;
    packet.fs_datalink = fs_datalink;
    packet.fs_rc = fs_rc;
    packet.vcelda_aviso = vcelda_aviso;
    packet.vcelda_crit = vcelda_crit;
    packet.vcelda_hold = vcelda_hold;
    packet.motor_vnom = motor_vnom;
    packet.capacidad = capacidad;
    packet.target_system = target_system;
    packet.target_component = target_component;
    packet.result = result;
    packet.celdas = celdas;

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_UGV_CONFIG_SAFETY_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_UGV_CONFIG_SAFETY;
    return mavlink_finalize_message(msg, system_id, component_id, MAVLINK_MSG_ID_UGV_CONFIG_SAFETY_MIN_LEN, MAVLINK_MSG_ID_UGV_CONFIG_SAFETY_LEN, MAVLINK_MSG_ID_UGV_CONFIG_SAFETY_CRC);
}

/**
 * @brief Pack a ugv_config_safety message
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param status MAVLink status structure
 * @param msg The MAVLink message to compress the data into
 *
 * @param target_system  Destino: ID de sistema (vehículo, o 255 = GCS en el eco).
 * @param target_component  Destino: ID de componente.
 * @param result  Solo en el eco. La GCS envía 3 (se ignora).
 * @param fs_datalink [s] Sin datalink → HOLD tras (FSDATALINK).
 * @param fs_rc [s] Sin radio → acción tras (FSRC).
 * @param celdas  Celdas de la batería: 0 = detectar al arrancar, 3 o 6 (CELDAS).
 * @param capacidad [mAh] Capacidad de la batería (CAPACIDAD).
 * @param vcelda_aviso [V] Aviso de batería, por celda (VCELDAAVISO).
 * @param vcelda_crit [V] Batería crítica → volver a Home, por celda (VCELDACRIT).
 * @param vcelda_hold [V] Protección → HOLD, por celda (VCELDAHOLD).
 * @param motor_vnom [V] Voltaje nominal de los motores, compensación de voltaje (MOTORVNOM).
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_ugv_config_safety_pack_status(uint8_t system_id, uint8_t component_id, mavlink_status_t *_status, mavlink_message_t* msg,
                               uint8_t target_system, uint8_t target_component, uint8_t result, float fs_datalink, float fs_rc, uint8_t celdas, uint16_t capacidad, float vcelda_aviso, float vcelda_crit, float vcelda_hold, float motor_vnom)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_UGV_CONFIG_SAFETY_LEN];
    _mav_put_float(buf, 0, fs_datalink);
    _mav_put_float(buf, 4, fs_rc);
    _mav_put_float(buf, 8, vcelda_aviso);
    _mav_put_float(buf, 12, vcelda_crit);
    _mav_put_float(buf, 16, vcelda_hold);
    _mav_put_float(buf, 20, motor_vnom);
    _mav_put_uint16_t(buf, 24, capacidad);
    _mav_put_uint8_t(buf, 26, target_system);
    _mav_put_uint8_t(buf, 27, target_component);
    _mav_put_uint8_t(buf, 28, result);
    _mav_put_uint8_t(buf, 29, celdas);

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_UGV_CONFIG_SAFETY_LEN);
#else
    mavlink_ugv_config_safety_t packet;
    packet.fs_datalink = fs_datalink;
    packet.fs_rc = fs_rc;
    packet.vcelda_aviso = vcelda_aviso;
    packet.vcelda_crit = vcelda_crit;
    packet.vcelda_hold = vcelda_hold;
    packet.motor_vnom = motor_vnom;
    packet.capacidad = capacidad;
    packet.target_system = target_system;
    packet.target_component = target_component;
    packet.result = result;
    packet.celdas = celdas;

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_UGV_CONFIG_SAFETY_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_UGV_CONFIG_SAFETY;
#if MAVLINK_CRC_EXTRA
    return mavlink_finalize_message_buffer(msg, system_id, component_id, _status, MAVLINK_MSG_ID_UGV_CONFIG_SAFETY_MIN_LEN, MAVLINK_MSG_ID_UGV_CONFIG_SAFETY_LEN, MAVLINK_MSG_ID_UGV_CONFIG_SAFETY_CRC);
#else
    return mavlink_finalize_message_buffer(msg, system_id, component_id, _status, MAVLINK_MSG_ID_UGV_CONFIG_SAFETY_MIN_LEN, MAVLINK_MSG_ID_UGV_CONFIG_SAFETY_LEN);
#endif
}

/**
 * @brief Pack a ugv_config_safety message on a channel
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param chan The MAVLink channel this message will be sent over
 * @param msg The MAVLink message to compress the data into
 * @param target_system  Destino: ID de sistema (vehículo, o 255 = GCS en el eco).
 * @param target_component  Destino: ID de componente.
 * @param result  Solo en el eco. La GCS envía 3 (se ignora).
 * @param fs_datalink [s] Sin datalink → HOLD tras (FSDATALINK).
 * @param fs_rc [s] Sin radio → acción tras (FSRC).
 * @param celdas  Celdas de la batería: 0 = detectar al arrancar, 3 o 6 (CELDAS).
 * @param capacidad [mAh] Capacidad de la batería (CAPACIDAD).
 * @param vcelda_aviso [V] Aviso de batería, por celda (VCELDAAVISO).
 * @param vcelda_crit [V] Batería crítica → volver a Home, por celda (VCELDACRIT).
 * @param vcelda_hold [V] Protección → HOLD, por celda (VCELDAHOLD).
 * @param motor_vnom [V] Voltaje nominal de los motores, compensación de voltaje (MOTORVNOM).
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_ugv_config_safety_pack_chan(uint8_t system_id, uint8_t component_id, uint8_t chan,
                               mavlink_message_t* msg,
                                   uint8_t target_system,uint8_t target_component,uint8_t result,float fs_datalink,float fs_rc,uint8_t celdas,uint16_t capacidad,float vcelda_aviso,float vcelda_crit,float vcelda_hold,float motor_vnom)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_UGV_CONFIG_SAFETY_LEN];
    _mav_put_float(buf, 0, fs_datalink);
    _mav_put_float(buf, 4, fs_rc);
    _mav_put_float(buf, 8, vcelda_aviso);
    _mav_put_float(buf, 12, vcelda_crit);
    _mav_put_float(buf, 16, vcelda_hold);
    _mav_put_float(buf, 20, motor_vnom);
    _mav_put_uint16_t(buf, 24, capacidad);
    _mav_put_uint8_t(buf, 26, target_system);
    _mav_put_uint8_t(buf, 27, target_component);
    _mav_put_uint8_t(buf, 28, result);
    _mav_put_uint8_t(buf, 29, celdas);

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_UGV_CONFIG_SAFETY_LEN);
#else
    mavlink_ugv_config_safety_t packet;
    packet.fs_datalink = fs_datalink;
    packet.fs_rc = fs_rc;
    packet.vcelda_aviso = vcelda_aviso;
    packet.vcelda_crit = vcelda_crit;
    packet.vcelda_hold = vcelda_hold;
    packet.motor_vnom = motor_vnom;
    packet.capacidad = capacidad;
    packet.target_system = target_system;
    packet.target_component = target_component;
    packet.result = result;
    packet.celdas = celdas;

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_UGV_CONFIG_SAFETY_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_UGV_CONFIG_SAFETY;
    return mavlink_finalize_message_chan(msg, system_id, component_id, chan, MAVLINK_MSG_ID_UGV_CONFIG_SAFETY_MIN_LEN, MAVLINK_MSG_ID_UGV_CONFIG_SAFETY_LEN, MAVLINK_MSG_ID_UGV_CONFIG_SAFETY_CRC);
}

/**
 * @brief Encode a ugv_config_safety struct
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param msg The MAVLink message to compress the data into
 * @param ugv_config_safety C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_ugv_config_safety_encode(uint8_t system_id, uint8_t component_id, mavlink_message_t* msg, const mavlink_ugv_config_safety_t* ugv_config_safety)
{
    return mavlink_msg_ugv_config_safety_pack(system_id, component_id, msg, ugv_config_safety->target_system, ugv_config_safety->target_component, ugv_config_safety->result, ugv_config_safety->fs_datalink, ugv_config_safety->fs_rc, ugv_config_safety->celdas, ugv_config_safety->capacidad, ugv_config_safety->vcelda_aviso, ugv_config_safety->vcelda_crit, ugv_config_safety->vcelda_hold, ugv_config_safety->motor_vnom);
}

/**
 * @brief Encode a ugv_config_safety struct on a channel
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param chan The MAVLink channel this message will be sent over
 * @param msg The MAVLink message to compress the data into
 * @param ugv_config_safety C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_ugv_config_safety_encode_chan(uint8_t system_id, uint8_t component_id, uint8_t chan, mavlink_message_t* msg, const mavlink_ugv_config_safety_t* ugv_config_safety)
{
    return mavlink_msg_ugv_config_safety_pack_chan(system_id, component_id, chan, msg, ugv_config_safety->target_system, ugv_config_safety->target_component, ugv_config_safety->result, ugv_config_safety->fs_datalink, ugv_config_safety->fs_rc, ugv_config_safety->celdas, ugv_config_safety->capacidad, ugv_config_safety->vcelda_aviso, ugv_config_safety->vcelda_crit, ugv_config_safety->vcelda_hold, ugv_config_safety->motor_vnom);
}

/**
 * @brief Encode a ugv_config_safety struct with provided status structure
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param status MAVLink status structure
 * @param msg The MAVLink message to compress the data into
 * @param ugv_config_safety C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_ugv_config_safety_encode_status(uint8_t system_id, uint8_t component_id, mavlink_status_t* _status, mavlink_message_t* msg, const mavlink_ugv_config_safety_t* ugv_config_safety)
{
    return mavlink_msg_ugv_config_safety_pack_status(system_id, component_id, _status, msg,  ugv_config_safety->target_system, ugv_config_safety->target_component, ugv_config_safety->result, ugv_config_safety->fs_datalink, ugv_config_safety->fs_rc, ugv_config_safety->celdas, ugv_config_safety->capacidad, ugv_config_safety->vcelda_aviso, ugv_config_safety->vcelda_crit, ugv_config_safety->vcelda_hold, ugv_config_safety->motor_vnom);
}

/**
 * @brief Send a ugv_config_safety message
 * @param chan MAVLink channel to send the message
 *
 * @param target_system  Destino: ID de sistema (vehículo, o 255 = GCS en el eco).
 * @param target_component  Destino: ID de componente.
 * @param result  Solo en el eco. La GCS envía 3 (se ignora).
 * @param fs_datalink [s] Sin datalink → HOLD tras (FSDATALINK).
 * @param fs_rc [s] Sin radio → acción tras (FSRC).
 * @param celdas  Celdas de la batería: 0 = detectar al arrancar, 3 o 6 (CELDAS).
 * @param capacidad [mAh] Capacidad de la batería (CAPACIDAD).
 * @param vcelda_aviso [V] Aviso de batería, por celda (VCELDAAVISO).
 * @param vcelda_crit [V] Batería crítica → volver a Home, por celda (VCELDACRIT).
 * @param vcelda_hold [V] Protección → HOLD, por celda (VCELDAHOLD).
 * @param motor_vnom [V] Voltaje nominal de los motores, compensación de voltaje (MOTORVNOM).
 */
#ifdef MAVLINK_USE_CONVENIENCE_FUNCTIONS

static inline void mavlink_msg_ugv_config_safety_send(mavlink_channel_t chan, uint8_t target_system, uint8_t target_component, uint8_t result, float fs_datalink, float fs_rc, uint8_t celdas, uint16_t capacidad, float vcelda_aviso, float vcelda_crit, float vcelda_hold, float motor_vnom)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_UGV_CONFIG_SAFETY_LEN];
    _mav_put_float(buf, 0, fs_datalink);
    _mav_put_float(buf, 4, fs_rc);
    _mav_put_float(buf, 8, vcelda_aviso);
    _mav_put_float(buf, 12, vcelda_crit);
    _mav_put_float(buf, 16, vcelda_hold);
    _mav_put_float(buf, 20, motor_vnom);
    _mav_put_uint16_t(buf, 24, capacidad);
    _mav_put_uint8_t(buf, 26, target_system);
    _mav_put_uint8_t(buf, 27, target_component);
    _mav_put_uint8_t(buf, 28, result);
    _mav_put_uint8_t(buf, 29, celdas);

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UGV_CONFIG_SAFETY, buf, MAVLINK_MSG_ID_UGV_CONFIG_SAFETY_MIN_LEN, MAVLINK_MSG_ID_UGV_CONFIG_SAFETY_LEN, MAVLINK_MSG_ID_UGV_CONFIG_SAFETY_CRC);
#else
    mavlink_ugv_config_safety_t packet;
    packet.fs_datalink = fs_datalink;
    packet.fs_rc = fs_rc;
    packet.vcelda_aviso = vcelda_aviso;
    packet.vcelda_crit = vcelda_crit;
    packet.vcelda_hold = vcelda_hold;
    packet.motor_vnom = motor_vnom;
    packet.capacidad = capacidad;
    packet.target_system = target_system;
    packet.target_component = target_component;
    packet.result = result;
    packet.celdas = celdas;

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UGV_CONFIG_SAFETY, (const char *)&packet, MAVLINK_MSG_ID_UGV_CONFIG_SAFETY_MIN_LEN, MAVLINK_MSG_ID_UGV_CONFIG_SAFETY_LEN, MAVLINK_MSG_ID_UGV_CONFIG_SAFETY_CRC);
#endif
}

/**
 * @brief Send a ugv_config_safety message
 * @param chan MAVLink channel to send the message
 * @param struct The MAVLink struct to serialize
 */
static inline void mavlink_msg_ugv_config_safety_send_struct(mavlink_channel_t chan, const mavlink_ugv_config_safety_t* ugv_config_safety)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    mavlink_msg_ugv_config_safety_send(chan, ugv_config_safety->target_system, ugv_config_safety->target_component, ugv_config_safety->result, ugv_config_safety->fs_datalink, ugv_config_safety->fs_rc, ugv_config_safety->celdas, ugv_config_safety->capacidad, ugv_config_safety->vcelda_aviso, ugv_config_safety->vcelda_crit, ugv_config_safety->vcelda_hold, ugv_config_safety->motor_vnom);
#else
    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UGV_CONFIG_SAFETY, (const char *)ugv_config_safety, MAVLINK_MSG_ID_UGV_CONFIG_SAFETY_MIN_LEN, MAVLINK_MSG_ID_UGV_CONFIG_SAFETY_LEN, MAVLINK_MSG_ID_UGV_CONFIG_SAFETY_CRC);
#endif
}

#if MAVLINK_MSG_ID_UGV_CONFIG_SAFETY_LEN <= MAVLINK_MAX_PAYLOAD_LEN
/*
  This variant of _send() can be used to save stack space by reusing
  memory from the receive buffer.  The caller provides a
  mavlink_message_t which is the size of a full mavlink message. This
  is usually the receive buffer for the channel, and allows a reply to an
  incoming message with minimum stack space usage.
 */
static inline void mavlink_msg_ugv_config_safety_send_buf(mavlink_message_t *msgbuf, mavlink_channel_t chan,  uint8_t target_system, uint8_t target_component, uint8_t result, float fs_datalink, float fs_rc, uint8_t celdas, uint16_t capacidad, float vcelda_aviso, float vcelda_crit, float vcelda_hold, float motor_vnom)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char *buf = (char *)msgbuf;
    _mav_put_float(buf, 0, fs_datalink);
    _mav_put_float(buf, 4, fs_rc);
    _mav_put_float(buf, 8, vcelda_aviso);
    _mav_put_float(buf, 12, vcelda_crit);
    _mav_put_float(buf, 16, vcelda_hold);
    _mav_put_float(buf, 20, motor_vnom);
    _mav_put_uint16_t(buf, 24, capacidad);
    _mav_put_uint8_t(buf, 26, target_system);
    _mav_put_uint8_t(buf, 27, target_component);
    _mav_put_uint8_t(buf, 28, result);
    _mav_put_uint8_t(buf, 29, celdas);

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UGV_CONFIG_SAFETY, buf, MAVLINK_MSG_ID_UGV_CONFIG_SAFETY_MIN_LEN, MAVLINK_MSG_ID_UGV_CONFIG_SAFETY_LEN, MAVLINK_MSG_ID_UGV_CONFIG_SAFETY_CRC);
#else
    mavlink_ugv_config_safety_t *packet = (mavlink_ugv_config_safety_t *)msgbuf;
    packet->fs_datalink = fs_datalink;
    packet->fs_rc = fs_rc;
    packet->vcelda_aviso = vcelda_aviso;
    packet->vcelda_crit = vcelda_crit;
    packet->vcelda_hold = vcelda_hold;
    packet->motor_vnom = motor_vnom;
    packet->capacidad = capacidad;
    packet->target_system = target_system;
    packet->target_component = target_component;
    packet->result = result;
    packet->celdas = celdas;

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UGV_CONFIG_SAFETY, (const char *)packet, MAVLINK_MSG_ID_UGV_CONFIG_SAFETY_MIN_LEN, MAVLINK_MSG_ID_UGV_CONFIG_SAFETY_LEN, MAVLINK_MSG_ID_UGV_CONFIG_SAFETY_CRC);
#endif
}
#endif

#endif

// MESSAGE UGV_CONFIG_SAFETY UNPACKING


/**
 * @brief Get field target_system from ugv_config_safety message
 *
 * @return  Destino: ID de sistema (vehículo, o 255 = GCS en el eco).
 */
static inline uint8_t mavlink_msg_ugv_config_safety_get_target_system(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint8_t(msg,  26);
}

/**
 * @brief Get field target_component from ugv_config_safety message
 *
 * @return  Destino: ID de componente.
 */
static inline uint8_t mavlink_msg_ugv_config_safety_get_target_component(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint8_t(msg,  27);
}

/**
 * @brief Get field result from ugv_config_safety message
 *
 * @return  Solo en el eco. La GCS envía 3 (se ignora).
 */
static inline uint8_t mavlink_msg_ugv_config_safety_get_result(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint8_t(msg,  28);
}

/**
 * @brief Get field fs_datalink from ugv_config_safety message
 *
 * @return [s] Sin datalink → HOLD tras (FSDATALINK).
 */
static inline float mavlink_msg_ugv_config_safety_get_fs_datalink(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  0);
}

/**
 * @brief Get field fs_rc from ugv_config_safety message
 *
 * @return [s] Sin radio → acción tras (FSRC).
 */
static inline float mavlink_msg_ugv_config_safety_get_fs_rc(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  4);
}

/**
 * @brief Get field celdas from ugv_config_safety message
 *
 * @return  Celdas de la batería: 0 = detectar al arrancar, 3 o 6 (CELDAS).
 */
static inline uint8_t mavlink_msg_ugv_config_safety_get_celdas(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint8_t(msg,  29);
}

/**
 * @brief Get field capacidad from ugv_config_safety message
 *
 * @return [mAh] Capacidad de la batería (CAPACIDAD).
 */
static inline uint16_t mavlink_msg_ugv_config_safety_get_capacidad(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint16_t(msg,  24);
}

/**
 * @brief Get field vcelda_aviso from ugv_config_safety message
 *
 * @return [V] Aviso de batería, por celda (VCELDAAVISO).
 */
static inline float mavlink_msg_ugv_config_safety_get_vcelda_aviso(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  8);
}

/**
 * @brief Get field vcelda_crit from ugv_config_safety message
 *
 * @return [V] Batería crítica → volver a Home, por celda (VCELDACRIT).
 */
static inline float mavlink_msg_ugv_config_safety_get_vcelda_crit(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  12);
}

/**
 * @brief Get field vcelda_hold from ugv_config_safety message
 *
 * @return [V] Protección → HOLD, por celda (VCELDAHOLD).
 */
static inline float mavlink_msg_ugv_config_safety_get_vcelda_hold(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  16);
}

/**
 * @brief Get field motor_vnom from ugv_config_safety message
 *
 * @return [V] Voltaje nominal de los motores, compensación de voltaje (MOTORVNOM).
 */
static inline float mavlink_msg_ugv_config_safety_get_motor_vnom(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  20);
}

/**
 * @brief Decode a ugv_config_safety message into a struct
 *
 * @param msg The message to decode
 * @param ugv_config_safety C-struct to decode the message contents into
 */
static inline void mavlink_msg_ugv_config_safety_decode(const mavlink_message_t* msg, mavlink_ugv_config_safety_t* ugv_config_safety)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    ugv_config_safety->fs_datalink = mavlink_msg_ugv_config_safety_get_fs_datalink(msg);
    ugv_config_safety->fs_rc = mavlink_msg_ugv_config_safety_get_fs_rc(msg);
    ugv_config_safety->vcelda_aviso = mavlink_msg_ugv_config_safety_get_vcelda_aviso(msg);
    ugv_config_safety->vcelda_crit = mavlink_msg_ugv_config_safety_get_vcelda_crit(msg);
    ugv_config_safety->vcelda_hold = mavlink_msg_ugv_config_safety_get_vcelda_hold(msg);
    ugv_config_safety->motor_vnom = mavlink_msg_ugv_config_safety_get_motor_vnom(msg);
    ugv_config_safety->capacidad = mavlink_msg_ugv_config_safety_get_capacidad(msg);
    ugv_config_safety->target_system = mavlink_msg_ugv_config_safety_get_target_system(msg);
    ugv_config_safety->target_component = mavlink_msg_ugv_config_safety_get_target_component(msg);
    ugv_config_safety->result = mavlink_msg_ugv_config_safety_get_result(msg);
    ugv_config_safety->celdas = mavlink_msg_ugv_config_safety_get_celdas(msg);
#else
        uint8_t len = msg->len < MAVLINK_MSG_ID_UGV_CONFIG_SAFETY_LEN? msg->len : MAVLINK_MSG_ID_UGV_CONFIG_SAFETY_LEN;
        memset(ugv_config_safety, 0, MAVLINK_MSG_ID_UGV_CONFIG_SAFETY_LEN);
    memcpy(ugv_config_safety, _MAV_PAYLOAD(msg), len);
#endif
}
