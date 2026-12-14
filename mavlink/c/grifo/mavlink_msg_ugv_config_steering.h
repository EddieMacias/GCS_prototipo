#pragma once
// MESSAGE UGV_CONFIG_STEERING PACKING

#include <stdint.h>

#define MAVLINK_MSG_ID_UGV_CONFIG_STEERING 42512


typedef struct __mavlink_ugv_config_steering_t {
 float angulo_max; /*< [deg] Ángulo de dirección máximo que puede pedir el guiado (ANGULOMAX).*/
 float angulo_izq; /*< [deg] Ángulo de las ruedas con PWMMIN (ANGIZQ).*/
 float angulo_der; /*< [deg] Ángulo de las ruedas con PWMMAX (ANGDER).*/
 float bias; /*< [deg] Trim de la dirección (BIAS).*/
 float vel_servo; /*< [deg/s] Velocidad de giro del servo (VELSERVO).*/
 uint16_t pwm_min; /*< [us] Pulso del servo a tope izquierdo (PWMMIN).*/
 uint16_t pwm_centro; /*< [us] Pulso del servo recto (PWMCENTRO).*/
 uint16_t pwm_max; /*< [us] Pulso del servo a tope derecho (PWMMAX).*/
 uint8_t target_system; /*<  Destino: ID de sistema (vehículo, o 255 = GCS en el eco).*/
 uint8_t target_component; /*<  Destino: ID de componente.*/
 uint8_t result; /*<  Solo en el eco. La GCS envía 3 (se ignora).*/
 uint8_t flags; /*<  Solo se usan los bits INVERT_SERVO; el resto va a 0.*/
} mavlink_ugv_config_steering_t;

#define MAVLINK_MSG_ID_UGV_CONFIG_STEERING_LEN 30
#define MAVLINK_MSG_ID_UGV_CONFIG_STEERING_MIN_LEN 30
#define MAVLINK_MSG_ID_42512_LEN 30
#define MAVLINK_MSG_ID_42512_MIN_LEN 30

#define MAVLINK_MSG_ID_UGV_CONFIG_STEERING_CRC 238
#define MAVLINK_MSG_ID_42512_CRC 238



