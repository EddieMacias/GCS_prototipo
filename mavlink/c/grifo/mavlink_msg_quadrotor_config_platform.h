#pragma once
// MESSAGE QUADROTOR_CONFIG_PLATFORM PACKING

#include <stdint.h>

#define MAVLINK_MSG_ID_QUADROTOR_CONFIG_PLATFORM 42511


typedef struct __mavlink_quadrotor_config_platform_t {
 float masa; /*< [kg] Masa al despegue (MASAUAV).*/
 float helice; /*< [in] Diámetro de la hélice (HELICE).*/
 float inclinacion_max; /*< [deg] Inclinación máxima (INCLINACIONMAX).*/
 float vel_ascenso; /*< [m/s] Velocidad de ascenso (VELASCENSO).*/
 float vel_descenso; /*< [m/s] Velocidad de descenso (VELDESCENSO).*/
 float alt_max; /*< [m] Altura máxima (ALTMAX).*/
 float fs_datalink; /*< [s] Sin datalink → acción tras (FSUAV).*/
 float vcelda_aviso; /*< [V] Aviso de batería, por celda.*/
 float vcelda_crit; /*< [V] Batería crítica → RTL, por celda.*/
 float vcelda_hold; /*< [V] Protección → aterrizar, por celda.*/
 uint16_t dist_motores; /*< [mm] Distancia entre motores en diagonal (DISTMOTORES).*/
 uint16_t kv; /*<  Constante KV de los motores (KV).*/
 uint16_t empuje_max; /*< [g] Empuje máximo por motor (EMPUJEMAX).*/
 uint16_t capacidad; /*< [mAh] Capacidad de la batería.*/
 uint8_t target_system; /*<  Destino: ID de sistema (vehículo, o 255 = GCS en el eco).*/
 uint8_t target_component; /*<  Destino: ID de componente.*/
 uint8_t result; /*<  Solo en el eco. La GCS envía 3 (se ignora).*/
 uint8_t configuracion; /*<  0 = Quad X, 1 = Quad + (CONFIGUAV).*/
 uint8_t accion_fs; /*<  0 = RTL, 1 = aterrizar, 2 = mantener posición (ACCIONFS).*/
 uint8_t celdas; /*<  Celdas de la batería: 0 = detectar, 3..6.*/
} mavlink_quadrotor_config_platform_t;

#define MAVLINK_MSG_ID_QUADROTOR_CONFIG_PLATFORM_LEN 54
#define MAVLINK_MSG_ID_QUADROTOR_CONFIG_PLATFORM_MIN_LEN 54
#define MAVLINK_MSG_ID_42511_LEN 54
#define MAVLINK_MSG_ID_42511_MIN_LEN 54

#define MAVLINK_MSG_ID_QUADROTOR_CONFIG_PLATFORM_CRC 166
#define MAVLINK_MSG_ID_42511_CRC 166



