#pragma once
// MESSAGE UGV_CONFIG_DRIVE PACKING

#include <stdint.h>

#define MAVLINK_MSG_ID_UGV_CONFIG_DRIVE 42513


typedef struct __mavlink_ugv_config_drive_t {
 float vel_max; /*< [m/s] Velocidad máxima (VELMAX).*/
 float acel_max; /*< [m/s/s] Aceleración máxima (ACELMAX).*/
 float frenado_max; /*< [m/s/s] Frenado máximo (FRENADOMAX).*/
 float vel_crucero; /*< [m/s] Velocidad de crucero en AUTO (VELCRUCERO).*/
 float radio_wp; /*< [m] Radio de llegada al waypoint (RADIOWP).*/
 float lookahead; /*< [m] Distancia de anticipación del guiado (LOOKAHEAD).*/
 float declinacion; /*< [deg] Declinación magnética (DECLINACION).*/
 uint8_t target_system; /*<  Destino: ID de sistema (vehículo, o 255 = GCS en el eco).*/
 uint8_t target_component; /*<  Destino: ID de componente.*/
 uint8_t result; /*<  Solo en el eco. La GCS envía 3 (se ignora).*/
 uint8_t manual_max; /*< [%] PWM máximo en MANUAL directo (MANUALMAX).*/
 uint8_t flags; /*<  Solo se usan los bits INVERT_MOTOR_L, INVERT_MOTOR_R, DIFFERENTIAL y MANUAL_PID; el resto va a 0.*/
} mavlink_ugv_config_drive_t;

#define MAVLINK_MSG_ID_UGV_CONFIG_DRIVE_LEN 33
#define MAVLINK_MSG_ID_UGV_CONFIG_DRIVE_MIN_LEN 33
#define MAVLINK_MSG_ID_42513_LEN 33
#define MAVLINK_MSG_ID_42513_MIN_LEN 33

#define MAVLINK_MSG_ID_UGV_CONFIG_DRIVE_CRC 84
#define MAVLINK_MSG_ID_42513_CRC 84



