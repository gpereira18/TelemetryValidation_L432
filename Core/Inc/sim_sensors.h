#ifndef SIM_SENSORS_H
#define SIM_SENSORS_H

#include <stdint.h>

typedef struct {
    float time;
    float lat;
    float lon;
    float alt;
    uint8_t fix_valid;
} GnssData;

typedef struct {
    uint32_t pressure_pa;
    int16_t temp_c;
} BaroData;

typedef struct {
    int16_t ax, ay, az;
    int16_t gx, gy, gz;
    int16_t mx, my, mz;
} ImuData;

typedef struct {
    uint16_t time_hhmm;
    uint8_t pct;
    uint8_t status;
} BattData;

void sim_gnss_get(GnssData *out);
void sim_baro_get(BaroData *out);
void sim_imu_get(ImuData *out);
void sim_batt_get(BattData *out);

#endif