#if MAVLINK_COMMAND_24BIT
#define MAVLINK_MESSAGE_INFO_QUADROTOR_CONFIG_PLATFORM { \
    42511, \
    "QUADROTOR_CONFIG_PLATFORM", \
    20, \
    {  { "target_system", NULL, MAVLINK_TYPE_UINT8_T, 0, 48, offsetof(mavlink_quadrotor_config_platform_t, target_system) }, \
         { "target_component", NULL, MAVLINK_TYPE_UINT8_T, 0, 49, offsetof(mavlink_quadrotor_config_platform_t, target_component) }, \
         { "result", NULL, MAVLINK_TYPE_UINT8_T, 0, 50, offsetof(mavlink_quadrotor_config_platform_t, result) }, \
         { "configuracion", NULL, MAVLINK_TYPE_UINT8_T, 0, 51, offsetof(mavlink_quadrotor_config_platform_t, configuracion) }, \
         { "masa", NULL, MAVLINK_TYPE_FLOAT, 0, 0, offsetof(mavlink_quadrotor_config_platform_t, masa) }, \
         { "dist_motores", NULL, MAVLINK_TYPE_UINT16_T, 0, 40, offsetof(mavlink_quadrotor_config_platform_t, dist_motores) }, \
         { "kv", NULL, MAVLINK_TYPE_UINT16_T, 0, 42, offsetof(mavlink_quadrotor_config_platform_t, kv) }, \
         { "helice", NULL, MAVLINK_TYPE_FLOAT, 0, 4, offsetof(mavlink_quadrotor_config_platform_t, helice) }, \
         { "empuje_max", NULL, MAVLINK_TYPE_UINT16_T, 0, 44, offsetof(mavlink_quadrotor_config_platform_t, empuje_max) }, \
         { "inclinacion_max", NULL, MAVLINK_TYPE_FLOAT, 0, 8, offsetof(mavlink_quadrotor_config_platform_t, inclinacion_max) }, \
         { "vel_ascenso", NULL, MAVLINK_TYPE_FLOAT, 0, 12, offsetof(mavlink_quadrotor_config_platform_t, vel_ascenso) }, \
         { "vel_descenso", NULL, MAVLINK_TYPE_FLOAT, 0, 16, offsetof(mavlink_quadrotor_config_platform_t, vel_descenso) }, \
         { "alt_max", NULL, MAVLINK_TYPE_FLOAT, 0, 20, offsetof(mavlink_quadrotor_config_platform_t, alt_max) }, \
         { "fs_datalink", NULL, MAVLINK_TYPE_FLOAT, 0, 24, offsetof(mavlink_quadrotor_config_platform_t, fs_datalink) }, \
         { "accion_fs", NULL, MAVLINK_TYPE_UINT8_T, 0, 52, offsetof(mavlink_quadrotor_config_platform_t, accion_fs) }, \
         { "celdas", NULL, MAVLINK_TYPE_UINT8_T, 0, 53, offsetof(mavlink_quadrotor_config_platform_t, celdas) }, \
         { "capacidad", NULL, MAVLINK_TYPE_UINT16_T, 0, 46, offsetof(mavlink_quadrotor_config_platform_t, capacidad) }, \
         { "vcelda_aviso", NULL, MAVLINK_TYPE_FLOAT, 0, 28, offsetof(mavlink_quadrotor_config_platform_t, vcelda_aviso) }, \
         { "vcelda_crit", NULL, MAVLINK_TYPE_FLOAT, 0, 32, offsetof(mavlink_quadrotor_config_platform_t, vcelda_crit) }, \
         { "vcelda_hold", NULL, MAVLINK_TYPE_FLOAT, 0, 36, offsetof(mavlink_quadrotor_config_platform_t, vcelda_hold) }, \
         } \
}
#else
#define MAVLINK_MESSAGE_INFO_QUADROTOR_CONFIG_PLATFORM { \
    "QUADROTOR_CONFIG_PLATFORM", \
    20, \
    {  { "target_system", NULL, MAVLINK_TYPE_UINT8_T, 0, 48, offsetof(mavlink_quadrotor_config_platform_t, target_system) }, \
         { "target_component", NULL, MAVLINK_TYPE_UINT8_T, 0, 49, offsetof(mavlink_quadrotor_config_platform_t, target_component) }, \
         { "result", NULL, MAVLINK_TYPE_UINT8_T, 0, 50, offsetof(mavlink_quadrotor_config_platform_t, result) }, \
         { "configuracion", NULL, MAVLINK_TYPE_UINT8_T, 0, 51, offsetof(mavlink_quadrotor_config_platform_t, configuracion) }, \
         { "masa", NULL, MAVLINK_TYPE_FLOAT, 0, 0, offsetof(mavlink_quadrotor_config_platform_t, masa) }, \
         { "dist_motores", NULL, MAVLINK_TYPE_UINT16_T, 0, 40, offsetof(mavlink_quadrotor_config_platform_t, dist_motores) }, \
         { "kv", NULL, MAVLINK_TYPE_UINT16_T, 0, 42, offsetof(mavlink_quadrotor_config_platform_t, kv) }, \
         { "helice", NULL, MAVLINK_TYPE_FLOAT, 0, 4, offsetof(mavlink_quadrotor_config_platform_t, helice) }, \
         { "empuje_max", NULL, MAVLINK_TYPE_UINT16_T, 0, 44, offsetof(mavlink_quadrotor_config_platform_t, empuje_max) }, \
         { "inclinacion_max", NULL, MAVLINK_TYPE_FLOAT, 0, 8, offsetof(mavlink_quadrotor_config_platform_t, inclinacion_max) }, \
         { "vel_ascenso", NULL, MAVLINK_TYPE_FLOAT, 0, 12, offsetof(mavlink_quadrotor_config_platform_t, vel_ascenso) }, \
         { "vel_descenso", NULL, MAVLINK_TYPE_FLOAT, 0, 16, offsetof(mavlink_quadrotor_config_platform_t, vel_descenso) }, \
         { "alt_max", NULL, MAVLINK_TYPE_FLOAT, 0, 20, offsetof(mavlink_quadrotor_config_platform_t, alt_max) }, \
         { "fs_datalink", NULL, MAVLINK_TYPE_FLOAT, 0, 24, offsetof(mavlink_quadrotor_config_platform_t, fs_datalink) }, \
         { "accion_fs", NULL, MAVLINK_TYPE_UINT8_T, 0, 52, offsetof(mavlink_quadrotor_config_platform_t, accion_fs) }, \
         { "celdas", NULL, MAVLINK_TYPE_UINT8_T, 0, 53, offsetof(mavlink_quadrotor_config_platform_t, celdas) }, \
         { "capacidad", NULL, MAVLINK_TYPE_UINT16_T, 0, 46, offsetof(mavlink_quadrotor_config_platform_t, capacidad) }, \
         { "vcelda_aviso", NULL, MAVLINK_TYPE_FLOAT, 0, 28, offsetof(mavlink_quadrotor_config_platform_t, vcelda_aviso) }, \
         { "vcelda_crit", NULL, MAVLINK_TYPE_FLOAT, 0, 32, offsetof(mavlink_quadrotor_config_platform_t, vcelda_crit) }, \
         { "vcelda_hold", NULL, MAVLINK_TYPE_FLOAT, 0, 36, offsetof(mavlink_quadrotor_config_platform_t, vcelda_hold) }, \
         } \
}
#endif