#if MAVLINK_COMMAND_24BIT
#define MAVLINK_MESSAGE_INFO_UGV_CONFIG_STEERING { \
    42512, \
    "UGV_CONFIG_STEERING", \
    12, \
    {  { "target_system", NULL, MAVLINK_TYPE_UINT8_T, 0, 26, offsetof(mavlink_ugv_config_steering_t, target_system) }, \
         { "target_component", NULL, MAVLINK_TYPE_UINT8_T, 0, 27, offsetof(mavlink_ugv_config_steering_t, target_component) }, \
         { "result", NULL, MAVLINK_TYPE_UINT8_T, 0, 28, offsetof(mavlink_ugv_config_steering_t, result) }, \
         { "angulo_max", NULL, MAVLINK_TYPE_FLOAT, 0, 0, offsetof(mavlink_ugv_config_steering_t, angulo_max) }, \
         { "angulo_izq", NULL, MAVLINK_TYPE_FLOAT, 0, 4, offsetof(mavlink_ugv_config_steering_t, angulo_izq) }, \
         { "angulo_der", NULL, MAVLINK_TYPE_FLOAT, 0, 8, offsetof(mavlink_ugv_config_steering_t, angulo_der) }, \
         { "bias", NULL, MAVLINK_TYPE_FLOAT, 0, 12, offsetof(mavlink_ugv_config_steering_t, bias) }, \
         { "vel_servo", NULL, MAVLINK_TYPE_FLOAT, 0, 16, offsetof(mavlink_ugv_config_steering_t, vel_servo) }, \
         { "pwm_min", NULL, MAVLINK_TYPE_UINT16_T, 0, 20, offsetof(mavlink_ugv_config_steering_t, pwm_min) }, \
         { "pwm_centro", NULL, MAVLINK_TYPE_UINT16_T, 0, 22, offsetof(mavlink_ugv_config_steering_t, pwm_centro) }, \
         { "pwm_max", NULL, MAVLINK_TYPE_UINT16_T, 0, 24, offsetof(mavlink_ugv_config_steering_t, pwm_max) }, \
         { "flags", NULL, MAVLINK_TYPE_UINT8_T, 0, 29, offsetof(mavlink_ugv_config_steering_t, flags) }, \
         } \
}
#else
#define MAVLINK_MESSAGE_INFO_UGV_CONFIG_STEERING { \
    "UGV_CONFIG_STEERING", \
    12, \
    {  { "target_system", NULL, MAVLINK_TYPE_UINT8_T, 0, 26, offsetof(mavlink_ugv_config_steering_t, target_system) }, \
         { "target_component", NULL, MAVLINK_TYPE_UINT8_T, 0, 27, offsetof(mavlink_ugv_config_steering_t, target_component) }, \
         { "result", NULL, MAVLINK_TYPE_UINT8_T, 0, 28, offsetof(mavlink_ugv_config_steering_t, result) }, \
         { "angulo_max", NULL, MAVLINK_TYPE_FLOAT, 0, 0, offsetof(mavlink_ugv_config_steering_t, angulo_max) }, \
         { "angulo_izq", NULL, MAVLINK_TYPE_FLOAT, 0, 4, offsetof(mavlink_ugv_config_steering_t, angulo_izq) }, \
         { "angulo_der", NULL, MAVLINK_TYPE_FLOAT, 0, 8, offsetof(mavlink_ugv_config_steering_t, angulo_der) }, \
         { "bias", NULL, MAVLINK_TYPE_FLOAT, 0, 12, offsetof(mavlink_ugv_config_steering_t, bias) }, \
         { "vel_servo", NULL, MAVLINK_TYPE_FLOAT, 0, 16, offsetof(mavlink_ugv_config_steering_t, vel_servo) }, \
         { "pwm_min", NULL, MAVLINK_TYPE_UINT16_T, 0, 20, offsetof(mavlink_ugv_config_steering_t, pwm_min) }, \
         { "pwm_centro", NULL, MAVLINK_TYPE_UINT16_T, 0, 22, offsetof(mavlink_ugv_config_steering_t, pwm_centro) }, \
         { "pwm_max", NULL, MAVLINK_TYPE_UINT16_T, 0, 24, offsetof(mavlink_ugv_config_steering_t, pwm_max) }, \
         { "flags", NULL, MAVLINK_TYPE_UINT8_T, 0, 29, offsetof(mavlink_ugv_config_steering_t, flags) }, \
         } \
}
#endif

