#include "fault_inject.h"
#include "fault.h"

typedef struct {
    uint32_t start_ms;
    uint32_t end_ms;
    InjectionScenario scenario;
} InjectEntry;

static const InjectEntry schedule[] = {
    {  5000, 11000, INJECT_GNSS_NO_FIX },
    { 14000, 16500, INJECT_GNSS_TIMEOUT },
    { 19500, 20000, INJECT_BARO_RANGE },
    { 22000, 22400, INJECT_BARO_TIMEOUT },
    { 24400, 24550, INJECT_IMU_TIMEOUT },
    { 26550, 28550, INJECT_BATT_LOW },
    { 28550, 30550, INJECT_BATT_CRITICAL },
    { 30550, 31550, INJECT_BATT_ERROR },
    { 33550, 33700, INJECT_CRC_CORRUPT },
    { 40100, 40200, INJECT_EOT },
};

#define SCHEDULE_LENGTH (sizeof(schedule) / sizeof(schedule[0]))

static InjectionScenario g_active = INJECT_NONE;
static InjectionScenario g_prev = INJECT_NONE;

void fault_inject_tick(uint32_t now_ms) {
    InjectionScenario found = INJECT_NONE;
    
    for (uint8_t i = 0; i < SCHEDULE_LENGTH; i++) {
        if (now_ms >= schedule[i].start_ms && now_ms < schedule[i].end_ms) {
            found = schedule[i].scenario;
            break;
        }
    }

    g_active = found;

    if (g_active != g_prev) {
        if (g_active == INJECT_GNSS_NO_FIX) {
            fault_emit(0x0000, FAULT_GNSS_NO_FIX, FAULT_SRC_GNSS, SEVERITY_WARNING);
        } else if (g_active == INJECT_GNSS_TIMEOUT) {
            fault_emit(0x0000, FAULT_GNSS_TIMEOUT, FAULT_SRC_GNSS, SEVERITY_ERROR);
        } else if (g_active == INJECT_BARO_RANGE) {
            fault_emit(0x0000, FAULT_BARO_RANGE, FAULT_SRC_BARO, SEVERITY_WARNING);
        } else if (g_active == INJECT_BARO_TIMEOUT) {
            fault_emit(0x0000, FAULT_BARO_TIMEOUT, FAULT_SRC_BARO, SEVERITY_ERROR);
        } else if (g_active == INJECT_IMU_TIMEOUT) {
            fault_emit(0x0000, FAULT_IMU_TIMEOUT, FAULT_SRC_IMU, SEVERITY_ERROR);
        } else if (g_active == INJECT_BATT_LOW) {
            fault_emit(0x0000, FAULT_BATT_LOW, FAULT_SRC_BATT, SEVERITY_WARNING);
        } else if (g_active == INJECT_BATT_CRITICAL) {
            fault_emit(0x0000, FAULT_BATT_CRITICAL, FAULT_SRC_BATT, SEVERITY_ERROR);
        } else if (g_active == INJECT_BATT_ERROR) {
            fault_emit(0x0000, FAULT_BATT_ERROR, FAULT_SRC_BATT, SEVERITY_ERROR);
        } 
        g_prev = g_active;
    }
}

InjectionScenario fault_inject_get_active(void) {
    return g_active;
}
