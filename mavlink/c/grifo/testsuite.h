/** @file
 *    @brief MAVLink comm protocol testsuite generated from grifo.xml
 *    @see https://mavlink.io/en/
 */
#pragma once
#ifndef GRIFO_TESTSUITE_H
#define GRIFO_TESTSUITE_H

#ifdef __cplusplus
extern "C" {
#endif

#ifndef MAVLINK_TEST_ALL
#define MAVLINK_TEST_ALL
static void mavlink_test_common(uint8_t, uint8_t, mavlink_message_t *last_msg);
static void mavlink_test_grifo(uint8_t, uint8_t, mavlink_message_t *last_msg);

static void mavlink_test_all(uint8_t system_id, uint8_t component_id, mavlink_message_t *last_msg)
{
    mavlink_test_common(system_id, component_id, last_msg);
    mavlink_test_grifo(system_id, component_id, last_msg);
}
#endif

#include "../common/testsuite.h"


static void mavlink_test_ugv_control_status(uint8_t system_id, uint8_t component_id, mavlink_message_t *last_msg)
{
#ifdef MAVLINK_STATUS_FLAG_OUT_MAVLINK1
    mavlink_status_t *status = mavlink_get_channel_status(MAVLINK_COMM_0);
        if ((status->flags & MAVLINK_STATUS_FLAG_OUT_MAVLINK1) && MAVLINK_MSG_ID_UGV_CONTROL_STATUS >= 256) {
            return;
        }
#endif
    mavlink_message_t msg;
        uint8_t buffer[MAVLINK_MAX_PACKET_LEN];
        uint16_t i;
    mavlink_ugv_control_status_t packet_in = {
        963497464,963497672,963497880,101.0,129.0,157.0,185.0,213.0,241.0,269.0,297.0,325.0,353.0,381.0,409.0,20355,20459,20563,75
    };
    mavlink_ugv_control_status_t packet1, packet2;
        memset(&packet1, 0, sizeof(packet1));
        packet1.time_boot_ms = packet_in.time_boot_ms;
        packet1.ticks = packet_in.ticks;
        packet1.subticks = packet_in.subticks;
        packet1.v_ref = packet_in.v_ref;
        packet1.kappa_ref = packet_in.kappa_ref;
        packet1.delta_ref = packet_in.delta_ref;
        packet1.wl_ref = packet_in.wl_ref;
        packet1.wr_ref = packet_in.wr_ref;
        packet1.wl = packet_in.wl;
        packet1.wr = packet_in.wr;
        packet1.v = packet_in.v;
        packet1.psi_ref = packet_in.psi_ref;
        packet1.psi = packet_in.psi;
        packet1.r_ref = packet_in.r_ref;
        packet1.r = packet_in.r;
        packet1.u_l = packet_in.u_l;
        packet1.u_r = packet_in.u_r;
        packet1.servo_pwm = packet_in.servo_pwm;
        packet1.ref_source = packet_in.ref_source;
        
        
#ifdef MAVLINK_STATUS_FLAG_OUT_MAVLINK1
        if (status->flags & MAVLINK_STATUS_FLAG_OUT_MAVLINK1) {
           // cope with extensions
           memset(MAVLINK_MSG_ID_UGV_CONTROL_STATUS_MIN_LEN + (char *)&packet1, 0, sizeof(packet1)-MAVLINK_MSG_ID_UGV_CONTROL_STATUS_MIN_LEN);
        }
#endif
        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_ugv_control_status_encode(system_id, component_id, &msg, &packet1);
    mavlink_msg_ugv_control_status_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_ugv_control_status_pack(system_id, component_id, &msg , packet1.time_boot_ms , packet1.ticks , packet1.subticks , packet1.v_ref , packet1.kappa_ref , packet1.delta_ref , packet1.wl_ref , packet1.wr_ref , packet1.wl , packet1.wr , packet1.u_l , packet1.u_r , packet1.servo_pwm , packet1.v , packet1.psi_ref , packet1.psi , packet1.r_ref , packet1.r , packet1.ref_source );
    mavlink_msg_ugv_control_status_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_ugv_control_status_pack_chan(system_id, component_id, MAVLINK_COMM_0, &msg , packet1.time_boot_ms , packet1.ticks , packet1.subticks , packet1.v_ref , packet1.kappa_ref , packet1.delta_ref , packet1.wl_ref , packet1.wr_ref , packet1.wl , packet1.wr , packet1.u_l , packet1.u_r , packet1.servo_pwm , packet1.v , packet1.psi_ref , packet1.psi , packet1.r_ref , packet1.r , packet1.ref_source );
    mavlink_msg_ugv_control_status_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
        mavlink_msg_to_send_buffer(buffer, &msg);
        for (i=0; i<mavlink_msg_get_send_buffer_length(&msg); i++) {
            comm_send_ch(MAVLINK_COMM_0, buffer[i]);
        }
    mavlink_msg_ugv_control_status_decode(last_msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);
        
        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_ugv_control_status_send(MAVLINK_COMM_1 , packet1.time_boot_ms , packet1.ticks , packet1.subticks , packet1.v_ref , packet1.kappa_ref , packet1.delta_ref , packet1.wl_ref , packet1.wr_ref , packet1.wl , packet1.wr , packet1.u_l , packet1.u_r , packet1.servo_pwm , packet1.v , packet1.psi_ref , packet1.psi , packet1.r_ref , packet1.r , packet1.ref_source );
    mavlink_msg_ugv_control_status_decode(last_msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

#ifdef MAVLINK_HAVE_GET_MESSAGE_INFO
    MAVLINK_ASSERT(mavlink_get_message_info_by_name("UGV_CONTROL_STATUS") != NULL);
    MAVLINK_ASSERT(mavlink_get_message_info_by_id(MAVLINK_MSG_ID_UGV_CONTROL_STATUS) != NULL);
#endif
}

static void mavlink_test_grifo_time_sync(uint8_t system_id, uint8_t component_id, mavlink_message_t *last_msg)
{
#ifdef MAVLINK_STATUS_FLAG_OUT_MAVLINK1
    mavlink_status_t *status = mavlink_get_channel_status(MAVLINK_COMM_0);
        if ((status->flags & MAVLINK_STATUS_FLAG_OUT_MAVLINK1) && MAVLINK_MSG_ID_GRIFO_TIME_SYNC >= 256) {
            return;
        }
#endif
    mavlink_message_t msg;
        uint8_t buffer[MAVLINK_MAX_PACKET_LEN];
        uint16_t i;
    mavlink_grifo_time_sync_t packet_in = {
        93372036854775807ULL,963497880,963498088,963498296
    };
    mavlink_grifo_time_sync_t packet1, packet2;
        memset(&packet1, 0, sizeof(packet1));
        packet1.time_unix_usec = packet_in.time_unix_usec;
        packet1.ticks_pps = packet_in.ticks_pps;
        packet1.subticks_pps = packet_in.subticks_pps;
        packet1.clk_hz = packet_in.clk_hz;
        
        
#ifdef MAVLINK_STATUS_FLAG_OUT_MAVLINK1
        if (status->flags & MAVLINK_STATUS_FLAG_OUT_MAVLINK1) {
           // cope with extensions
           memset(MAVLINK_MSG_ID_GRIFO_TIME_SYNC_MIN_LEN + (char *)&packet1, 0, sizeof(packet1)-MAVLINK_MSG_ID_GRIFO_TIME_SYNC_MIN_LEN);
        }
#endif
        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_grifo_time_sync_encode(system_id, component_id, &msg, &packet1);
    mavlink_msg_grifo_time_sync_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_grifo_time_sync_pack(system_id, component_id, &msg , packet1.time_unix_usec , packet1.ticks_pps , packet1.subticks_pps , packet1.clk_hz );
    mavlink_msg_grifo_time_sync_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_grifo_time_sync_pack_chan(system_id, component_id, MAVLINK_COMM_0, &msg , packet1.time_unix_usec , packet1.ticks_pps , packet1.subticks_pps , packet1.clk_hz );
    mavlink_msg_grifo_time_sync_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
        mavlink_msg_to_send_buffer(buffer, &msg);
        for (i=0; i<mavlink_msg_get_send_buffer_length(&msg); i++) {
            comm_send_ch(MAVLINK_COMM_0, buffer[i]);
        }
    mavlink_msg_grifo_time_sync_decode(last_msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);
        
        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_grifo_time_sync_send(MAVLINK_COMM_1 , packet1.time_unix_usec , packet1.ticks_pps , packet1.subticks_pps , packet1.clk_hz );
    mavlink_msg_grifo_time_sync_decode(last_msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

#ifdef MAVLINK_HAVE_GET_MESSAGE_INFO
    MAVLINK_ASSERT(mavlink_get_message_info_by_name("GRIFO_TIME_SYNC") != NULL);
    MAVLINK_ASSERT(mavlink_get_message_info_by_id(MAVLINK_MSG_ID_GRIFO_TIME_SYNC) != NULL);
#endif
}

static void mavlink_test_grifo_sensor_health(uint8_t system_id, uint8_t component_id, mavlink_message_t *last_msg)
{
#ifdef MAVLINK_STATUS_FLAG_OUT_MAVLINK1
    mavlink_status_t *status = mavlink_get_channel_status(MAVLINK_COMM_0);
        if ((status->flags & MAVLINK_STATUS_FLAG_OUT_MAVLINK1) && MAVLINK_MSG_ID_GRIFO_SENSOR_HEALTH >= 256) {
            return;
        }
#endif
    mavlink_message_t msg;
        uint8_t buffer[MAVLINK_MAX_PACKET_LEN];
        uint16_t i;
    mavlink_grifo_sensor_health_t packet_in = {
        963497464,{ 17443, 17444, 17445, 17446, 17447, 17448, 17449, 17450 },{ 18275, 18276, 18277, 18278, 18279, 18280, 18281, 18282 },113
    };
    mavlink_grifo_sensor_health_t packet1, packet2;
        memset(&packet1, 0, sizeof(packet1));
        packet1.time_boot_ms = packet_in.time_boot_ms;
        packet1.present = packet_in.present;
        
        mav_array_memcpy(packet1.frames_ok, packet_in.frames_ok, sizeof(uint16_t)*8);
        mav_array_memcpy(packet1.frames_err, packet_in.frames_err, sizeof(uint16_t)*8);
        
#ifdef MAVLINK_STATUS_FLAG_OUT_MAVLINK1
        if (status->flags & MAVLINK_STATUS_FLAG_OUT_MAVLINK1) {
           // cope with extensions
           memset(MAVLINK_MSG_ID_GRIFO_SENSOR_HEALTH_MIN_LEN + (char *)&packet1, 0, sizeof(packet1)-MAVLINK_MSG_ID_GRIFO_SENSOR_HEALTH_MIN_LEN);
        }
#endif
        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_grifo_sensor_health_encode(system_id, component_id, &msg, &packet1);
    mavlink_msg_grifo_sensor_health_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_grifo_sensor_health_pack(system_id, component_id, &msg , packet1.time_boot_ms , packet1.frames_ok , packet1.frames_err , packet1.present );
    mavlink_msg_grifo_sensor_health_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_grifo_sensor_health_pack_chan(system_id, component_id, MAVLINK_COMM_0, &msg , packet1.time_boot_ms , packet1.frames_ok , packet1.frames_err , packet1.present );
    mavlink_msg_grifo_sensor_health_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
        mavlink_msg_to_send_buffer(buffer, &msg);
        for (i=0; i<mavlink_msg_get_send_buffer_length(&msg); i++) {
            comm_send_ch(MAVLINK_COMM_0, buffer[i]);
        }
    mavlink_msg_grifo_sensor_health_decode(last_msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);
        
        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_grifo_sensor_health_send(MAVLINK_COMM_1 , packet1.time_boot_ms , packet1.frames_ok , packet1.frames_err , packet1.present );
    mavlink_msg_grifo_sensor_health_decode(last_msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

#ifdef MAVLINK_HAVE_GET_MESSAGE_INFO
    MAVLINK_ASSERT(mavlink_get_message_info_by_name("GRIFO_SENSOR_HEALTH") != NULL);
    MAVLINK_ASSERT(mavlink_get_message_info_by_id(MAVLINK_MSG_ID_GRIFO_SENSOR_HEALTH) != NULL);
#endif
}

static void mavlink_test_grifo_gain_lock(uint8_t system_id, uint8_t component_id, mavlink_message_t *last_msg)
{
#ifdef MAVLINK_STATUS_FLAG_OUT_MAVLINK1
    mavlink_status_t *status = mavlink_get_channel_status(MAVLINK_COMM_0);
        if ((status->flags & MAVLINK_STATUS_FLAG_OUT_MAVLINK1) && MAVLINK_MSG_ID_GRIFO_GAIN_LOCK >= 256) {
            return;
        }
#endif
    mavlink_message_t msg;
        uint8_t buffer[MAVLINK_MAX_PACKET_LEN];
        uint16_t i;
    mavlink_grifo_gain_lock_t packet_in = {
        963497464,17,84,151,"HIJKLMNOPQRSTUV"
    };
    mavlink_grifo_gain_lock_t packet1, packet2;
        memset(&packet1, 0, sizeof(packet1));
        packet1.crc32 = packet_in.crc32;
        packet1.target_system = packet_in.target_system;
        packet1.target_component = packet_in.target_component;
        packet1.action = packet_in.action;
        
        mav_array_memcpy(packet1.platform_id, packet_in.platform_id, sizeof(char)*16);
        
#ifdef MAVLINK_STATUS_FLAG_OUT_MAVLINK1
        if (status->flags & MAVLINK_STATUS_FLAG_OUT_MAVLINK1) {
           // cope with extensions
           memset(MAVLINK_MSG_ID_GRIFO_GAIN_LOCK_MIN_LEN + (char *)&packet1, 0, sizeof(packet1)-MAVLINK_MSG_ID_GRIFO_GAIN_LOCK_MIN_LEN);
        }
#endif
        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_grifo_gain_lock_encode(system_id, component_id, &msg, &packet1);
    mavlink_msg_grifo_gain_lock_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_grifo_gain_lock_pack(system_id, component_id, &msg , packet1.target_system , packet1.target_component , packet1.action , packet1.crc32 , packet1.platform_id );
    mavlink_msg_grifo_gain_lock_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_grifo_gain_lock_pack_chan(system_id, component_id, MAVLINK_COMM_0, &msg , packet1.target_system , packet1.target_component , packet1.action , packet1.crc32 , packet1.platform_id );
    mavlink_msg_grifo_gain_lock_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
        mavlink_msg_to_send_buffer(buffer, &msg);
        for (i=0; i<mavlink_msg_get_send_buffer_length(&msg); i++) {
            comm_send_ch(MAVLINK_COMM_0, buffer[i]);
        }
    mavlink_msg_grifo_gain_lock_decode(last_msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);
        
        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_grifo_gain_lock_send(MAVLINK_COMM_1 , packet1.target_system , packet1.target_component , packet1.action , packet1.crc32 , packet1.platform_id );
    mavlink_msg_grifo_gain_lock_decode(last_msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

#ifdef MAVLINK_HAVE_GET_MESSAGE_INFO
    MAVLINK_ASSERT(mavlink_get_message_info_by_name("GRIFO_GAIN_LOCK") != NULL);
    MAVLINK_ASSERT(mavlink_get_message_info_by_id(MAVLINK_MSG_ID_GRIFO_GAIN_LOCK) != NULL);
#endif
}

static void mavlink_test_grifo_gain_lock_status(uint8_t system_id, uint8_t component_id, mavlink_message_t *last_msg)
{
#ifdef MAVLINK_STATUS_FLAG_OUT_MAVLINK1
    mavlink_status_t *status = mavlink_get_channel_status(MAVLINK_COMM_0);
        if ((status->flags & MAVLINK_STATUS_FLAG_OUT_MAVLINK1) && MAVLINK_MSG_ID_GRIFO_GAIN_LOCK_STATUS >= 256) {
            return;
        }
#endif
    mavlink_message_t msg;
        uint8_t buffer[MAVLINK_MAX_PACKET_LEN];
        uint16_t i;
    mavlink_grifo_gain_lock_status_t packet_in = {
        963497464,963497672,963497880,41,"NOPQRSTUVWXYZAB"
    };
    mavlink_grifo_gain_lock_status_t packet1, packet2;
        memset(&packet1, 0, sizeof(packet1));
        packet1.time_boot_ms = packet_in.time_boot_ms;
        packet1.crc32_locked = packet_in.crc32_locked;
        packet1.crc32_current = packet_in.crc32_current;
        packet1.state = packet_in.state;
        
        mav_array_memcpy(packet1.platform_id, packet_in.platform_id, sizeof(char)*16);
        
#ifdef MAVLINK_STATUS_FLAG_OUT_MAVLINK1
        if (status->flags & MAVLINK_STATUS_FLAG_OUT_MAVLINK1) {
           // cope with extensions
           memset(MAVLINK_MSG_ID_GRIFO_GAIN_LOCK_STATUS_MIN_LEN + (char *)&packet1, 0, sizeof(packet1)-MAVLINK_MSG_ID_GRIFO_GAIN_LOCK_STATUS_MIN_LEN);
        }
#endif
        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_grifo_gain_lock_status_encode(system_id, component_id, &msg, &packet1);
    mavlink_msg_grifo_gain_lock_status_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_grifo_gain_lock_status_pack(system_id, component_id, &msg , packet1.time_boot_ms , packet1.state , packet1.crc32_locked , packet1.crc32_current , packet1.platform_id );
    mavlink_msg_grifo_gain_lock_status_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_grifo_gain_lock_status_pack_chan(system_id, component_id, MAVLINK_COMM_0, &msg , packet1.time_boot_ms , packet1.state , packet1.crc32_locked , packet1.crc32_current , packet1.platform_id );
    mavlink_msg_grifo_gain_lock_status_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
        mavlink_msg_to_send_buffer(buffer, &msg);
        for (i=0; i<mavlink_msg_get_send_buffer_length(&msg); i++) {
            comm_send_ch(MAVLINK_COMM_0, buffer[i]);
        }
    mavlink_msg_grifo_gain_lock_status_decode(last_msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);
        
        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_grifo_gain_lock_status_send(MAVLINK_COMM_1 , packet1.time_boot_ms , packet1.state , packet1.crc32_locked , packet1.crc32_current , packet1.platform_id );
    mavlink_msg_grifo_gain_lock_status_decode(last_msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

#ifdef MAVLINK_HAVE_GET_MESSAGE_INFO
    MAVLINK_ASSERT(mavlink_get_message_info_by_name("GRIFO_GAIN_LOCK_STATUS") != NULL);
    MAVLINK_ASSERT(mavlink_get_message_info_by_id(MAVLINK_MSG_ID_GRIFO_GAIN_LOCK_STATUS) != NULL);
#endif
}

static void mavlink_test_grifo_link_stats(uint8_t system_id, uint8_t component_id, mavlink_message_t *last_msg)
{
#ifdef MAVLINK_STATUS_FLAG_OUT_MAVLINK1
    mavlink_status_t *status = mavlink_get_channel_status(MAVLINK_COMM_0);
        if ((status->flags & MAVLINK_STATUS_FLAG_OUT_MAVLINK1) && MAVLINK_MSG_ID_GRIFO_LINK_STATS >= 256) {
            return;
        }
#endif
    mavlink_message_t msg;
        uint8_t buffer[MAVLINK_MAX_PACKET_LEN];
        uint16_t i;
    mavlink_grifo_link_stats_t packet_in = {
        963497464,963497672,963497880,17859,17963,18067,187
    };
    mavlink_grifo_link_stats_t packet1, packet2;
        memset(&packet1, 0, sizeof(packet1));
        packet1.time_boot_ms = packet_in.time_boot_ms;
        packet1.rx_packets = packet_in.rx_packets;
        packet1.rx_lost = packet_in.rx_lost;
        packet1.rx_crc_errors = packet_in.rx_crc_errors;
        packet1.uart_overruns = packet_in.uart_overruns;
        packet1.tx_dropped = packet_in.tx_dropped;
        packet1.tx_buffer_peak = packet_in.tx_buffer_peak;
        
        
#ifdef MAVLINK_STATUS_FLAG_OUT_MAVLINK1
        if (status->flags & MAVLINK_STATUS_FLAG_OUT_MAVLINK1) {
           // cope with extensions
           memset(MAVLINK_MSG_ID_GRIFO_LINK_STATS_MIN_LEN + (char *)&packet1, 0, sizeof(packet1)-MAVLINK_MSG_ID_GRIFO_LINK_STATS_MIN_LEN);
        }
#endif
        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_grifo_link_stats_encode(system_id, component_id, &msg, &packet1);
    mavlink_msg_grifo_link_stats_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_grifo_link_stats_pack(system_id, component_id, &msg , packet1.time_boot_ms , packet1.rx_packets , packet1.rx_lost , packet1.rx_crc_errors , packet1.uart_overruns , packet1.tx_dropped , packet1.tx_buffer_peak );
    mavlink_msg_grifo_link_stats_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_grifo_link_stats_pack_chan(system_id, component_id, MAVLINK_COMM_0, &msg , packet1.time_boot_ms , packet1.rx_packets , packet1.rx_lost , packet1.rx_crc_errors , packet1.uart_overruns , packet1.tx_dropped , packet1.tx_buffer_peak );
    mavlink_msg_grifo_link_stats_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
        mavlink_msg_to_send_buffer(buffer, &msg);
        for (i=0; i<mavlink_msg_get_send_buffer_length(&msg); i++) {
            comm_send_ch(MAVLINK_COMM_0, buffer[i]);
        }
    mavlink_msg_grifo_link_stats_decode(last_msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);
        
        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_grifo_link_stats_send(MAVLINK_COMM_1 , packet1.time_boot_ms , packet1.rx_packets , packet1.rx_lost , packet1.rx_crc_errors , packet1.uart_overruns , packet1.tx_dropped , packet1.tx_buffer_peak );
    mavlink_msg_grifo_link_stats_decode(last_msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

#ifdef MAVLINK_HAVE_GET_MESSAGE_INFO
    MAVLINK_ASSERT(mavlink_get_message_info_by_name("GRIFO_LINK_STATS") != NULL);
    MAVLINK_ASSERT(mavlink_get_message_info_by_id(MAVLINK_MSG_ID_GRIFO_LINK_STATS) != NULL);
#endif
}

static void mavlink_test_uav_attitude_control_status(uint8_t system_id, uint8_t component_id, mavlink_message_t *last_msg)
{
#ifdef MAVLINK_STATUS_FLAG_OUT_MAVLINK1
    mavlink_status_t *status = mavlink_get_channel_status(MAVLINK_COMM_0);
        if ((status->flags & MAVLINK_STATUS_FLAG_OUT_MAVLINK1) && MAVLINK_MSG_ID_UAV_ATTITUDE_CONTROL_STATUS >= 256) {
            return;
        }
#endif
    mavlink_message_t msg;
        uint8_t buffer[MAVLINK_MAX_PACKET_LEN];
        uint16_t i;
    mavlink_uav_attitude_control_status_t packet_in = {
        963497464,963497672,963497880,{ 101.0, 102.0, 103.0 },{ 185.0, 186.0, 187.0 },{ 269.0, 270.0, 271.0 },{ 353.0, 354.0, 355.0 }
    };
    mavlink_uav_attitude_control_status_t packet1, packet2;
        memset(&packet1, 0, sizeof(packet1));
        packet1.time_boot_ms = packet_in.time_boot_ms;
        packet1.ticks = packet_in.ticks;
        packet1.subticks = packet_in.subticks;
        
        mav_array_memcpy(packet1.att_ref, packet_in.att_ref, sizeof(float)*3);
        mav_array_memcpy(packet1.rate_ref, packet_in.rate_ref, sizeof(float)*3);
        mav_array_memcpy(packet1.rate, packet_in.rate, sizeof(float)*3);
        mav_array_memcpy(packet1.u, packet_in.u, sizeof(float)*3);
        
#ifdef MAVLINK_STATUS_FLAG_OUT_MAVLINK1
        if (status->flags & MAVLINK_STATUS_FLAG_OUT_MAVLINK1) {
           // cope with extensions
           memset(MAVLINK_MSG_ID_UAV_ATTITUDE_CONTROL_STATUS_MIN_LEN + (char *)&packet1, 0, sizeof(packet1)-MAVLINK_MSG_ID_UAV_ATTITUDE_CONTROL_STATUS_MIN_LEN);
        }
#endif
        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_uav_attitude_control_status_encode(system_id, component_id, &msg, &packet1);
    mavlink_msg_uav_attitude_control_status_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_uav_attitude_control_status_pack(system_id, component_id, &msg , packet1.time_boot_ms , packet1.ticks , packet1.subticks , packet1.att_ref , packet1.rate_ref , packet1.rate , packet1.u );
    mavlink_msg_uav_attitude_control_status_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_uav_attitude_control_status_pack_chan(system_id, component_id, MAVLINK_COMM_0, &msg , packet1.time_boot_ms , packet1.ticks , packet1.subticks , packet1.att_ref , packet1.rate_ref , packet1.rate , packet1.u );
    mavlink_msg_uav_attitude_control_status_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
        mavlink_msg_to_send_buffer(buffer, &msg);
        for (i=0; i<mavlink_msg_get_send_buffer_length(&msg); i++) {
            comm_send_ch(MAVLINK_COMM_0, buffer[i]);
        }
    mavlink_msg_uav_attitude_control_status_decode(last_msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);
        
        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_uav_attitude_control_status_send(MAVLINK_COMM_1 , packet1.time_boot_ms , packet1.ticks , packet1.subticks , packet1.att_ref , packet1.rate_ref , packet1.rate , packet1.u );
    mavlink_msg_uav_attitude_control_status_decode(last_msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

#ifdef MAVLINK_HAVE_GET_MESSAGE_INFO
    MAVLINK_ASSERT(mavlink_get_message_info_by_name("UAV_ATTITUDE_CONTROL_STATUS") != NULL);
    MAVLINK_ASSERT(mavlink_get_message_info_by_id(MAVLINK_MSG_ID_UAV_ATTITUDE_CONTROL_STATUS) != NULL);
#endif
}

static void mavlink_test_grifo_gnss_select(uint8_t system_id, uint8_t component_id, mavlink_message_t *last_msg)
{
#ifdef MAVLINK_STATUS_FLAG_OUT_MAVLINK1
    mavlink_status_t *status = mavlink_get_channel_status(MAVLINK_COMM_0);
        if ((status->flags & MAVLINK_STATUS_FLAG_OUT_MAVLINK1) && MAVLINK_MSG_ID_GRIFO_GNSS_SELECT >= 256) {
            return;
        }
#endif
    mavlink_message_t msg;
        uint8_t buffer[MAVLINK_MAX_PACKET_LEN];
        uint16_t i;
    mavlink_grifo_gnss_select_t packet_in = {
        963497464,963497672,29
    };
    mavlink_grifo_gnss_select_t packet1, packet2;
        memset(&packet1, 0, sizeof(packet1));
        packet1.time_boot_ms = packet_in.time_boot_ms;
        packet1.discrepancy_cm = packet_in.discrepancy_cm;
        packet1.source = packet_in.source;
        
        
#ifdef MAVLINK_STATUS_FLAG_OUT_MAVLINK1
        if (status->flags & MAVLINK_STATUS_FLAG_OUT_MAVLINK1) {
           // cope with extensions
           memset(MAVLINK_MSG_ID_GRIFO_GNSS_SELECT_MIN_LEN + (char *)&packet1, 0, sizeof(packet1)-MAVLINK_MSG_ID_GRIFO_GNSS_SELECT_MIN_LEN);
        }
#endif
        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_grifo_gnss_select_encode(system_id, component_id, &msg, &packet1);
    mavlink_msg_grifo_gnss_select_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_grifo_gnss_select_pack(system_id, component_id, &msg , packet1.time_boot_ms , packet1.source , packet1.discrepancy_cm );
    mavlink_msg_grifo_gnss_select_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_grifo_gnss_select_pack_chan(system_id, component_id, MAVLINK_COMM_0, &msg , packet1.time_boot_ms , packet1.source , packet1.discrepancy_cm );
    mavlink_msg_grifo_gnss_select_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
        mavlink_msg_to_send_buffer(buffer, &msg);
        for (i=0; i<mavlink_msg_get_send_buffer_length(&msg); i++) {
            comm_send_ch(MAVLINK_COMM_0, buffer[i]);
        }
    mavlink_msg_grifo_gnss_select_decode(last_msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);
        
        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_grifo_gnss_select_send(MAVLINK_COMM_1 , packet1.time_boot_ms , packet1.source , packet1.discrepancy_cm );
    mavlink_msg_grifo_gnss_select_decode(last_msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

#ifdef MAVLINK_HAVE_GET_MESSAGE_INFO
    MAVLINK_ASSERT(mavlink_get_message_info_by_name("GRIFO_GNSS_SELECT") != NULL);
    MAVLINK_ASSERT(mavlink_get_message_info_by_id(MAVLINK_MSG_ID_GRIFO_GNSS_SELECT) != NULL);
#endif
}

static void mavlink_test_grifo_tuning_setpoint(uint8_t system_id, uint8_t component_id, mavlink_message_t *last_msg)
{
#ifdef MAVLINK_STATUS_FLAG_OUT_MAVLINK1
    mavlink_status_t *status = mavlink_get_channel_status(MAVLINK_COMM_0);
        if ((status->flags & MAVLINK_STATUS_FLAG_OUT_MAVLINK1) && MAVLINK_MSG_ID_GRIFO_TUNING_SETPOINT >= 256) {
            return;
        }
#endif
    mavlink_message_t msg;
        uint8_t buffer[MAVLINK_MAX_PACKET_LEN];
        uint16_t i;
    mavlink_grifo_tuning_setpoint_t packet_in = {
        17.0,45.0,17651,17755,41,108,175
    };
    mavlink_grifo_tuning_setpoint_t packet1, packet2;
        memset(&packet1, 0, sizeof(packet1));
        packet1.reference = packet_in.reference;
        packet1.aux = packet_in.aux;
        packet1.test_id = packet_in.test_id;
        packet1.seq = packet_in.seq;
        packet1.target_system = packet_in.target_system;
        packet1.target_component = packet_in.target_component;
        packet1.loop = packet_in.loop;
        
        
#ifdef MAVLINK_STATUS_FLAG_OUT_MAVLINK1
        if (status->flags & MAVLINK_STATUS_FLAG_OUT_MAVLINK1) {
           // cope with extensions
           memset(MAVLINK_MSG_ID_GRIFO_TUNING_SETPOINT_MIN_LEN + (char *)&packet1, 0, sizeof(packet1)-MAVLINK_MSG_ID_GRIFO_TUNING_SETPOINT_MIN_LEN);
        }
#endif
        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_grifo_tuning_setpoint_encode(system_id, component_id, &msg, &packet1);
    mavlink_msg_grifo_tuning_setpoint_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_grifo_tuning_setpoint_pack(system_id, component_id, &msg , packet1.target_system , packet1.target_component , packet1.test_id , packet1.seq , packet1.loop , packet1.reference , packet1.aux );
    mavlink_msg_grifo_tuning_setpoint_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_grifo_tuning_setpoint_pack_chan(system_id, component_id, MAVLINK_COMM_0, &msg , packet1.target_system , packet1.target_component , packet1.test_id , packet1.seq , packet1.loop , packet1.reference , packet1.aux );
    mavlink_msg_grifo_tuning_setpoint_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
        mavlink_msg_to_send_buffer(buffer, &msg);
        for (i=0; i<mavlink_msg_get_send_buffer_length(&msg); i++) {
            comm_send_ch(MAVLINK_COMM_0, buffer[i]);
        }
    mavlink_msg_grifo_tuning_setpoint_decode(last_msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);
        
        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_grifo_tuning_setpoint_send(MAVLINK_COMM_1 , packet1.target_system , packet1.target_component , packet1.test_id , packet1.seq , packet1.loop , packet1.reference , packet1.aux );
    mavlink_msg_grifo_tuning_setpoint_decode(last_msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

#ifdef MAVLINK_HAVE_GET_MESSAGE_INFO
    MAVLINK_ASSERT(mavlink_get_message_info_by_name("GRIFO_TUNING_SETPOINT") != NULL);
    MAVLINK_ASSERT(mavlink_get_message_info_by_id(MAVLINK_MSG_ID_GRIFO_TUNING_SETPOINT) != NULL);
#endif
}

static void mavlink_test_grifo_tuning_status(uint8_t system_id, uint8_t component_id, mavlink_message_t *last_msg)
{
#ifdef MAVLINK_STATUS_FLAG_OUT_MAVLINK1
    mavlink_status_t *status = mavlink_get_channel_status(MAVLINK_COMM_0);
        if ((status->flags & MAVLINK_STATUS_FLAG_OUT_MAVLINK1) && MAVLINK_MSG_ID_GRIFO_TUNING_STATUS >= 256) {
            return;
        }
#endif
    mavlink_message_t msg;
        uint8_t buffer[MAVLINK_MAX_PACKET_LEN];
        uint16_t i;
    mavlink_grifo_tuning_status_t packet_in = {
        963497464,963497672,73.0,101.0,129.0,157.0,185.0,18691,18795,101,168
    };
    mavlink_grifo_tuning_status_t packet1, packet2;
        memset(&packet1, 0, sizeof(packet1));
        packet1.time_boot_ms = packet_in.time_boot_ms;
        packet1.ticks = packet_in.ticks;
        packet1.reference = packet_in.reference;
        packet1.measured = packet_in.measured;
        packet1.measured2 = packet_in.measured2;
        packet1.output = packet_in.output;
        packet1.output2 = packet_in.output2;
        packet1.test_id = packet_in.test_id;
        packet1.seq = packet_in.seq;
        packet1.loop = packet_in.loop;
        packet1.state = packet_in.state;
        
        
#ifdef MAVLINK_STATUS_FLAG_OUT_MAVLINK1
        if (status->flags & MAVLINK_STATUS_FLAG_OUT_MAVLINK1) {
           // cope with extensions
           memset(MAVLINK_MSG_ID_GRIFO_TUNING_STATUS_MIN_LEN + (char *)&packet1, 0, sizeof(packet1)-MAVLINK_MSG_ID_GRIFO_TUNING_STATUS_MIN_LEN);
        }
#endif
        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_grifo_tuning_status_encode(system_id, component_id, &msg, &packet1);
    mavlink_msg_grifo_tuning_status_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_grifo_tuning_status_pack(system_id, component_id, &msg , packet1.time_boot_ms , packet1.ticks , packet1.test_id , packet1.seq , packet1.loop , packet1.state , packet1.reference , packet1.measured , packet1.measured2 , packet1.output , packet1.output2 );
    mavlink_msg_grifo_tuning_status_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_grifo_tuning_status_pack_chan(system_id, component_id, MAVLINK_COMM_0, &msg , packet1.time_boot_ms , packet1.ticks , packet1.test_id , packet1.seq , packet1.loop , packet1.state , packet1.reference , packet1.measured , packet1.measured2 , packet1.output , packet1.output2 );
    mavlink_msg_grifo_tuning_status_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
        mavlink_msg_to_send_buffer(buffer, &msg);
        for (i=0; i<mavlink_msg_get_send_buffer_length(&msg); i++) {
            comm_send_ch(MAVLINK_COMM_0, buffer[i]);
        }
    mavlink_msg_grifo_tuning_status_decode(last_msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);
        
        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_grifo_tuning_status_send(MAVLINK_COMM_1 , packet1.time_boot_ms , packet1.ticks , packet1.test_id , packet1.seq , packet1.loop , packet1.state , packet1.reference , packet1.measured , packet1.measured2 , packet1.output , packet1.output2 );
    mavlink_msg_grifo_tuning_status_decode(last_msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

#ifdef MAVLINK_HAVE_GET_MESSAGE_INFO
    MAVLINK_ASSERT(mavlink_get_message_info_by_name("GRIFO_TUNING_STATUS") != NULL);
    MAVLINK_ASSERT(mavlink_get_message_info_by_id(MAVLINK_MSG_ID_GRIFO_TUNING_STATUS) != NULL);
#endif
}

static void mavlink_test_grifo(uint8_t system_id, uint8_t component_id, mavlink_message_t *last_msg)
{
    mavlink_test_ugv_control_status(system_id, component_id, last_msg);
    mavlink_test_grifo_time_sync(system_id, component_id, last_msg);
    mavlink_test_grifo_sensor_health(system_id, component_id, last_msg);
    mavlink_test_grifo_gain_lock(system_id, component_id, last_msg);
    mavlink_test_grifo_gain_lock_status(system_id, component_id, last_msg);
    mavlink_test_grifo_link_stats(system_id, component_id, last_msg);
    mavlink_test_uav_attitude_control_status(system_id, component_id, last_msg);
    mavlink_test_grifo_gnss_select(system_id, component_id, last_msg);
    mavlink_test_grifo_tuning_setpoint(system_id, component_id, last_msg);
    mavlink_test_grifo_tuning_status(system_id, component_id, last_msg);
}

#ifdef __cplusplus
}
#endif // __cplusplus
#endif // GRIFO_TESTSUITE_H