/**
 * @brief Pack a ugv_config_steering message
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param msg The MAVLink message to compress the data into
 *
 * @param target_system  Destino: ID de sistema (vehículo, o 255 = GCS en el eco).
 * @param target_component  Destino: ID de componente.
 * @param result  Solo en el eco. La GCS envía 3 (se ignora).
 * @param angulo_max [deg] Ángulo de dirección máximo que puede pedir el guiado (ANGULOMAX).
 * @param angulo_izq [deg] Ángulo de las ruedas con PWMMIN (ANGIZQ).
 * @param angulo_der [deg] Ángulo de las ruedas con PWMMAX (ANGDER).
 * @param bias [deg] Trim de la dirección (BIAS).
 * @param vel_servo [deg/s] Velocidad de giro del servo (VELSERVO).
 * @param pwm_min [us] Pulso del servo a tope izquierdo (PWMMIN).
 * @param pwm_centro [us] Pulso del servo recto (PWMCENTRO).
 * @param pwm_max [us] Pulso del servo a tope derecho (PWMMAX).
 * @param flags  Solo se usan los bits INVERT_SERVO; el resto va a 0.
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_ugv_config_steering_pack(uint8_t system_id, uint8_t component_id, mavlink_message_t* msg,
                               uint8_t target_system, uint8_t target_component, uint8_t result, float angulo_max, float angulo_izq, float angulo_der, float bias, float vel_servo, uint16_t pwm_min, uint16_t pwm_centro, uint16_t pwm_max, uint8_t flags)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_UGV_CONFIG_STEERING_LEN];
    _mav_put_float(buf, 0, angulo_max);
    _mav_put_float(buf, 4, angulo_izq);
    _mav_put_float(buf, 8, angulo_der);
    _mav_put_float(buf, 12, bias);
    _mav_put_float(buf, 16, vel_servo);
    _mav_put_uint16_t(buf, 20, pwm_min);
    _mav_put_uint16_t(buf, 22, pwm_centro);
    _mav_put_uint16_t(buf, 24, pwm_max);
    _mav_put_uint8_t(buf, 26, target_system);
    _mav_put_uint8_t(buf, 27, target_component);
    _mav_put_uint8_t(buf, 28, result);
    _mav_put_uint8_t(buf, 29, flags);

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_UGV_CONFIG_STEERING_LEN);
#else
    mavlink_ugv_config_steering_t packet;
    packet.angulo_max = angulo_max;
    packet.angulo_izq = angulo_izq;
    packet.angulo_der = angulo_der;
    packet.bias = bias;
    packet.vel_servo = vel_servo;
    packet.pwm_min = pwm_min;
    packet.pwm_centro = pwm_centro;
    packet.pwm_max = pwm_max;
    packet.target_system = target_system;
    packet.target_component = target_component;
    packet.result = result;
    packet.flags = flags;

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_UGV_CONFIG_STEERING_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_UGV_CONFIG_STEERING;
    return mavlink_finalize_message(msg, system_id, component_id, MAVLINK_MSG_ID_UGV_CONFIG_STEERING_MIN_LEN, MAVLINK_MSG_ID_UGV_CONFIG_STEERING_LEN, MAVLINK_MSG_ID_UGV_CONFIG_STEERING_CRC);
}

/**
 * @brief Pack a ugv_config_steering message
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param status MAVLink status structure
 * @param msg The MAVLink message to compress the data into
 *
 * @param target_system  Destino: ID de sistema (vehículo, o 255 = GCS en el eco).
 * @param target_component  Destino: ID de componente.
 * @param result  Solo en el eco. La GCS envía 3 (se ignora).
 * @param angulo_max [deg] Ángulo de dirección máximo que puede pedir el guiado (ANGULOMAX).
 * @param angulo_izq [deg] Ángulo de las ruedas con PWMMIN (ANGIZQ).
 * @param angulo_der [deg] Ángulo de las ruedas con PWMMAX (ANGDER).
 * @param bias [deg] Trim de la dirección (BIAS).
 * @param vel_servo [deg/s] Velocidad de giro del servo (VELSERVO).
 * @param pwm_min [us] Pulso del servo a tope izquierdo (PWMMIN).
 * @param pwm_centro [us] Pulso del servo recto (PWMCENTRO).
 * @param pwm_max [us] Pulso del servo a tope derecho (PWMMAX).
 * @param flags  Solo se usan los bits INVERT_SERVO; el resto va a 0.
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_ugv_config_steering_pack_status(uint8_t system_id, uint8_t component_id, mavlink_status_t *_status, mavlink_message_t* msg,
                               uint8_t target_system, uint8_t target_component, uint8_t result, float angulo_max, float angulo_izq, float angulo_der, float bias, float vel_servo, uint16_t pwm_min, uint16_t pwm_centro, uint16_t pwm_max, uint8_t flags)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_UGV_CONFIG_STEERING_LEN];
    _mav_put_float(buf, 0, angulo_max);
    _mav_put_float(buf, 4, angulo_izq);
    _mav_put_float(buf, 8, angulo_der);
    _mav_put_float(buf, 12, bias);
    _mav_put_float(buf, 16, vel_servo);
    _mav_put_uint16_t(buf, 20, pwm_min);
    _mav_put_uint16_t(buf, 22, pwm_centro);
    _mav_put_uint16_t(buf, 24, pwm_max);
    _mav_put_uint8_t(buf, 26, target_system);
    _mav_put_uint8_t(buf, 27, target_component);
    _mav_put_uint8_t(buf, 28, result);
    _mav_put_uint8_t(buf, 29, flags);

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_UGV_CONFIG_STEERING_LEN);
#else
    mavlink_ugv_config_steering_t packet;
    packet.angulo_max = angulo_max;
    packet.angulo_izq = angulo_izq;
    packet.angulo_der = angulo_der;
    packet.bias = bias;
    packet.vel_servo = vel_servo;
    packet.pwm_min = pwm_min;
    packet.pwm_centro = pwm_centro;
    packet.pwm_max = pwm_max;
    packet.target_system = target_system;
    packet.target_component = target_component;
    packet.result = result;
    packet.flags = flags;

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_UGV_CONFIG_STEERING_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_UGV_CONFIG_STEERING;
#if MAVLINK_CRC_EXTRA
    return mavlink_finalize_message_buffer(msg, system_id, component_id, _status, MAVLINK_MSG_ID_UGV_CONFIG_STEERING_MIN_LEN, MAVLINK_MSG_ID_UGV_CONFIG_STEERING_LEN, MAVLINK_MSG_ID_UGV_CONFIG_STEERING_CRC);
#else
    return mavlink_finalize_message_buffer(msg, system_id, component_id, _status, MAVLINK_MSG_ID_UGV_CONFIG_STEERING_MIN_LEN, MAVLINK_MSG_ID_UGV_CONFIG_STEERING_LEN);
#endif
}

/**
 * @brief Pack a ugv_config_steering message on a channel
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param chan The MAVLink channel this message will be sent over
 * @param msg The MAVLink message to compress the data into
 * @param target_system  Destino: ID de sistema (vehículo, o 255 = GCS en el eco).
 * @param target_component  Destino: ID de componente.
 * @param result  Solo en el eco. La GCS envía 3 (se ignora).
 * @param angulo_max [deg] Ángulo de dirección máximo que puede pedir el guiado (ANGULOMAX).
 * @param angulo_izq [deg] Ángulo de las ruedas con PWMMIN (ANGIZQ).
 * @param angulo_der [deg] Ángulo de las ruedas con PWMMAX (ANGDER).
 * @param bias [deg] Trim de la dirección (BIAS).
 * @param vel_servo [deg/s] Velocidad de giro del servo (VELSERVO).
 * @param pwm_min [us] Pulso del servo a tope izquierdo (PWMMIN).
 * @param pwm_centro [us] Pulso del servo recto (PWMCENTRO).
 * @param pwm_max [us] Pulso del servo a tope derecho (PWMMAX).
 * @param flags  Solo se usan los bits INVERT_SERVO; el resto va a 0.
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_ugv_config_steering_pack_chan(uint8_t system_id, uint8_t component_id, uint8_t chan,
                               mavlink_message_t* msg,
                                   uint8_t target_system,uint8_t target_component,uint8_t result,float angulo_max,float angulo_izq,float angulo_der,float bias,float vel_servo,uint16_t pwm_min,uint16_t pwm_centro,uint16_t pwm_max,uint8_t flags)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_UGV_CONFIG_STEERING_LEN];
    _mav_put_float(buf, 0, angulo_max);
    _mav_put_float(buf, 4, angulo_izq);
    _mav_put_float(buf, 8, angulo_der);
    _mav_put_float(buf, 12, bias);
    _mav_put_float(buf, 16, vel_servo);
    _mav_put_uint16_t(buf, 20, pwm_min);
    _mav_put_uint16_t(buf, 22, pwm_centro);
    _mav_put_uint16_t(buf, 24, pwm_max);
    _mav_put_uint8_t(buf, 26, target_system);
    _mav_put_uint8_t(buf, 27, target_component);
    _mav_put_uint8_t(buf, 28, result);
    _mav_put_uint8_t(buf, 29, flags);

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_UGV_CONFIG_STEERING_LEN);
#else
    mavlink_ugv_config_steering_t packet;
    packet.angulo_max = angulo_max;
    packet.angulo_izq = angulo_izq;
    packet.angulo_der = angulo_der;
    packet.bias = bias;
    packet.vel_servo = vel_servo;
    packet.pwm_min = pwm_min;
    packet.pwm_centro = pwm_centro;
    packet.pwm_max = pwm_max;
    packet.target_system = target_system;
    packet.target_component = target_component;
    packet.result = result;
    packet.flags = flags;

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_UGV_CONFIG_STEERING_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_UGV_CONFIG_STEERING;
    return mavlink_finalize_message_chan(msg, system_id, component_id, chan, MAVLINK_MSG_ID_UGV_CONFIG_STEERING_MIN_LEN, MAVLINK_MSG_ID_UGV_CONFIG_STEERING_LEN, MAVLINK_MSG_ID_UGV_CONFIG_STEERING_CRC);
}

/**
 * @brief Encode a ugv_config_steering struct
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param msg The MAVLink message to compress the data into
 * @param ugv_config_steering C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_ugv_config_steering_encode(uint8_t system_id, uint8_t component_id, mavlink_message_t* msg, const mavlink_ugv_config_steering_t* ugv_config_steering)
{
    return mavlink_msg_ugv_config_steering_pack(system_id, component_id, msg, ugv_config_steering->target_system, ugv_config_steering->target_component, ugv_config_steering->result, ugv_config_steering->angulo_max, ugv_config_steering->angulo_izq, ugv_config_steering->angulo_der, ugv_config_steering->bias, ugv_config_steering->vel_servo, ugv_config_steering->pwm_min, ugv_config_steering->pwm_centro, ugv_config_steering->pwm_max, ugv_config_steering->flags);
}

/**
 * @brief Encode a ugv_config_steering struct on a channel
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param chan The MAVLink channel this message will be sent over
 * @param msg The MAVLink message to compress the data into
 * @param ugv_config_steering C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_ugv_config_steering_encode_chan(uint8_t system_id, uint8_t component_id, uint8_t chan, mavlink_message_t* msg, const mavlink_ugv_config_steering_t* ugv_config_steering)
{
    return mavlink_msg_ugv_config_steering_pack_chan(system_id, component_id, chan, msg, ugv_config_steering->target_system, ugv_config_steering->target_component, ugv_config_steering->result, ugv_config_steering->angulo_max, ugv_config_steering->angulo_izq, ugv_config_steering->angulo_der, ugv_config_steering->bias, ugv_config_steering->vel_servo, ugv_config_steering->pwm_min, ugv_config_steering->pwm_centro, ugv_config_steering->pwm_max, ugv_config_steering->flags);
}

/**
 * @brief Encode a ugv_config_steering struct with provided status structure
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param status MAVLink status structure
 * @param msg The MAVLink message to compress the data into
 * @param ugv_config_steering C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_ugv_config_steering_encode_status(uint8_t system_id, uint8_t component_id, mavlink_status_t* _status, mavlink_message_t* msg, const mavlink_ugv_config_steering_t* ugv_config_steering)
{
    return mavlink_msg_ugv_config_steering_pack_status(system_id, component_id, _status, msg,  ugv_config_steering->target_system, ugv_config_steering->target_component, ugv_config_steering->result, ugv_config_steering->angulo_max, ugv_config_steering->angulo_izq, ugv_config_steering->angulo_der, ugv_config_steering->bias, ugv_config_steering->vel_servo, ugv_config_steering->pwm_min, ugv_config_steering->pwm_centro, ugv_config_steering->pwm_max, ugv_config_steering->flags);
}

/**
 * @brief Send a ugv_config_steering message
 * @param chan MAVLink channel to send the message
 *
 * @param target_system  Destino: ID de sistema (vehículo, o 255 = GCS en el eco).
 * @param target_component  Destino: ID de componente.
 * @param result  Solo en el eco. La GCS envía 3 (se ignora).
 * @param angulo_max [deg] Ángulo de dirección máximo que puede pedir el guiado (ANGULOMAX).
 * @param angulo_izq [deg] Ángulo de las ruedas con PWMMIN (ANGIZQ).
 * @param angulo_der [deg] Ángulo de las ruedas con PWMMAX (ANGDER).
 * @param bias [deg] Trim de la dirección (BIAS).
 * @param vel_servo [deg/s] Velocidad de giro del servo (VELSERVO).
 * @param pwm_min [us] Pulso del servo a tope izquierdo (PWMMIN).
 * @param pwm_centro [us] Pulso del servo recto (PWMCENTRO).
 * @param pwm_max [us] Pulso del servo a tope derecho (PWMMAX).
 * @param flags  Solo se usan los bits INVERT_SERVO; el resto va a 0.
 */
