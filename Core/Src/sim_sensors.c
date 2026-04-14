#include "sim_sensors.h"
#include "main.h"
#include <stdint.h>

#define GNSS_START_LAT -32.00615f
#define GNSS_START_LON 115.89100f
#define GNSS_START_ALT 100.0f
#define GNSS_LAT_DRIFT -0.0000062f
#define GNSS_LON_DRIFT 0.0001565f
#define GNSS_ASCENT_MS 5.6f
#define GNSS_BASE_UTC_S 49216
#define GNSS_FIX_DELAY_S 3.0f
#define BATT_START_PCT 100.0f
#define BATT_DISCHARGE 0.0033f
#define BATT_BASE_UTC_S 43200 

void sim_gnss_get(GnssData *out) {
    float t = (float)HAL_GetTick() / 1000.0f;

    out->lat = GNSS_START_LAT + GNSS_LAT_DRIFT * t;
    out->lon = GNSS_START_LON + GNSS_LON_DRIFT * t;
    out->alt = GNSS_START_ALT + GNSS_ASCENT_MS * t;

    uint32_t utc_s = GNSS_BASE_UTC_S + (uint32_t)t;
    uint32_t h = utc_s / 3600;
    uint32_t m = (utc_s % 3600) / 60;
    uint32_t s = utc_s % 60;
    out->time = (float)(h * 10000 + m * 100 + s);

    if (t >= GNSS_FIX_DELAY_S) {
        out->fix_valid = 1;
    }
    else {
        out->fix_valid = 0;
    }
}

void sim_baro_get(BaroData *out) {
    float t = (float)HAL_GetTick() / 1000.0f;
    float alt = 100.0f + 5.6f * t;

    out->temp_c = (int16_t)(25.0f - (11.0f * alt / 1000.0f));
    
    int32_t p = 101800 - (int32_t)(8.0f * alt);
    if (p < 1000) {
        p = 1000;
    }
    out->pressure_pa = (uint32_t)p;
}

void sim_imu_get(ImuData *out) {
    float t = (float)HAL_GetTick() / 1000.0f;

    out->ax = (int16_t)(4229 + 3.75f * t);
    out->ay = (int16_t)(1466 - 4.23f * t);
    out->az = (int16_t)(8290 + 0.99f * t);
    out->gx = (int16_t)(158 + 0.40f * t);
    out->gy = (int16_t)(-2 - 0.22f * t);
    out->gz = (int16_t)(-51 + 0.06f * t);
    out->mx = (int16_t)(-99 + 0.30f * t);
    out->my = (int16_t)(188 - 0.20f * t);
    out->mz = (int16_t)(241);
}

void sim_batt_get(BattData *out) {
    float t = (float)HAL_GetTick() / 1000.0f;
    float pct = BATT_START_PCT - (BATT_DISCHARGE * t);
    if (pct < 0.0f) pct = 0.0f;

    out->pct = (uint8_t)pct;
    out->status = 0x00;

    uint32_t utc_s = BATT_BASE_UTC_S + (uint32_t)t;
    uint16_t h = (uint16_t)(utc_s / 3600);
    uint16_t m = (uint16_t)((utc_s % 3600) / 60);
    out->time_hhmm = (uint16_t)(h * 100 + m);
}