#if MAVLINK_COMMAND_24BIT
#define MAVLINK_MESSAGE_INFO_UGV_CONFIG_DRIVE { \
    42513, \
    "UGV_CONFIG_DRIVE", \
    12, \
    {  { "target_system", NULL, MAVLINK_TYPE_UINT8_T, 0, 28, offsetof(mavlink_ugv_config_drive_t, target_system) }, \
         { "target_component", NULL, MAVLINK_TYPE_UINT8_T, 0, 29, offsetof(mavlink_ugv_config_drive_t, target_component) }, \
         { "result", NULL, MAVLINK_TYPE_UINT8_T, 0, 30, offsetof(mavlink_ugv_config_drive_t, result) }, \
         { "vel_max", NULL, MAVLINK_TYPE_FLOAT, 0, 0, offsetof(mavlink_ugv_config_drive_t, vel_max) }, \
         { "acel_max", NULL, MAVLINK_TYPE_FLOAT, 0, 4, offsetof(mavlink_ugv_config_drive_t, acel_max) }, \
         { "frenado_max", NULL, MAVLINK_TYPE_FLOAT, 0, 8, offsetof(mavlink_ugv_config_drive_t, frenado_max) }, \
         { "vel_crucero", NULL, MAVLINK_TYPE_FLOAT, 0, 12, offsetof(mavlink_ugv_config_drive_t, vel_crucero) }, \
         { "radio_wp", NULL, MAVLINK_TYPE_FLOAT, 0, 16, offsetof(mavlink_ugv_config_drive_t, radio_wp) }, \
         { "lookahead", NULL, MAVLINK_TYPE_FLOAT, 0, 20, offsetof(mavlink_ugv_config_drive_t, lookahead) }, \
         { "declinacion", NULL, MAVLINK_TYPE_FLOAT, 0, 24, offsetof(mavlink_ugv_config_drive_t, declinacion) }, \
         { "manual_max", NULL, MAVLINK_TYPE_UINT8_T, 0, 31, offsetof(mavlink_ugv_config_drive_t, manual_max) }, \
         { "flags", NULL, MAVLINK_TYPE_UINT8_T, 0, 32, offsetof(mavlink_ugv_config_drive_t, flags) }, \
         } \
}
#else
#define MAVLINK_MESSAGE_INFO_UGV_CONFIG_DRIVE { \
    "UGV_CONFIG_DRIVE", \
    12, \
    {  { "target_system", NULL, MAVLINK_TYPE_UINT8_T, 0, 28, offsetof(mavlink_ugv_config_drive_t, target_system) }, \
         { "target_component", NULL, MAVLINK_TYPE_UINT8_T, 0, 29, offsetof(mavlink_ugv_config_drive_t, target_component) }, \
         { "result", NULL, MAVLINK_TYPE_UINT8_T, 0, 30, offsetof(mavlink_ugv_config_drive_t, result) }, \
         { "vel_max", NULL, MAVLINK_TYPE_FLOAT, 0, 0, offsetof(mavlink_ugv_config_drive_t, vel_max) }, \
         { "acel_max", NULL, MAVLINK_TYPE_FLOAT, 0, 4, offsetof(mavlink_ugv_config_drive_t, acel_max) }, \
         { "frenado_max", NULL, MAVLINK_TYPE_FLOAT, 0, 8, offsetof(mavlink_ugv_config_drive_t, frenado_max) }, \
         { "vel_crucero", NULL, MAVLINK_TYPE_FLOAT, 0, 12, offsetof(mavlink_ugv_config_drive_t, vel_crucero) }, \
         { "radio_wp", NULL, MAVLINK_TYPE_FLOAT, 0, 16, offsetof(mavlink_ugv_config_drive_t, radio_wp) }, \
         { "lookahead", NULL, MAVLINK_TYPE_FLOAT, 0, 20, offsetof(mavlink_ugv_config_drive_t, lookahead) }, \
         { "declinacion", NULL, MAVLINK_TYPE_FLOAT, 0, 24, offsetof(mavlink_ugv_config_drive_t, declinacion) }, \
         { "manual_max", NULL, MAVLINK_TYPE_UINT8_T, 0, 31, offsetof(mavlink_ugv_config_drive_t, manual_max) }, \
         { "flags", NULL, MAVLINK_TYPE_UINT8_T, 0, 32, offsetof(mavlink_ugv_config_drive_t, flags) }, \
         } \
}
#endif