#ifdef MAVLINK_USE_CONVENIENCE_FUNCTIONS

static inline void mavlink_msg_ugv_config_steering_send(mavlink_channel_t chan, uint8_t target_system, uint8_t target_component, uint8_t result, float angulo_max, float angulo_izq, float angulo_der, float bias, float vel_servo, uint16_t pwm_min, uint16_t pwm_centro, uint16_t pwm_max, uint8_t flags)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_UGV_CONFIG_STEERING_LEN];
    _mav_put_float(buf, 0, angulo_max);
    _mav_put_float(buf, 4, angulo_izq);
    _mav_put_float(buf, 8, angulo_der);
    _mav_put_float(buf, 12, bias);
    _mav_put_float(buf, 16, vel_servo);
    _mav_put_uint16_t(buf, 20, pwm_min);
    _mav_put_uint16_t(buf, 22, pwm_centro);
    _mav_put_uint16_t(buf, 24, pwm_max);
    _mav_put_uint8_t(buf, 26, target_system);
    _mav_put_uint8_t(buf, 27, target_component);
    _mav_put_uint8_t(buf, 28, result);
    _mav_put_uint8_t(buf, 29, flags);

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UGV_CONFIG_STEERING, buf, MAVLINK_MSG_ID_UGV_CONFIG_STEERING_MIN_LEN, MAVLINK_MSG_ID_UGV_CONFIG_STEERING_LEN, MAVLINK_MSG_ID_UGV_CONFIG_STEERING_CRC);
#else
    mavlink_ugv_config_steering_t packet;
    packet.angulo_max = angulo_max;
    packet.angulo_izq = angulo_izq;
    packet.angulo_der = angulo_der;
    packet.bias = bias;
    packet.vel_servo = vel_servo;
    packet.pwm_min = pwm_min;
    packet.pwm_centro = pwm_centro;
    packet.pwm_max = pwm_max;
    packet.target_system = target_system;
    packet.target_component = target_component;
    packet.result = result;
    packet.flags = flags;

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UGV_CONFIG_STEERING, (const char *)&packet, MAVLINK_MSG_ID_UGV_CONFIG_STEERING_MIN_LEN, MAVLINK_MSG_ID_UGV_CONFIG_STEERING_LEN, MAVLINK_MSG_ID_UGV_CONFIG_STEERING_CRC);
#endif
}

