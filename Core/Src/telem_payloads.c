#include "telem_payloads.h"
#include "telem_packet.h"
#include "sim_sensors.h"
#include "main.h"
#include <string.h>
#include <stdint.h>
#include "fault_inject.h"

uint16_t g_tx_count = 0;
uint16_t g_error_count = 0;

void telem_send_gnss(void) {
    GnssData d;
    sim_gnss_get(&d);

    if (fault_inject_get_active() == INJECT_GNSS_NO_FIX) {
        d.lat = 0.0f;
        d.lon = 0.0f;
        d.alt = 0.0f;
    }

    uint8_t payload[16];
    memcpy(&payload[0], &d.time, 4);
    memcpy(&payload[4], &d.lat, 4);
    memcpy(&payload[8], &d.lon, 4);
    memcpy(&payload[12], &d.alt, 4);

    telem_send_packet(0x00, payload, 16);
    g_tx_count++;
}

void telem_send_baro(void) {
    BaroData d;
    sim_baro_get(&d);

    if (fault_inject_get_active() == INJECT_BARO_RANGE) {
        d.pressure_pa = 200;
    }

    uint8_t payload[6];
    payload[0] = (uint8_t)(d.pressure_pa & 0xFF);
    payload[1] = (uint8_t)((d.pressure_pa >> 8) & 0xFF);
    payload[2] = (uint8_t)((d.pressure_pa >> 16) & 0xFF);
    payload[3] = (uint8_t)((d.pressure_pa >> 24) & 0xFF);
    payload[4] = (uint8_t)(d.temp_c & 0xFF);
    payload[5] = (uint8_t)((d.temp_c >> 8) & 0xFF);

    telem_send_packet(0x10, payload, 6);
    g_tx_count++;
}

void telem_send_imu(void) {
    ImuData d;
    sim_imu_get(&d);

    uint8_t payload[18];
    payload[0] = (uint8_t)(d.ax & 0xFF);
    payload[1]  = (uint8_t)((d.ax >> 8) & 0xFF);
    payload[2]  = (uint8_t)(d.ay & 0xFF);
    payload[3]  = (uint8_t)((d.ay >> 8) & 0xFF);
    payload[4]  = (uint8_t)(d.az & 0xFF);
    payload[5]  = (uint8_t)((d.az >> 8) & 0xFF);
    payload[6]  = (uint8_t)(d.gx & 0xFF);
    payload[7]  = (uint8_t)((d.gx >> 8) & 0xFF);
    payload[8]  = (uint8_t)(d.gy & 0xFF);
    payload[9]  = (uint8_t)((d.gy >> 8) & 0xFF);
    payload[10] = (uint8_t)(d.gz & 0xFF);
    payload[11] = (uint8_t)((d.gz >> 8) & 0xFF);
    payload[12] = (uint8_t)(d.mx & 0xFF);
    payload[13] = (uint8_t)((d.mx >> 8) & 0xFF);
    payload[14] = (uint8_t)(d.my & 0xFF);
    payload[15] = (uint8_t)((d.my >> 8) & 0xFF);
    payload[16] = (uint8_t)(d.mz & 0xFF);
    payload[17] = (uint8_t)((d.mz >> 8) & 0xFF);

    telem_send_packet(0x20, payload, 18);
    g_tx_count++;
}

void telem_send_batt(void) {
    BattData d;
    sim_batt_get(&d);

    InjectionScenario s = fault_inject_get_active();
    if (s == INJECT_BATT_LOW) {
        d.pct = 15;
    } else if (s == INJECT_BATT_CRITICAL) {
        d.pct = 5;
    } else if (s == INJECT_BATT_ERROR) {
        d.status = 0x01;
    }

    uint8_t payload[4];
    payload[0] = (uint8_t)(d.time_hhmm & 0xFF);
    payload[1] = (uint8_t)((d.time_hhmm >> 8) & 0xFF);
    payload[2] = d.pct;
    payload[3] = d.status;

    telem_send_packet(0x30, payload, 4);
    g_tx_count++;
}

void telem_send_heartbeat(void) {
    uint32_t uptime = HAL_GetTick() / 1000;

    uint8_t payload[8];
    payload[0] = (uint8_t)(uptime & 0xFF);
    payload[1] = (uint8_t)((uptime >> 8) & 0xFF);
    payload[2] = (uint8_t)((uptime >> 16) & 0xFF);
    payload[3] = (uint8_t)((uptime >> 24) & 0xFF);
    payload[4] = (uint8_t)(g_tx_count & 0xFF);
    payload[5] = (uint8_t)((g_tx_count >> 8) & 0xFF);
    payload[6] = (uint8_t)(g_error_count & 0xFF);
    payload[7] = (uint8_t)((g_error_count >> 8) & 0xFF);

    telem_send_packet(0x40, payload, 8);
    g_tx_count++;
}