/**
 * @brief Pack a ugv_config_drive message
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param msg The MAVLink message to compress the data into
 *
 * @param target_system  Destino: ID de sistema (vehículo, o 255 = GCS en el eco).
 * @param target_component  Destino: ID de componente.
 * @param result  Solo en el eco. La GCS envía 3 (se ignora).
 * @param vel_max [m/s] Velocidad máxima (VELMAX).
 * @param acel_max [m/s/s] Aceleración máxima (ACELMAX).
 * @param frenado_max [m/s/s] Frenado máximo (FRENADOMAX).
 * @param vel_crucero [m/s] Velocidad de crucero en AUTO (VELCRUCERO).
 * @param radio_wp [m] Radio de llegada al waypoint (RADIOWP).
 * @param lookahead [m] Distancia de anticipación del guiado (LOOKAHEAD).
 * @param declinacion [deg] Declinación magnética (DECLINACION).
 * @param manual_max [%] PWM máximo en MANUAL directo (MANUALMAX).
 * @param flags  Solo se usan los bits INVERT_MOTOR_L, INVERT_MOTOR_R, DIFFERENTIAL y MANUAL_PID; el resto va a 0.
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_ugv_config_drive_pack(uint8_t system_id, uint8_t component_id, mavlink_message_t* msg,
                               uint8_t target_system, uint8_t target_component, uint8_t result, float vel_max, float acel_max, float frenado_max, float vel_crucero, float radio_wp, float lookahead, float declinacion, uint8_t manual_max, uint8_t flags)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_UGV_CONFIG_DRIVE_LEN];
    _mav_put_float(buf, 0, vel_max);
    _mav_put_float(buf, 4, acel_max);
    _mav_put_float(buf, 8, frenado_max);
    _mav_put_float(buf, 12, vel_crucero);
    _mav_put_float(buf, 16, radio_wp);
    _mav_put_float(buf, 20, lookahead);
    _mav_put_float(buf, 24, declinacion);
    _mav_put_uint8_t(buf, 28, target_system);
    _mav_put_uint8_t(buf, 29, target_component);
    _mav_put_uint8_t(buf, 30, result);
    _mav_put_uint8_t(buf, 31, manual_max);
    _mav_put_uint8_t(buf, 32, flags);

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_UGV_CONFIG_DRIVE_LEN);
#else
    mavlink_ugv_config_drive_t packet;
    packet.vel_max = vel_max;
    packet.acel_max = acel_max;
    packet.frenado_max = frenado_max;
    packet.vel_crucero = vel_crucero;
    packet.radio_wp = radio_wp;
    packet.lookahead = lookahead;
    packet.declinacion = declinacion;
    packet.target_system = target_system;
    packet.target_component = target_component;
    packet.result = result;
    packet.manual_max = manual_max;
    packet.flags = flags;

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_UGV_CONFIG_DRIVE_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_UGV_CONFIG_DRIVE;
    return mavlink_finalize_message(msg, system_id, component_id, MAVLINK_MSG_ID_UGV_CONFIG_DRIVE_MIN_LEN, MAVLINK_MSG_ID_UGV_CONFIG_DRIVE_LEN, MAVLINK_MSG_ID_UGV_CONFIG_DRIVE_CRC);
}

/**
 * @brief Pack a ugv_config_drive message
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param status MAVLink status structure
 * @param msg The MAVLink message to compress the data into
 *
 * @param target_system  Destino: ID de sistema (vehículo, o 255 = GCS en el eco).
 * @param target_component  Destino: ID de componente.
 * @param result  Solo en el eco. La GCS envía 3 (se ignora).
 * @param vel_max [m/s] Velocidad máxima (VELMAX).
 * @param acel_max [m/s/s] Aceleración máxima (ACELMAX).
 * @param frenado_max [m/s/s] Frenado máximo (FRENADOMAX).
 * @param vel_crucero [m/s] Velocidad de crucero en AUTO (VELCRUCERO).
 * @param radio_wp [m] Radio de llegada al waypoint (RADIOWP).
 * @param lookahead [m] Distancia de anticipación del guiado (LOOKAHEAD).
 * @param declinacion [deg] Declinación magnética (DECLINACION).
 * @param manual_max [%] PWM máximo en MANUAL directo (MANUALMAX).
 * @param flags  Solo se usan los bits INVERT_MOTOR_L, INVERT_MOTOR_R, DIFFERENTIAL y MANUAL_PID; el resto va a 0.
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_ugv_config_drive_pack_status(uint8_t system_id, uint8_t component_id, mavlink_status_t *_status, mavlink_message_t* msg,
                               uint8_t target_system, uint8_t target_component, uint8_t result, float vel_max, float acel_max, float frenado_max, float vel_crucero, float radio_wp, float lookahead, float declinacion, uint8_t manual_max, uint8_t flags)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_UGV_CONFIG_DRIVE_LEN];
    _mav_put_float(buf, 0, vel_max);
    _mav_put_float(buf, 4, acel_max);
    _mav_put_float(buf, 8, frenado_max);
    _mav_put_float(buf, 12, vel_crucero);
    _mav_put_float(buf, 16, radio_wp);
    _mav_put_float(buf, 20, lookahead);
    _mav_put_float(buf, 24, declinacion);
    _mav_put_uint8_t(buf, 28, target_system);
    _mav_put_uint8_t(buf, 29, target_component);
    _mav_put_uint8_t(buf, 30, result);
    _mav_put_uint8_t(buf, 31, manual_max);
    _mav_put_uint8_t(buf, 32, flags);

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_UGV_CONFIG_DRIVE_LEN);
#else
    mavlink_ugv_config_drive_t packet;
    packet.vel_max = vel_max;
    packet.acel_max = acel_max;
    packet.frenado_max = frenado_max;
    packet.vel_crucero = vel_crucero;
    packet.radio_wp = radio_wp;
    packet.lookahead = lookahead;
    packet.declinacion = declinacion;
    packet.target_system = target_system;
    packet.target_component = target_component;
    packet.result = result;
    packet.manual_max = manual_max;
    packet.flags = flags;

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_UGV_CONFIG_DRIVE_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_UGV_CONFIG_DRIVE;
#if MAVLINK_CRC_EXTRA
    return mavlink_finalize_message_buffer(msg, system_id, component_id, _status, MAVLINK_MSG_ID_UGV_CONFIG_DRIVE_MIN_LEN, MAVLINK_MSG_ID_UGV_CONFIG_DRIVE_LEN, MAVLINK_MSG_ID_UGV_CONFIG_DRIVE_CRC);
#else
    return mavlink_finalize_message_buffer(msg, system_id, component_id, _status, MAVLINK_MSG_ID_UGV_CONFIG_DRIVE_MIN_LEN, MAVLINK_MSG_ID_UGV_CONFIG_DRIVE_LEN);
#endif
}

/**
 * @brief Pack a ugv_config_drive message on a channel
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param chan The MAVLink channel this message will be sent over
 * @param msg The MAVLink message to compress the data into
 * @param target_system  Destino: ID de sistema (vehículo, o 255 = GCS en el eco).
 * @param target_component  Destino: ID de componente.
 * @param result  Solo en el eco. La GCS envía 3 (se ignora).
 * @param vel_max [m/s] Velocidad máxima (VELMAX).
 * @param acel_max [m/s/s] Aceleración máxima (ACELMAX).
 * @param frenado_max [m/s/s] Frenado máximo (FRENADOMAX).
 * @param vel_crucero [m/s] Velocidad de crucero en AUTO (VELCRUCERO).
 * @param radio_wp [m] Radio de llegada al waypoint (RADIOWP).
 * @param lookahead [m] Distancia de anticipación del guiado (LOOKAHEAD).
 * @param declinacion [deg] Declinación magnética (DECLINACION).
 * @param manual_max [%] PWM máximo en MANUAL directo (MANUALMAX).
 * @param flags  Solo se usan los bits INVERT_MOTOR_L, INVERT_MOTOR_R, DIFFERENTIAL y MANUAL_PID; el resto va a 0.
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_ugv_config_drive_pack_chan(uint8_t system_id, uint8_t component_id, uint8_t chan,
                               mavlink_message_t* msg,
                                   uint8_t target_system,uint8_t target_component,uint8_t result,float vel_max,float acel_max,float frenado_max,float vel_crucero,float radio_wp,float lookahead,float declinacion,uint8_t manual_max,uint8_t flags)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_UGV_CONFIG_DRIVE_LEN];
    _mav_put_float(buf, 0, vel_max);
    _mav_put_float(buf, 4, acel_max);
    _mav_put_float(buf, 8, frenado_max);
    _mav_put_float(buf, 12, vel_crucero);
    _mav_put_float(buf, 16, radio_wp);
    _mav_put_float(buf, 20, lookahead);
    _mav_put_float(buf, 24, declinacion);
    _mav_put_uint8_t(buf, 28, target_system);
    _mav_put_uint8_t(buf, 29, target_component);
    _mav_put_uint8_t(buf, 30, result);
    _mav_put_uint8_t(buf, 31, manual_max);
    _mav_put_uint8_t(buf, 32, flags);

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_UGV_CONFIG_DRIVE_LEN);
#else
    mavlink_ugv_config_drive_t packet;
    packet.vel_max = vel_max;
    packet.acel_max = acel_max;
    packet.frenado_max = frenado_max;
    packet.vel_crucero = vel_crucero;
    packet.radio_wp = radio_wp;
    packet.lookahead = lookahead;
    packet.declinacion = declinacion;
    packet.target_system = target_system;
    packet.target_component = target_component;
    packet.result = result;
    packet.manual_max = manual_max;
    packet.flags = flags;

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_UGV_CONFIG_DRIVE_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_UGV_CONFIG_DRIVE;
    return mavlink_finalize_message_chan(msg, system_id, component_id, chan, MAVLINK_MSG_ID_UGV_CONFIG_DRIVE_MIN_LEN, MAVLINK_MSG_ID_UGV_CONFIG_DRIVE_LEN, MAVLINK_MSG_ID_UGV_CONFIG_DRIVE_CRC);
}

/**
 * @brief Encode a ugv_config_drive struct
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param msg The MAVLink message to compress the data into
 * @param ugv_config_drive C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_ugv_config_drive_encode(uint8_t system_id, uint8_t component_id, mavlink_message_t* msg, const mavlink_ugv_config_drive_t* ugv_config_drive)
{
    return mavlink_msg_ugv_config_drive_pack(system_id, component_id, msg, ugv_config_drive->target_system, ugv_config_drive->target_component, ugv_config_drive->result, ugv_config_drive->vel_max, ugv_config_drive->acel_max, ugv_config_drive->frenado_max, ugv_config_drive->vel_crucero, ugv_config_drive->radio_wp, ugv_config_drive->lookahead, ugv_config_drive->declinacion, ugv_config_drive->manual_max, ugv_config_drive->flags);
}

/**
 * @brief Encode a ugv_config_drive struct on a channel
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param chan The MAVLink channel this message will be sent over
 * @param msg The MAVLink message to compress the data into
 * @param ugv_config_drive C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_ugv_config_drive_encode_chan(uint8_t system_id, uint8_t component_id, uint8_t chan, mavlink_message_t* msg, const mavlink_ugv_config_drive_t* ugv_config_drive)
{
    return mavlink_msg_ugv_config_drive_pack_chan(system_id, component_id, chan, msg, ugv_config_drive->target_system, ugv_config_drive->target_component, ugv_config_drive->result, ugv_config_drive->vel_max, ugv_config_drive->acel_max, ugv_config_drive->frenado_max, ugv_config_drive->vel_crucero, ugv_config_drive->radio_wp, ugv_config_drive->lookahead, ugv_config_drive->declinacion, ugv_config_drive->manual_max, ugv_config_drive->flags);
}

/**
 * @brief Encode a ugv_config_drive struct with provided status structure
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param status MAVLink status structure
 * @param msg The MAVLink message to compress the data into
 * @param ugv_config_drive C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_ugv_config_drive_encode_status(uint8_t system_id, uint8_t component_id, mavlink_status_t* _status, mavlink_message_t* msg, const mavlink_ugv_config_drive_t* ugv_config_drive)
{
    return mavlink_msg_ugv_config_drive_pack_status(system_id, component_id, _status, msg,  ugv_config_drive->target_system, ugv_config_drive->target_component, ugv_config_drive->result, ugv_config_drive->vel_max, ugv_config_drive->acel_max, ugv_config_drive->frenado_max, ugv_config_drive->vel_crucero, ugv_config_drive->radio_wp, ugv_config_drive->lookahead, ugv_config_drive->declinacion, ugv_config_drive->manual_max, ugv_config_drive->flags);
}

/**
 * @brief Send a ugv_config_drive message
 * @param chan MAVLink channel to send the message
 *
 * @param target_system  Destino: ID de sistema (vehículo, o 255 = GCS en el eco).
 * @param target_component  Destino: ID de componente.
 * @param result  Solo en el eco. La GCS envía 3 (se ignora).
 * @param vel_max [m/s] Velocidad máxima (VELMAX).
 * @param acel_max [m/s/s] Aceleración máxima (ACELMAX).
 * @param frenado_max [m/s/s] Frenado máximo (FRENADOMAX).
 * @param vel_crucero [m/s] Velocidad de crucero en AUTO (VELCRUCERO).
 * @param radio_wp [m] Radio de llegada al waypoint (RADIOWP).
 * @param lookahead [m] Distancia de anticipación del guiado (LOOKAHEAD).
 * @param declinacion [deg] Declinación magnética (DECLINACION).
 * @param manual_max [%] PWM máximo en MANUAL directo (MANUALMAX).
 * @param flags  Solo se usan los bits INVERT_MOTOR_L, INVERT_MOTOR_R, DIFFERENTIAL y MANUAL_PID; el resto va a 0.
 */