/**
 * @brief Send a ugv_config_steering message
 * @param chan MAVLink channel to send the message
 * @param struct The MAVLink struct to serialize
 */
static inline void mavlink_msg_ugv_config_steering_send_struct(mavlink_channel_t chan, const mavlink_ugv_config_steering_t* ugv_config_steering)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    mavlink_msg_ugv_config_steering_send(chan, ugv_config_steering->target_system, ugv_config_steering->target_component, ugv_config_steering->result, ugv_config_steering->angulo_max, ugv_config_steering->angulo_izq, ugv_config_steering->angulo_der, ugv_config_steering->bias, ugv_config_steering->vel_servo, ugv_config_steering->pwm_min, ugv_config_steering->pwm_centro, ugv_config_steering->pwm_max, ugv_config_steering->flags);
#else
    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UGV_CONFIG_STEERING, (const char *)ugv_config_steering, MAVLINK_MSG_ID_UGV_CONFIG_STEERING_MIN_LEN, MAVLINK_MSG_ID_UGV_CONFIG_STEERING_LEN, MAVLINK_MSG_ID_UGV_CONFIG_STEERING_CRC);
#endif
}

#if MAVLINK_MSG_ID_UGV_CONFIG_STEERING_LEN <= MAVLINK_MAX_PAYLOAD_LEN
/*
  This variant of _send() can be used to save stack space by reusing
  memory from the receive buffer.  The caller provides a
  mavlink_message_t which is the size of a full mavlink message. This
  is usually the receive buffer for the channel, and allows a reply to an
  incoming message with minimum stack space usage.
 */