/**
 * @brief Pack a quadrotor_config_platform message
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param msg The MAVLink message to compress the data into
 *
 * @param target_system  Destino: ID de sistema (vehículo, o 255 = GCS en el eco).
 * @param target_component  Destino: ID de componente.
 * @param result  Solo en el eco. La GCS envía 3 (se ignora).
 * @param configuracion  0 = Quad X, 1 = Quad + (CONFIGUAV).
 * @param masa [kg] Masa al despegue (MASAUAV).
 * @param dist_motores [mm] Distancia entre motores en diagonal (DISTMOTORES).
 * @param kv  Constante KV de los motores (KV).
 * @param helice [in] Diámetro de la hélice (HELICE).
 * @param empuje_max [g] Empuje máximo por motor (EMPUJEMAX).
 * @param inclinacion_max [deg] Inclinación máxima (INCLINACIONMAX).
 * @param vel_ascenso [m/s] Velocidad de ascenso (VELASCENSO).
 * @param vel_descenso [m/s] Velocidad de descenso (VELDESCENSO).
 * @param alt_max [m] Altura máxima (ALTMAX).
 * @param fs_datalink [s] Sin datalink → acción tras (FSUAV).
 * @param accion_fs  0 = RTL, 1 = aterrizar, 2 = mantener posición (ACCIONFS).
 * @param celdas  Celdas de la batería: 0 = detectar, 3..6.
 * @param capacidad [mAh] Capacidad de la batería.
 * @param vcelda_aviso [V] Aviso de batería, por celda.
 * @param vcelda_crit [V] Batería crítica → RTL, por celda.
 * @param vcelda_hold [V] Protección → aterrizar, por celda.
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_quadrotor_config_platform_pack(uint8_t system_id, uint8_t component_id, mavlink_message_t* msg,
                               uint8_t target_system, uint8_t target_component, uint8_t result, uint8_t configuracion, float masa, uint16_t dist_motores, uint16_t kv, float helice, uint16_t empuje_max, float inclinacion_max, float vel_ascenso, float vel_descenso, float alt_max, float fs_datalink, uint8_t accion_fs, uint8_t celdas, uint16_t capacidad, float vcelda_aviso, float vcelda_crit, float vcelda_hold)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_QUADROTOR_CONFIG_PLATFORM_LEN];
    _mav_put_float(buf, 0, masa);
    _mav_put_float(buf, 4, helice);
    _mav_put_float(buf, 8, inclinacion_max);
    _mav_put_float(buf, 12, vel_ascenso);
    _mav_put_float(buf, 16, vel_descenso);
    _mav_put_float(buf, 20, alt_max);
    _mav_put_float(buf, 24, fs_datalink);
    _mav_put_float(buf, 28, vcelda_aviso);
    _mav_put_float(buf, 32, vcelda_crit);
    _mav_put_float(buf, 36, vcelda_hold);
    _mav_put_uint16_t(buf, 40, dist_motores);
    _mav_put_uint16_t(buf, 42, kv);
    _mav_put_uint16_t(buf, 44, empuje_max);
    _mav_put_uint16_t(buf, 46, capacidad);
    _mav_put_uint8_t(buf, 48, target_system);
    _mav_put_uint8_t(buf, 49, target_component);
    _mav_put_uint8_t(buf, 50, result);
    _mav_put_uint8_t(buf, 51, configuracion);
    _mav_put_uint8_t(buf, 52, accion_fs);
    _mav_put_uint8_t(buf, 53, celdas);

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_QUADROTOR_CONFIG_PLATFORM_LEN);
#else
    mavlink_quadrotor_config_platform_t packet;
    packet.masa = masa;
    packet.helice = helice;
    packet.inclinacion_max = inclinacion_max;
    packet.vel_ascenso = vel_ascenso;
    packet.vel_descenso = vel_descenso;
    packet.alt_max = alt_max;
    packet.fs_datalink = fs_datalink;
    packet.vcelda_aviso = vcelda_aviso;
    packet.vcelda_crit = vcelda_crit;
    packet.vcelda_hold = vcelda_hold;
    packet.dist_motores = dist_motores;
    packet.kv = kv;
    packet.empuje_max = empuje_max;
    packet.capacidad = capacidad;
    packet.target_system = target_system;
    packet.target_component = target_component;
    packet.result = result;
    packet.configuracion = configuracion;
    packet.accion_fs = accion_fs;
    packet.celdas = celdas;

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_QUADROTOR_CONFIG_PLATFORM_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_QUADROTOR_CONFIG_PLATFORM;
    return mavlink_finalize_message(msg, system_id, component_id, MAVLINK_MSG_ID_QUADROTOR_CONFIG_PLATFORM_MIN_LEN, MAVLINK_MSG_ID_QUADROTOR_CONFIG_PLATFORM_LEN, MAVLINK_MSG_ID_QUADROTOR_CONFIG_PLATFORM_CRC);
}

/**
 * @brief Pack a quadrotor_config_platform message
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param status MAVLink status structure
 * @param msg The MAVLink message to compress the data into
 *
 * @param target_system  Destino: ID de sistema (vehículo, o 255 = GCS en el eco).
 * @param target_component  Destino: ID de componente.
 * @param result  Solo en el eco. La GCS envía 3 (se ignora).
 * @param configuracion  0 = Quad X, 1 = Quad + (CONFIGUAV).
 * @param masa [kg] Masa al despegue (MASAUAV).
 * @param dist_motores [mm] Distancia entre motores en diagonal (DISTMOTORES).
 * @param kv  Constante KV de los motores (KV).
 * @param helice [in] Diámetro de la hélice (HELICE).
 * @param empuje_max [g] Empuje máximo por motor (EMPUJEMAX).
 * @param inclinacion_max [deg] Inclinación máxima (INCLINACIONMAX).
 * @param vel_ascenso [m/s] Velocidad de ascenso (VELASCENSO).
 * @param vel_descenso [m/s] Velocidad de descenso (VELDESCENSO).
 * @param alt_max [m] Altura máxima (ALTMAX).
 * @param fs_datalink [s] Sin datalink → acción tras (FSUAV).
 * @param accion_fs  0 = RTL, 1 = aterrizar, 2 = mantener posición (ACCIONFS).
 * @param celdas  Celdas de la batería: 0 = detectar, 3..6.
 * @param capacidad [mAh] Capacidad de la batería.
 * @param vcelda_aviso [V] Aviso de batería, por celda.
 * @param vcelda_crit [V] Batería crítica → RTL, por celda.
 * @param vcelda_hold [V] Protección → aterrizar, por celda.
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_quadrotor_config_platform_pack_status(uint8_t system_id, uint8_t component_id, mavlink_status_t *_status, mavlink_message_t* msg,
                               uint8_t target_system, uint8_t target_component, uint8_t result, uint8_t configuracion, float masa, uint16_t dist_motores, uint16_t kv, float helice, uint16_t empuje_max, float inclinacion_max, float vel_ascenso, float vel_descenso, float alt_max, float fs_datalink, uint8_t accion_fs, uint8_t celdas, uint16_t capacidad, float vcelda_aviso, float vcelda_crit, float vcelda_hold)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_QUADROTOR_CONFIG_PLATFORM_LEN];
    _mav_put_float(buf, 0, masa);
    _mav_put_float(buf, 4, helice);
    _mav_put_float(buf, 8, inclinacion_max);
    _mav_put_float(buf, 12, vel_ascenso);
    _mav_put_float(buf, 16, vel_descenso);
    _mav_put_float(buf, 20, alt_max);
    _mav_put_float(buf, 24, fs_datalink);
    _mav_put_float(buf, 28, vcelda_aviso);
    _mav_put_float(buf, 32, vcelda_crit);
    _mav_put_float(buf, 36, vcelda_hold);
    _mav_put_uint16_t(buf, 40, dist_motores);
    _mav_put_uint16_t(buf, 42, kv);
    _mav_put_uint16_t(buf, 44, empuje_max);
    _mav_put_uint16_t(buf, 46, capacidad);
    _mav_put_uint8_t(buf, 48, target_system);
    _mav_put_uint8_t(buf, 49, target_component);
    _mav_put_uint8_t(buf, 50, result);
    _mav_put_uint8_t(buf, 51, configuracion);
    _mav_put_uint8_t(buf, 52, accion_fs);
    _mav_put_uint8_t(buf, 53, celdas);

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_QUADROTOR_CONFIG_PLATFORM_LEN);
#else
    mavlink_quadrotor_config_platform_t packet;
    packet.masa = masa;
    packet.helice = helice;
    packet.inclinacion_max = inclinacion_max;
    packet.vel_ascenso = vel_ascenso;
    packet.vel_descenso = vel_descenso;
    packet.alt_max = alt_max;
    packet.fs_datalink = fs_datalink;
    packet.vcelda_aviso = vcelda_aviso;
    packet.vcelda_crit = vcelda_crit;
    packet.vcelda_hold = vcelda_hold;
    packet.dist_motores = dist_motores;
    packet.kv = kv;
    packet.empuje_max = empuje_max;
    packet.capacidad = capacidad;
    packet.target_system = target_system;
    packet.target_component = target_component;
    packet.result = result;
    packet.configuracion = configuracion;
    packet.accion_fs = accion_fs;
    packet.celdas = celdas;

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_QUADROTOR_CONFIG_PLATFORM_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_QUADROTOR_CONFIG_PLATFORM;
#if MAVLINK_CRC_EXTRA
    return mavlink_finalize_message_buffer(msg, system_id, component_id, _status, MAVLINK_MSG_ID_QUADROTOR_CONFIG_PLATFORM_MIN_LEN, MAVLINK_MSG_ID_QUADROTOR_CONFIG_PLATFORM_LEN, MAVLINK_MSG_ID_QUADROTOR_CONFIG_PLATFORM_CRC);
#else
    return mavlink_finalize_message_buffer(msg, system_id, component_id, _status, MAVLINK_MSG_ID_QUADROTOR_CONFIG_PLATFORM_MIN_LEN, MAVLINK_MSG_ID_QUADROTOR_CONFIG_PLATFORM_LEN);
#endif
}

/**
 * @brief Pack a quadrotor_config_platform message on a channel
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param chan The MAVLink channel this message will be sent over
 * @param msg The MAVLink message to compress the data into
 * @param target_system  Destino: ID de sistema (vehículo, o 255 = GCS en el eco).
 * @param target_component  Destino: ID de componente.
 * @param result  Solo en el eco. La GCS envía 3 (se ignora).
 * @param configuracion  0 = Quad X, 1 = Quad + (CONFIGUAV).
 * @param masa [kg] Masa al despegue (MASAUAV).
 * @param dist_motores [mm] Distancia entre motores en diagonal (DISTMOTORES).
 * @param kv  Constante KV de los motores (KV).
 * @param helice [in] Diámetro de la hélice (HELICE).
 * @param empuje_max [g] Empuje máximo por motor (EMPUJEMAX).
 * @param inclinacion_max [deg] Inclinación máxima (INCLINACIONMAX).
 * @param vel_ascenso [m/s] Velocidad de ascenso (VELASCENSO).
 * @param vel_descenso [m/s] Velocidad de descenso (VELDESCENSO).
 * @param alt_max [m] Altura máxima (ALTMAX).
 * @param fs_datalink [s] Sin datalink → acción tras (FSUAV).
 * @param accion_fs  0 = RTL, 1 = aterrizar, 2 = mantener posición (ACCIONFS).
 * @param celdas  Celdas de la batería: 0 = detectar, 3..6.
 * @param capacidad [mAh] Capacidad de la batería.
 * @param vcelda_aviso [V] Aviso de batería, por celda.
 * @param vcelda_crit [V] Batería crítica → RTL, por celda.
 * @param vcelda_hold [V] Protección → aterrizar, por celda.
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_quadrotor_config_platform_pack_chan(uint8_t system_id, uint8_t component_id, uint8_t chan,
                               mavlink_message_t* msg,
                                   uint8_t target_system,uint8_t target_component,uint8_t result,uint8_t configuracion,float masa,uint16_t dist_motores,uint16_t kv,float helice,uint16_t empuje_max,float inclinacion_max,float vel_ascenso,float vel_descenso,float alt_max,float fs_datalink,uint8_t accion_fs,uint8_t celdas,uint16_t capacidad,float vcelda_aviso,float vcelda_crit,float vcelda_hold)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_QUADROTOR_CONFIG_PLATFORM_LEN];
    _mav_put_float(buf, 0, masa);
    _mav_put_float(buf, 4, helice);
    _mav_put_float(buf, 8, inclinacion_max);
    _mav_put_float(buf, 12, vel_ascenso);
    _mav_put_float(buf, 16, vel_descenso);
    _mav_put_float(buf, 20, alt_max);
    _mav_put_float(buf, 24, fs_datalink);
    _mav_put_float(buf, 28, vcelda_aviso);
    _mav_put_float(buf, 32, vcelda_crit);
    _mav_put_float(buf, 36, vcelda_hold);
    _mav_put_uint16_t(buf, 40, dist_motores);
    _mav_put_uint16_t(buf, 42, kv);
    _mav_put_uint16_t(buf, 44, empuje_max);
    _mav_put_uint16_t(buf, 46, capacidad);
    _mav_put_uint8_t(buf, 48, target_system);
    _mav_put_uint8_t(buf, 49, target_component);
    _mav_put_uint8_t(buf, 50, result);
    _mav_put_uint8_t(buf, 51, configuracion);
    _mav_put_uint8_t(buf, 52, accion_fs);
    _mav_put_uint8_t(buf, 53, celdas);

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_QUADROTOR_CONFIG_PLATFORM_LEN);
#else
    mavlink_quadrotor_config_platform_t packet;
    packet.masa = masa;
    packet.helice = helice;
    packet.inclinacion_max = inclinacion_max;
    packet.vel_ascenso = vel_ascenso;
    packet.vel_descenso = vel_descenso;
    packet.alt_max = alt_max;
    packet.fs_datalink = fs_datalink;
    packet.vcelda_aviso = vcelda_aviso;
    packet.vcelda_crit = vcelda_crit;
    packet.vcelda_hold = vcelda_hold;
    packet.dist_motores = dist_motores;
    packet.kv = kv;
    packet.empuje_max = empuje_max;
    packet.capacidad = capacidad;
    packet.target_system = target_system;
    packet.target_component = target_component;
    packet.result = result;
    packet.configuracion = configuracion;
    packet.accion_fs = accion_fs;
    packet.celdas = celdas;

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_QUADROTOR_CONFIG_PLATFORM_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_QUADROTOR_CONFIG_PLATFORM;
    return mavlink_finalize_message_chan(msg, system_id, component_id, chan, MAVLINK_MSG_ID_QUADROTOR_CONFIG_PLATFORM_MIN_LEN, MAVLINK_MSG_ID_QUADROTOR_CONFIG_PLATFORM_LEN, MAVLINK_MSG_ID_QUADROTOR_CONFIG_PLATFORM_CRC);
}

/**
 * @brief Encode a quadrotor_config_platform struct
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param msg The MAVLink message to compress the data into
 * @param quadrotor_config_platform C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_quadrotor_config_platform_encode(uint8_t system_id, uint8_t component_id, mavlink_message_t* msg, const mavlink_quadrotor_config_platform_t* quadrotor_config_platform)
{
    return mavlink_msg_quadrotor_config_platform_pack(system_id, component_id, msg, quadrotor_config_platform->target_system, quadrotor_config_platform->target_component, quadrotor_config_platform->result, quadrotor_config_platform->configuracion, quadrotor_config_platform->masa, quadrotor_config_platform->dist_motores, quadrotor_config_platform->kv, quadrotor_config_platform->helice, quadrotor_config_platform->empuje_max, quadrotor_config_platform->inclinacion_max, quadrotor_config_platform->vel_ascenso, quadrotor_config_platform->vel_descenso, quadrotor_config_platform->alt_max, quadrotor_config_platform->fs_datalink, quadrotor_config_platform->accion_fs, quadrotor_config_platform->celdas, quadrotor_config_platform->capacidad, quadrotor_config_platform->vcelda_aviso, quadrotor_config_platform->vcelda_crit, quadrotor_config_platform->vcelda_hold);
}

/**
 * @brief Encode a quadrotor_config_platform struct on a channel
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param chan The MAVLink channel this message will be sent over
 * @param msg The MAVLink message to compress the data into
 * @param quadrotor_config_platform C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_quadrotor_config_platform_encode_chan(uint8_t system_id, uint8_t component_id, uint8_t chan, mavlink_message_t* msg, const mavlink_quadrotor_config_platform_t* quadrotor_config_platform)
{
    return mavlink_msg_quadrotor_config_platform_pack_chan(system_id, component_id, chan, msg, quadrotor_config_platform->target_system, quadrotor_config_platform->target_component, quadrotor_config_platform->result, quadrotor_config_platform->configuracion, quadrotor_config_platform->masa, quadrotor_config_platform->dist_motores, quadrotor_config_platform->kv, quadrotor_config_platform->helice, quadrotor_config_platform->empuje_max, quadrotor_config_platform->inclinacion_max, quadrotor_config_platform->vel_ascenso, quadrotor_config_platform->vel_descenso, quadrotor_config_platform->alt_max, quadrotor_config_platform->fs_datalink, quadrotor_config_platform->accion_fs, quadrotor_config_platform->celdas, quadrotor_config_platform->capacidad, quadrotor_config_platform->vcelda_aviso, quadrotor_config_platform->vcelda_crit, quadrotor_config_platform->vcelda_hold);
}

/**
 * @brief Encode a quadrotor_config_platform struct with provided status structure
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param status MAVLink status structure
 * @param msg The MAVLink message to compress the data into
 * @param quadrotor_config_platform C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_quadrotor_config_platform_encode_status(uint8_t system_id, uint8_t component_id, mavlink_status_t* _status, mavlink_message_t* msg, const mavlink_quadrotor_config_platform_t* quadrotor_config_platform)
{
    return mavlink_msg_quadrotor_config_platform_pack_status(system_id, component_id, _status, msg,  quadrotor_config_platform->target_system, quadrotor_config_platform->target_component, quadrotor_config_platform->result, quadrotor_config_platform->configuracion, quadrotor_config_platform->masa, quadrotor_config_platform->dist_motores, quadrotor_config_platform->kv, quadrotor_config_platform->helice, quadrotor_config_platform->empuje_max, quadrotor_config_platform->inclinacion_max, quadrotor_config_platform->vel_ascenso, quadrotor_config_platform->vel_descenso, quadrotor_config_platform->alt_max, quadrotor_config_platform->fs_datalink, quadrotor_config_platform->accion_fs, quadrotor_config_platform->celdas, quadrotor_config_platform->capacidad, quadrotor_config_platform->vcelda_aviso, quadrotor_config_platform->vcelda_crit, quadrotor_config_platform->vcelda_hold);
}

/**
 * @brief Send a quadrotor_config_platform message
 * @param chan MAVLink channel to send the message
 *
 * @param target_system  Destino: ID de sistema (vehículo, o 255 = GCS en el eco).
 * @param target_component  Destino: ID de componente.
 * @param result  Solo en el eco. La GCS envía 3 (se ignora).
 * @param configuracion  0 = Quad X, 1 = Quad + (CONFIGUAV).
 * @param masa [kg] Masa al despegue (MASAUAV).
 * @param dist_motores [mm] Distancia entre motores en diagonal (DISTMOTORES).
 * @param kv  Constante KV de los motores (KV).
 * @param helice [in] Diámetro de la hélice (HELICE).
 * @param empuje_max [g] Empuje máximo por motor (EMPUJEMAX).
 * @param inclinacion_max [deg] Inclinación máxima (INCLINACIONMAX).
 * @param vel_ascenso [m/s] Velocidad de ascenso (VELASCENSO).
 * @param vel_descenso [m/s] Velocidad de descenso (VELDESCENSO).
 * @param alt_max [m] Altura máxima (ALTMAX).
 * @param fs_datalink [s] Sin datalink → acción tras (FSUAV).
 * @param accion_fs  0 = RTL, 1 = aterrizar, 2 = mantener posición (ACCIONFS).
 * @param celdas  Celdas de la batería: 0 = detectar, 3..6.
 * @param capacidad [mAh] Capacidad de la batería.
 * @param vcelda_aviso [V] Aviso de batería, por celda.
 * @param vcelda_crit [V] Batería crítica → RTL, por celda.
 * @param vcelda_hold [V] Protección → aterrizar, por celda.
 */