#ifdef MAVLINK_USE_CONVENIENCE_FUNCTIONS

static inline void mavlink_msg_ugv_config_drive_send(mavlink_channel_t chan, uint8_t target_system, uint8_t target_component, uint8_t result, float vel_max, float acel_max, float frenado_max, float vel_crucero, float radio_wp, float lookahead, float declinacion, uint8_t manual_max, uint8_t flags)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_UGV_CONFIG_DRIVE_LEN];
    _mav_put_float(buf, 0, vel_max);
    _mav_put_float(buf, 4, acel_max);
    _mav_put_float(buf, 8, frenado_max);
    _mav_put_float(buf, 12, vel_crucero);
    _mav_put_float(buf, 16, radio_wp);
    _mav_put_float(buf, 20, lookahead);
    _mav_put_float(buf, 24, declinacion);
    _mav_put_uint8_t(buf, 28, target_system);
    _mav_put_uint8_t(buf, 29, target_component);
    _mav_put_uint8_t(buf, 30, result);
    _mav_put_uint8_t(buf, 31, manual_max);
    _mav_put_uint8_t(buf, 32, flags);

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UGV_CONFIG_DRIVE, buf, MAVLINK_MSG_ID_UGV_CONFIG_DRIVE_MIN_LEN, MAVLINK_MSG_ID_UGV_CONFIG_DRIVE_LEN, MAVLINK_MSG_ID_UGV_CONFIG_DRIVE_CRC);
#else
    mavlink_ugv_config_drive_t packet;
    packet.vel_max = vel_max;
    packet.acel_max = acel_max;
    packet.frenado_max = frenado_max;
    packet.vel_crucero = vel_crucero;
    packet.radio_wp = radio_wp;
    packet.lookahead = lookahead;
    packet.declinacion = declinacion;
    packet.target_system = target_system;
    packet.target_component = target_component;
    packet.result = result;
    packet.manual_max = manual_max;
    packet.flags = flags;

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UGV_CONFIG_DRIVE, (const char *)&packet, MAVLINK_MSG_ID_UGV_CONFIG_DRIVE_MIN_LEN, MAVLINK_MSG_ID_UGV_CONFIG_DRIVE_LEN, MAVLINK_MSG_ID_UGV_CONFIG_DRIVE_CRC);
#endif
}