static inline void mavlink_msg_ugv_config_steering_send_buf(mavlink_message_t *msgbuf, mavlink_channel_t chan,  uint8_t target_system, uint8_t target_component, uint8_t result, float angulo_max, float angulo_izq, float angulo_der, float bias, float vel_servo, uint16_t pwm_min, uint16_t pwm_centro, uint16_t pwm_max, uint8_t flags)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char *buf = (char *)msgbuf;
    _mav_put_float(buf, 0, angulo_max);
    _mav_put_float(buf, 4, angulo_izq);
    _mav_put_float(buf, 8, angulo_der);
    _mav_put_float(buf, 12, bias);
    _mav_put_float(buf, 16, vel_servo);
    _mav_put_uint16_t(buf, 20, pwm_min);
    _mav_put_uint16_t(buf, 22, pwm_centro);
    _mav_put_uint16_t(buf, 24, pwm_max);
    _mav_put_uint8_t(buf, 26, target_system);
    _mav_put_uint8_t(buf, 27, target_component);
    _mav_put_uint8_t(buf, 28, result);
    _mav_put_uint8_t(buf, 29, flags);

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UGV_CONFIG_STEERING, buf, MAVLINK_MSG_ID_UGV_CONFIG_STEERING_MIN_LEN, MAVLINK_MSG_ID_UGV_CONFIG_STEERING_LEN, MAVLINK_MSG_ID_UGV_CONFIG_STEERING_CRC);
#else
    mavlink_ugv_config_steering_t *packet = (mavlink_ugv_config_steering_t *)msgbuf;
    packet->angulo_max = angulo_max;
    packet->angulo_izq = angulo_izq;
    packet->angulo_der = angulo_der;
    packet->bias = bias;
    packet->vel_servo = vel_servo;
    packet->pwm_min = pwm_min;
    packet->pwm_centro = pwm_centro;
    packet->pwm_max = pwm_max;
    packet->target_system = target_system;
    packet->target_component = target_component;
    packet->result = result;
    packet->flags = flags;

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UGV_CONFIG_STEERING, (const char *)packet, MAVLINK_MSG_ID_UGV_CONFIG_STEERING_MIN_LEN, MAVLINK_MSG_ID_UGV_CONFIG_STEERING_LEN, MAVLINK_MSG_ID_UGV_CONFIG_STEERING_CRC);
#endif
}
#endif