#ifdef MAVLINK_USE_CONVENIENCE_FUNCTIONS

static inline void mavlink_msg_quadrotor_config_platform_send(mavlink_channel_t chan, uint8_t target_system, uint8_t target_component, uint8_t result, uint8_t configuracion, float masa, uint16_t dist_motores, uint16_t kv, float helice, uint16_t empuje_max, float inclinacion_max, float vel_ascenso, float vel_descenso, float alt_max, float fs_datalink, uint8_t accion_fs, uint8_t celdas, uint16_t capacidad, float vcelda_aviso, float vcelda_crit, float vcelda_hold)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_QUADROTOR_CONFIG_PLATFORM_LEN];
    _mav_put_float(buf, 0, masa);
    _mav_put_float(buf, 4, helice);
    _mav_put_float(buf, 8, inclinacion_max);
    _mav_put_float(buf, 12, vel_ascenso);
    _mav_put_float(buf, 16, vel_descenso);
    _mav_put_float(buf, 20, alt_max);
    _mav_put_float(buf, 24, fs_datalink);
    _mav_put_float(buf, 28, vcelda_aviso);
    _mav_put_float(buf, 32, vcelda_crit);
    _mav_put_float(buf, 36, vcelda_hold);
    _mav_put_uint16_t(buf, 40, dist_motores);
    _mav_put_uint16_t(buf, 42, kv);
    _mav_put_uint16_t(buf, 44, empuje_max);
    _mav_put_uint16_t(buf, 46, capacidad);
    _mav_put_uint8_t(buf, 48, target_system);
    _mav_put_uint8_t(buf, 49, target_component);
    _mav_put_uint8_t(buf, 50, result);
    _mav_put_uint8_t(buf, 51, configuracion);
    _mav_put_uint8_t(buf, 52, accion_fs);
    _mav_put_uint8_t(buf, 53, celdas);

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_QUADROTOR_CONFIG_PLATFORM, buf, MAVLINK_MSG_ID_QUADROTOR_CONFIG_PLATFORM_MIN_LEN, MAVLINK_MSG_ID_QUADROTOR_CONFIG_PLATFORM_LEN, MAVLINK_MSG_ID_QUADROTOR_CONFIG_PLATFORM_CRC);
#else
    mavlink_quadrotor_config_platform_t packet;
    packet.masa = masa;
    packet.helice = helice;
    packet.inclinacion_max = inclinacion_max;
    packet.vel_ascenso = vel_ascenso;
    packet.vel_descenso = vel_descenso;
    packet.alt_max = alt_max;
    packet.fs_datalink = fs_datalink;
    packet.vcelda_aviso = vcelda_aviso;
    packet.vcelda_crit = vcelda_crit;
    packet.vcelda_hold = vcelda_hold;
    packet.dist_motores = dist_motores;
    packet.kv = kv;
    packet.empuje_max = empuje_max;
    packet.capacidad = capacidad;
    packet.target_system = target_system;
    packet.target_component = target_component;
    packet.result = result;
    packet.configuracion = configuracion;
    packet.accion_fs = accion_fs;
    packet.celdas = celdas;

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_QUADROTOR_CONFIG_PLATFORM, (const char *)&packet, MAVLINK_MSG_ID_QUADROTOR_CONFIG_PLATFORM_MIN_LEN, MAVLINK_MSG_ID_QUADROTOR_CONFIG_PLATFORM_LEN, MAVLINK_MSG_ID_QUADROTOR_CONFIG_PLATFORM_CRC);
#endif
}

