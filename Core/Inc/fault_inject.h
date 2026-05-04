#ifndef FAULT_INJECT_H
#define FAULT_INJECT_H

#include <stdint.h>

typedef enum {
    INJECT_NONE = 0,
    INJECT_GNSS_NO_FIX,
    INJECT_GNSS_TIMEOUT,
    INJECT_BARO_RANGE,
    INJECT_BARO_TIMEOUT,
    INJECT_IMU_TIMEOUT,
    INJECT_BATT_LOW,
    INJECT_BATT_CRITICAL,
    INJECT_BATT_ERROR,
    INJECT_CRC_CORRUPT,
    INJECT_EOT,
} InjectionScenario;

void fault_inject_tick(uint32_t now_ms);
InjectionScenario fault_inject_get_active(void);

#endif