#endif

// MESSAGE UGV_CONFIG_STEERING UNPACKING


/**
 * @brief Get field target_system from ugv_config_steering message
 *
 * @return  Destino: ID de sistema (vehículo, o 255 = GCS en el eco).
 */
static inline uint8_t mavlink_msg_ugv_config_steering_get_target_system(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint8_t(msg,  26);
}

/**
 * @brief Get field target_component from ugv_config_steering message
 *
 * @return  Destino: ID de componente.
 */
static inline uint8_t mavlink_msg_ugv_config_steering_get_target_component(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint8_t(msg,  27);
}

/**
 * @brief Get field result from ugv_config_steering message
 *
 * @return  Solo en el eco. La GCS envía 3 (se ignora).
 */
static inline uint8_t mavlink_msg_ugv_config_steering_get_result(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint8_t(msg,  28);
}

/**
 * @brief Get field angulo_max from ugv_config_steering message
 *
 * @return [deg] Ángulo de dirección máximo que puede pedir el guiado (ANGULOMAX).
 */
static inline float mavlink_msg_ugv_config_steering_get_angulo_max(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  0);
}

/**
 * @brief Get field angulo_izq from ugv_config_steering message
 *
 * @return [deg] Ángulo de las ruedas con PWMMIN (ANGIZQ).
 */
