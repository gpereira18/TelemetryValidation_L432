#ifndef FAULT_H
#define FAULT_H

#include <stdint.h>

/*Fault codes*/
#define FAULT_GNSS_NO_FIX 0x0001
#define FAULT_GNSS_TIMEOUT 0x0002
#define FAULT_BARO_RANGE 0x0010
#define FAULT_BARO_TIMEOUT 0x0011
#define FAULT_IMU_TIMEOUT 0x0020
#define FAULT_BATT_LOW 0x0030
#define FAULT_BATT_CRITICAL 0x0031
#define FAULT_BATT_ERROR 0x0032
#define FAULT_CRC 0x00F0
#define FAULT_FRAG_TIMEOUT 0x00F1
#define FAULT_FRAG_MISSING 0x00F2
#define FAULT_EOT 0x00F3
#define FAULT_SYSTEM_INIT 0xFF00
#define FAULT_UNKNOWN 0xFFFF

/*Fault sources*/
#define FAULT_SRC_GNSS 0x00
#define FAULT_SRC_BARO 0x01
#define FAULT_SRC_IMU 0x02
#define FAULT_SRC_BATT 0x03
#define FAULT_SRC_SYSTEM 0xFF

/*Severity*/
#define SEVERITY_INFO 0x00
#define SEVERITY_WARNING 0x01
#define SEVERITY_ERROR 0x02
#define SEVERITY_CRITICAL 0x03

void fault_emit(uint16_t fault_seq, uint16_t fault_code, uint8_t fault_src, uint8_t severity);

#endif