/**
 * @brief Send a quadrotor_config_platform message
 * @param chan MAVLink channel to send the message
 * @param struct The MAVLink struct to serialize
 */
static inline void mavlink_msg_quadrotor_config_platform_send_struct(mavlink_channel_t chan, const mavlink_quadrotor_config_platform_t* quadrotor_config_platform)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    mavlink_msg_quadrotor_config_platform_send(chan, quadrotor_config_platform->target_system, quadrotor_config_platform->target_component, quadrotor_config_platform->result, quadrotor_config_platform->configuracion, quadrotor_config_platform->masa, quadrotor_config_platform->dist_motores, quadrotor_config_platform->kv, quadrotor_config_platform->helice, quadrotor_config_platform->empuje_max, quadrotor_config_platform->inclinacion_max, quadrotor_config_platform->vel_ascenso, quadrotor_config_platform->vel_descenso, quadrotor_config_platform->alt_max, quadrotor_config_platform->fs_datalink, quadrotor_config_platform->accion_fs, quadrotor_config_platform->celdas, quadrotor_config_platform->capacidad, quadrotor_config_platform->vcelda_aviso, quadrotor_config_platform->vcelda_crit, quadrotor_config_platform->vcelda_hold);
#else
    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_QUADROTOR_CONFIG_PLATFORM, (const char *)quadrotor_config_platform, MAVLINK_MSG_ID_QUADROTOR_CONFIG_PLATFORM_MIN_LEN, MAVLINK_MSG_ID_QUADROTOR_CONFIG_PLATFORM_LEN, MAVLINK_MSG_ID_QUADROTOR_CONFIG_PLATFORM_CRC);