static inline float mavlink_msg_ugv_config_steering_get_angulo_izq(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  4);
}

/**
 * @brief Get field angulo_der from ugv_config_steering message
 *
 * @return [deg] Ángulo de las ruedas con PWMMAX (ANGDER).
 */
static inline float mavlink_msg_ugv_config_steering_get_angulo_der(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  8);
}

/**
 * @brief Get field bias from ugv_config_steering message
 *
 * @return [deg] Trim de la dirección (BIAS).
 */
static inline float mavlink_msg_ugv_config_steering_get_bias(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  12);
}

/**
 * @brief Get field vel_servo from ugv_config_steering message
 *
 * @return [deg/s] Velocidad de giro del servo (VELSERVO).
 */
static inline float mavlink_msg_ugv_config_steering_get_vel_servo(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  16);
}

/**
 * @brief Get field pwm_min from ugv_config_steering message
 *
 * @return [us] Pulso del servo a tope izquierdo (PWMMIN).
 */
static inline uint16_t mavlink_msg_ugv_config_steering_get_pwm_min(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint16_t(msg,  20);
}

/**
 * @brief Get field pwm_centro from ugv_config_steering message
 *
 * @return [us] Pulso del servo recto (PWMCENTRO).
 */
static inline uint16_t mavlink_msg_ugv_config_steering_get_pwm_centro(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint16_t(msg,  22);
}

/**
 * @brief Get field pwm_max from ugv_config_steering message
 *
 * @return [us] Pulso del servo a tope derecho (PWMMAX).
 */
static inline uint16_t mavlink_msg_ugv_config_steering_get_pwm_max(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint16_t(msg,  24);
}

/**
 * @brief Get field flags from ugv_config_steering message
 *
 * @return  Solo se usan los bits INVERT_SERVO; el resto va a 0.
 */
static inline uint8_t mavlink_msg_ugv_config_steering_get_flags(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint8_t(msg,  29);
}

/**
 * @brief Decode a ugv_config_steering message into a struct
 *
 * @param msg The message to decode
 * @param ugv_config_steering C-struct to decode the message contents into
 */
static inline void mavlink_msg_ugv_config_steering_decode(const mavlink_message_t* msg, mavlink_ugv_config_steering_t* ugv_config_steering)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    ugv_config_steering->angulo_max = mavlink_msg_ugv_config_steering_get_angulo_max(msg);
    ugv_config_steering->angulo_izq = mavlink_msg_ugv_config_steering_get_angulo_izq(msg);
    ugv_config_steering->angulo_der = mavlink_msg_ugv_config_steering_get_angulo_der(msg);
    ugv_config_steering->bias = mavlink_msg_ugv_config_steering_get_bias(msg);
    ugv_config_steering->vel_servo = mavlink_msg_ugv_config_steering_get_vel_servo(msg);
    ugv_config_steering->pwm_min = mavlink_msg_ugv_config_steering_get_pwm_min(msg);
    ugv_config_steering->pwm_centro = mavlink_msg_ugv_config_steering_get_pwm_centro(msg);
    ugv_config_steering->pwm_max = mavlink_msg_ugv_config_steering_get_pwm_max(msg);
    ugv_config_steering->target_system = mavlink_msg_ugv_config_steering_get_target_system(msg);
    ugv_config_steering->target_component = mavlink_msg_ugv_config_steering_get_target_component(msg);
    ugv_config_steering->result = mavlink_msg_ugv_config_steering_get_result(msg);
    ugv_config_steering->flags = mavlink_msg_ugv_config_steering_get_flags(msg);
#else
        uint8_t len = msg->len < MAVLINK_MSG_ID_UGV_CONFIG_STEERING_LEN? msg->len : MAVLINK_MSG_ID_UGV_CONFIG_STEERING_LEN;
        memset(ugv_config_steering, 0, MAVLINK_MSG_ID_UGV_CONFIG_STEERING_LEN);
    memcpy(ugv_config_steering, _MAV_PAYLOAD(msg), len);
#endif
}