/**
 * @brief Send a ugv_config_drive message
 * @param chan MAVLink channel to send the message
 * @param struct The MAVLink struct to serialize
 */
static inline void mavlink_msg_ugv_config_drive_send_struct(mavlink_channel_t chan, const mavlink_ugv_config_drive_t* ugv_config_drive)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    mavlink_msg_ugv_config_drive_send(chan, ugv_config_drive->target_system, ugv_config_drive->target_component, ugv_config_drive->result, ugv_config_drive->vel_max, ugv_config_drive->acel_max, ugv_config_drive->frenado_max, ugv_config_drive->vel_crucero, ugv_config_drive->radio_wp, ugv_config_drive->lookahead, ugv_config_drive->declinacion, ugv_config_drive->manual_max, ugv_config_drive->flags);
#else
    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UGV_CONFIG_DRIVE, (const char *)ugv_config_drive, MAVLINK_MSG_ID_UGV_CONFIG_DRIVE_MIN_LEN, MAVLINK_MSG_ID_UGV_CONFIG_DRIVE_LEN, MAVLINK_MSG_ID_UGV_CONFIG_DRIVE_CRC);
#endif
}

#if MAVLINK_MSG_ID_UGV_CONFIG_DRIVE_LEN <= MAVLINK_MAX_PAYLOAD_LEN
/*
  This variant of _send() can be used to save stack space by reusing
  memory from the receive buffer.  The caller provides a
  mavlink_message_t which is the size of a full mavlink message. This
  is usually the receive buffer for the channel, and allows a reply to an
  incoming message with minimum stack space usage.
 */