#endif
}

#if MAVLINK_MSG_ID_QUADROTOR_CONFIG_PLATFORM_LEN <= MAVLINK_MAX_PAYLOAD_LEN
/*
  This variant of _send() can be used to save stack space by reusing
  memory from the receive buffer.  The caller provides a
  mavlink_message_t which is the size of a full mavlink message. This
  is usually the receive buffer for the channel, and allows a reply to an
  incoming message with minimum stack space usage.
 */
static inline void mavlink_msg_quadrotor_config_platform_send_buf(mavlink_message_t *msgbuf, mavlink_channel_t chan,  uint8_t target_system, uint8_t target_component, uint8_t result, uint8_t configuracion, float masa, uint16_t dist_motores, uint16_t kv, float helice, uint16_t empuje_max, float inclinacion_max, float vel_ascenso, float vel_descenso, float alt_max, float fs_datalink, uint8_t accion_fs, uint8_t celdas, uint16_t capacidad, float vcelda_aviso, float vcelda_crit, float vcelda_hold)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char *buf = (char *)msgbuf;
    _mav_put_float(buf, 0, masa);
    _mav_put_float(buf, 4, helice);
    _mav_put_float(buf, 8, inclinacion_max);
    _mav_put_float(buf, 12, vel_ascenso);
    _mav_put_float(buf, 16, vel_descenso);
    _mav_put_float(buf, 20, alt_max);
    _mav_put_float(buf, 24, fs_datalink);
    _mav_put_float(buf, 28, vcelda_aviso);
    _mav_put_float(buf, 32, vcelda_crit);
    _mav_put_float(buf, 36, vcelda_hold);
    _mav_put_uint16_t(buf, 40, dist_motores);
    _mav_put_uint16_t(buf, 42, kv);
    _mav_put_uint16_t(buf, 44, empuje_max);
    _mav_put_uint16_t(buf, 46, capacidad);
    _mav_put_uint8_t(buf, 48, target_system);
    _mav_put_uint8_t(buf, 49, target_component);
    _mav_put_uint8_t(buf, 50, result);
    _mav_put_uint8_t(buf, 51, configuracion);
    _mav_put_uint8_t(buf, 52, accion_fs);
    _mav_put_uint8_t(buf, 53, celdas);

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_QUADROTOR_CONFIG_PLATFORM, buf, MAVLINK_MSG_ID_QUADROTOR_CONFIG_PLATFORM_MIN_LEN, MAVLINK_MSG_ID_QUADROTOR_CONFIG_PLATFORM_LEN, MAVLINK_MSG_ID_QUADROTOR_CONFIG_PLATFORM_CRC);
#else
    mavlink_quadrotor_config_platform_t *packet = (mavlink_quadrotor_config_platform_t *)msgbuf;
    packet->masa = masa;
    packet->helice = helice;
    packet->inclinacion_max = inclinacion_max;
    packet->vel_ascenso = vel_ascenso;
    packet->vel_descenso = vel_descenso;
    packet->alt_max = alt_max;
    packet->fs_datalink = fs_datalink;
    packet->vcelda_aviso = vcelda_aviso;
    packet->vcelda_crit = vcelda_crit;
    packet->vcelda_hold = vcelda_hold;
    packet->dist_motores = dist_motores;
    packet->kv = kv;
    packet->empuje_max = empuje_max;
    packet->capacidad = capacidad;
    packet->target_system = target_system;
    packet->target_component = target_component;
    packet->result = result;
    packet->configuracion = configuracion;
    packet->accion_fs = accion_fs;
    packet->celdas = celdas;

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_QUADROTOR_CONFIG_PLATFORM, (const char *)packet, MAVLINK_MSG_ID_QUADROTOR_CONFIG_PLATFORM_MIN_LEN, MAVLINK_MSG_ID_QUADROTOR_CONFIG_PLATFORM_LEN, MAVLINK_MSG_ID_QUADROTOR_CONFIG_PLATFORM_CRC);
#endif
}
#endif