static inline void mavlink_msg_ugv_config_drive_send_buf(mavlink_message_t *msgbuf, mavlink_channel_t chan,  uint8_t target_system, uint8_t target_component, uint8_t result, float vel_max, float acel_max, float frenado_max, float vel_crucero, float radio_wp, float lookahead, float declinacion, uint8_t manual_max, uint8_t flags)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char *buf = (char *)msgbuf;
    _mav_put_float(buf, 0, vel_max);
    _mav_put_float(buf, 4, acel_max);
    _mav_put_float(buf, 8, frenado_max);
    _mav_put_float(buf, 12, vel_crucero);
    _mav_put_float(buf, 16, radio_wp);
    _mav_put_float(buf, 20, lookahead);
    _mav_put_float(buf, 24, declinacion);
    _mav_put_uint8_t(buf, 28, target_system);
    _mav_put_uint8_t(buf, 29, target_component);
    _mav_put_uint8_t(buf, 30, result);
    _mav_put_uint8_t(buf, 31, manual_max);
    _mav_put_uint8_t(buf, 32, flags);

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UGV_CONFIG_DRIVE, buf, MAVLINK_MSG_ID_UGV_CONFIG_DRIVE_MIN_LEN, MAVLINK_MSG_ID_UGV_CONFIG_DRIVE_LEN, MAVLINK_MSG_ID_UGV_CONFIG_DRIVE_CRC);
#else
    mavlink_ugv_config_drive_t *packet = (mavlink_ugv_config_drive_t *)msgbuf;
    packet->vel_max = vel_max;
    packet->acel_max = acel_max;
    packet->frenado_max = frenado_max;
    packet->vel_crucero = vel_crucero;
    packet->radio_wp = radio_wp;
    packet->lookahead = lookahead;
    packet->declinacion = declinacion;
    packet->target_system = target_system;
    packet->target_component = target_component;
    packet->result = result;
    packet->manual_max = manual_max;
    packet->flags = flags;

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UGV_CONFIG_DRIVE, (const char *)packet, MAVLINK_MSG_ID_UGV_CONFIG_DRIVE_MIN_LEN, MAVLINK_MSG_ID_UGV_CONFIG_DRIVE_LEN, MAVLINK_MSG_ID_UGV_CONFIG_DRIVE_CRC);
#endif
}
#endif

#endif

// MESSAGE UGV_CONFIG_DRIVE UNPACKING


/**
 * @brief Get field target_system from ugv_config_drive message
 *
 * @return  Destino: ID de sistema (vehículo, o 255 = GCS en el eco).
 */
static inline uint8_t mavlink_msg_ugv_config_drive_get_target_system(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint8_t(msg,  28);
}

/**
 * @brief Get field target_component from ugv_config_drive message
 *
 * @return  Destino: ID de componente.
 */
static inline uint8_t mavlink_msg_ugv_config_drive_get_target_component(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint8_t(msg,  29);
}

/**
 * @brief Get field result from ugv_config_drive message
 *
 * @return  Solo en el eco. La GCS envía 3 (se ignora).
 */
static inline uint8_t mavlink_msg_ugv_config_drive_get_result(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint8_t(msg,  30);
}

/**
 * @brief Get field vel_max from ugv_config_drive message
 *
 * @return [m/s] Velocidad máxima (VELMAX).
 */
static inline float mavlink_msg_ugv_config_drive_get_vel_max(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  0);
}

/**
 * @brief Get field acel_max from ugv_config_drive message
 *
 * @return [m/s/s] Aceleración máxima (ACELMAX).
 */
static inline float mavlink_msg_ugv_config_drive_get_acel_max(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  4);
}