#endif

// MESSAGE QUADROTOR_CONFIG_PLATFORM UNPACKING


/**
 * @brief Get field target_system from quadrotor_config_platform message
 *
 * @return  Destino: ID de sistema (vehículo, o 255 = GCS en el eco).
 */
static inline uint8_t mavlink_msg_quadrotor_config_platform_get_target_system(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint8_t(msg,  48);
}

/**
 * @brief Get field target_component from quadrotor_config_platform message
 *
 * @return  Destino: ID de componente.
 */
static inline uint8_t mavlink_msg_quadrotor_config_platform_get_target_component(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint8_t(msg,  49);
}

/**
 * @brief Get field result from quadrotor_config_platform message
 *
 * @return  Solo en el eco. La GCS envía 3 (se ignora).
 */
static inline uint8_t mavlink_msg_quadrotor_config_platform_get_result(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint8_t(msg,  50);
}

/**
 * @brief Get field configuracion from quadrotor_config_platform message
 *
 * @return  0 = Quad X, 1 = Quad + (CONFIGUAV).
 */
static inline uint8_t mavlink_msg_quadrotor_config_platform_get_configuracion(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint8_t(msg,  51);
}

/**
 * @brief Get field masa from quadrotor_config_platform message
 *
 * @return [kg] Masa al despegue (MASAUAV).
 */
static inline float mavlink_msg_quadrotor_config_platform_get_masa(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  0);
}

/**
 * @brief Get field dist_motores from quadrotor_config_platform message
 *
 * @return [mm] Distancia entre motores en diagonal (DISTMOTORES).
 */
static inline uint16_t mavlink_msg_quadrotor_config_platform_get_dist_motores(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint16_t(msg,  40);
}

/**
 * @brief Get field kv from quadrotor_config_platform message
 *
 * @return  Constante KV de los motores (KV).
 */
static inline uint16_t mavlink_msg_quadrotor_config_platform_get_kv(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint16_t(msg,  42);
}

/**
 * @brief Get field helice from quadrotor_config_platform message
 *
 * @return [in] Diámetro de la hélice (HELICE).
 */
static inline float mavlink_msg_quadrotor_config_platform_get_helice(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  4);
}

/**
 * @brief Get field empuje_max from quadrotor_config_platform message
 *
 * @return [g] Empuje máximo por motor (EMPUJEMAX).
 */
static inline uint16_t mavlink_msg_quadrotor_config_platform_get_empuje_max(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint16_t(msg,  44);
}

/**
 * @brief Get field inclinacion_max from quadrotor_config_platform message
 *
 * @return [deg] Inclinación máxima (INCLINACIONMAX).
 */
static inline float mavlink_msg_quadrotor_config_platform_get_inclinacion_max(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  8);
}

/**
 * @brief Get field vel_ascenso from quadrotor_config_platform message
 *
 * @return [m/s] Velocidad de ascenso (VELASCENSO).
 */
static inline float mavlink_msg_quadrotor_config_platform_get_vel_ascenso(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  12);
}

/**
 * @brief Get field vel_descenso from quadrotor_config_platform message
 *
 * @return [m/s] Velocidad de descenso (VELDESCENSO).
 */
static inline float mavlink_msg_quadrotor_config_platform_get_vel_descenso(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  16);
}

/**
 * @brief Get field alt_max from quadrotor_config_platform message
 *
 * @return [m] Altura máxima (ALTMAX).
 */
static inline float mavlink_msg_quadrotor_config_platform_get_alt_max(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  20);
}

/**
 * @brief Get field fs_datalink from quadrotor_config_platform message
 *
 * @return [s] Sin datalink → acción tras (FSUAV).
 */
static inline float mavlink_msg_quadrotor_config_platform_get_fs_datalink(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  24);
}

/**
 * @brief Get field accion_fs from quadrotor_config_platform message
 *
 * @return  0 = RTL, 1 = aterrizar, 2 = mantener posición (ACCIONFS).
 */
static inline uint8_t mavlink_msg_quadrotor_config_platform_get_accion_fs(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint8_t(msg,  52);
}

/**
 * @brief Get field celdas from quadrotor_config_platform message
 *
 * @return  Celdas de la batería: 0 = detectar, 3..6.
 */
static inline uint8_t mavlink_msg_quadrotor_config_platform_get_celdas(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint8_t(msg,  53);
}

/**
 * @brief Get field capacidad from quadrotor_config_platform message
 *
 * @return [mAh] Capacidad de la batería.
 */
static inline uint16_t mavlink_msg_quadrotor_config_platform_get_capacidad(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint16_t(msg,  46);
}

/**
 * @brief Get field vcelda_aviso from quadrotor_config_platform message
 *
 * @return [V] Aviso de batería, por celda.
 */
static inline float mavlink_msg_quadrotor_config_platform_get_vcelda_aviso(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  28);
}

/**
 * @brief Get field vcelda_crit from quadrotor_config_platform message
 *
 * @return [V] Batería crítica → RTL, por celda.
 */
static inline float mavlink_msg_quadrotor_config_platform_get_vcelda_crit(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  32);
}

/**
 * @brief Get field vcelda_hold from quadrotor_config_platform message
 *
 * @return [V] Protección → aterrizar, por celda.
 */
static inline float mavlink_msg_quadrotor_config_platform_get_vcelda_hold(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  36);
}

/**
 * @brief Decode a quadrotor_config_platform message into a struct
 *
 * @param msg The message to decode
 * @param quadrotor_config_platform C-struct to decode the message contents into
 */
static inline void mavlink_msg_quadrotor_config_platform_decode(const mavlink_message_t* msg, mavlink_quadrotor_config_platform_t* quadrotor_config_platform)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    quadrotor_config_platform->masa = mavlink_msg_quadrotor_config_platform_get_masa(msg);
    quadrotor_config_platform->helice = mavlink_msg_quadrotor_config_platform_get_helice(msg);
    quadrotor_config_platform->inclinacion_max = mavlink_msg_quadrotor_config_platform_get_inclinacion_max(msg);
    quadrotor_config_platform->vel_ascenso = mavlink_msg_quadrotor_config_platform_get_vel_ascenso(msg);
    quadrotor_config_platform->vel_descenso = mavlink_msg_quadrotor_config_platform_get_vel_descenso(msg);
    quadrotor_config_platform->alt_max = mavlink_msg_quadrotor_config_platform_get_alt_max(msg);
    quadrotor_config_platform->fs_datalink = mavlink_msg_quadrotor_config_platform_get_fs_datalink(msg);
    quadrotor_config_platform->vcelda_aviso = mavlink_msg_quadrotor_config_platform_get_vcelda_aviso(msg);
    quadrotor_config_platform->vcelda_crit = mavlink_msg_quadrotor_config_platform_get_vcelda_crit(msg);
    quadrotor_config_platform->vcelda_hold = mavlink_msg_quadrotor_config_platform_get_vcelda_hold(msg);
    quadrotor_config_platform->dist_motores = mavlink_msg_quadrotor_config_platform_get_dist_motores(msg);
    quadrotor_config_platform->kv = mavlink_msg_quadrotor_config_platform_get_kv(msg);
    quadrotor_config_platform->empuje_max = mavlink_msg_quadrotor_config_platform_get_empuje_max(msg);
    quadrotor_config_platform->capacidad = mavlink_msg_quadrotor_config_platform_get_capacidad(msg);
    quadrotor_config_platform->target_system = mavlink_msg_quadrotor_config_platform_get_target_system(msg);
    quadrotor_config_platform->target_component = mavlink_msg_quadrotor_config_platform_get_target_component(msg);
    quadrotor_config_platform->result = mavlink_msg_quadrotor_config_platform_get_result(msg);
    quadrotor_config_platform->configuracion = mavlink_msg_quadrotor_config_platform_get_configuracion(msg);
    quadrotor_config_platform->accion_fs = mavlink_msg_quadrotor_config_platform_get_accion_fs(msg);
    quadrotor_config_platform->celdas = mavlink_msg_quadrotor_config_platform_get_celdas(msg);
#else
        uint8_t len = msg->len < MAVLINK_MSG_ID_QUADROTOR_CONFIG_PLATFORM_LEN? msg->len : MAVLINK_MSG_ID_QUADROTOR_CONFIG_PLATFORM_LEN;
        memset(quadrotor_config_platform, 0, MAVLINK_MSG_ID_QUADROTOR_CONFIG_PLATFORM_LEN);
    memcpy(quadrotor_config_platform, _MAV_PAYLOAD(msg), len);
#endif
}