/**
 * @brief Get field frenado_max from ugv_config_drive message
 *
 * @return [m/s/s] Frenado máximo (FRENADOMAX).
 */
static inline float mavlink_msg_ugv_config_drive_get_frenado_max(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  8);
}

/**
 * @brief Get field vel_crucero from ugv_config_drive message
 *
 * @return [m/s] Velocidad de crucero en AUTO (VELCRUCERO).
 */
static inline float mavlink_msg_ugv_config_drive_get_vel_crucero(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  12);
}

/**
 * @brief Get field radio_wp from ugv_config_drive message
 *
 * @return [m] Radio de llegada al waypoint (RADIOWP).
 */
static inline float mavlink_msg_ugv_config_drive_get_radio_wp(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  16);
}

/**
 * @brief Get field lookahead from ugv_config_drive message
 *
 * @return [m] Distancia de anticipación del guiado (LOOKAHEAD).
 */
static inline float mavlink_msg_ugv_config_drive_get_lookahead(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  20);
}

/**
 * @brief Get field declinacion from ugv_config_drive message
 *
 * @return [deg] Declinación magnética (DECLINACION).
 */
static inline float mavlink_msg_ugv_config_drive_get_declinacion(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  24);
}

/**
 * @brief Get field manual_max from ugv_config_drive message
 *
 * @return [%] PWM máximo en MANUAL directo (MANUALMAX).
 */
static inline uint8_t mavlink_msg_ugv_config_drive_get_manual_max(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint8_t(msg,  31);
}

/**
 * @brief Get field flags from ugv_config_drive message
 *
 * @return  Solo se usan los bits INVERT_MOTOR_L, INVERT_MOTOR_R, DIFFERENTIAL y MANUAL_PID; el resto va a 0.
 */
static inline uint8_t mavlink_msg_ugv_config_drive_get_flags(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint8_t(msg,  32);
}

/**
 * @brief Decode a ugv_config_drive message into a struct
 *
 * @param msg The message to decode
 * @param ugv_config_drive C-struct to decode the message contents into
 */
static inline void mavlink_msg_ugv_config_drive_decode(const mavlink_message_t* msg, mavlink_ugv_config_drive_t* ugv_config_drive)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    ugv_config_drive->vel_max = mavlink_msg_ugv_config_drive_get_vel_max(msg);
    ugv_config_drive->acel_max = mavlink_msg_ugv_config_drive_get_acel_max(msg);
    ugv_config_drive->frenado_max = mavlink_msg_ugv_config_drive_get_frenado_max(msg);
    ugv_config_drive->vel_crucero = mavlink_msg_ugv_config_drive_get_vel_crucero(msg);
    ugv_config_drive->radio_wp = mavlink_msg_ugv_config_drive_get_radio_wp(msg);
    ugv_config_drive->lookahead = mavlink_msg_ugv_config_drive_get_lookahead(msg);
    ugv_config_drive->declinacion = mavlink_msg_ugv_config_drive_get_declinacion(msg);
    ugv_config_drive->target_system = mavlink_msg_ugv_config_drive_get_target_system(msg);
    ugv_config_drive->target_component = mavlink_msg_ugv_config_drive_get_target_component(msg);
    ugv_config_drive->result = mavlink_msg_ugv_config_drive_get_result(msg);
    ugv_config_drive->manual_max = mavlink_msg_ugv_config_drive_get_manual_max(msg);
    ugv_config_drive->flags = mavlink_msg_ugv_config_drive_get_flags(msg);
#else
        uint8_t len = msg->len < MAVLINK_MSG_ID_UGV_CONFIG_DRIVE_LEN? msg->len : MAVLINK_MSG_ID_UGV_CONFIG_DRIVE_LEN;
        memset(ugv_config_drive, 0, MAVLINK_MSG_ID_UGV_CONFIG_DRIVE_LEN);
    memcpy(ugv_config_drive, _MAV_PAYLOAD(msg), len);
#endif
}
