# Interface Control Document (ICD)
## CubeSat Telemetry Validation System
### for Perth Aerospace Student Team


---

## 1. Scope and Purpose

This document defines the interface between the STM32-based onboard transmitter and the Python-based ground station receiver for the PAST CubeSat Telemetry Validation project.

It covers:
- Packet framing and byte layout
- Payload definitions for each sensor stream
- Fragmentation and reassembly for multi-packet messages
- Integrity verification and error handling behaviour
- Timing expectations and fault definitions

---

## 2. System Overview

(flowchart of system)

---

## 3. Link Parameters

| Parameter       | Value                                   |
| --------------- | --------------------------------------- |
| Physical medium | UART (USB serial for testing)           |
| Baud rate       | 115200                                  |
| Data bits       | 8                                       |
| Stop bits       | 1                                       |
| Parity          | None                                    |
| Max packet size | 256 bytes                               |
| Byte order      | Little-endian for all multi-byte fields |
| CRC algorithm   | CRC-16/CCITT                            |

---

## 4. Packet Frame Format

Every packet uses the following frame:

| Byte(s)     | Field   | Size | Description                                       |
| ----------- | ------- | ---- | ------------------------------------------------- |
| 0           | SYNC1   | 1 B  | Magic byte 1: 0xAA                                |
| 1           | SYNC2   | 1 B  | Magic byte 2: 0x55                                |
| 2           | TYPE    | 1 B  | Packet type and flags                             |
| 3-4         | SEQ_NUM | 2 B  | Global sequence counter, uint16                   |
| 5           | LENGTH  | 1 B  | Payload length in bytes (0-248)                   |
| 6-(5+N)     | PAYLOAD | N B  | Type-specific payload                             |
| (6+N)-(7+N) | CRC16   | 2 B  | CRC-16/CCITT, little-endian (excludes sync bytes) |

Total overhead: 8 bytes.
Maximum payload: 248 bytes (256 - 8).

### 4.1 TYPE Byte

Bits 7-4 (upper nibble): Packet category
Bits 3-0 (lower nibble): Flags

Upper nibble - packet category:

| Hex Value | Name       |
| --------- | ---------- |
| 0x0       | TELEM_GNSS |
| 0x1       | TELEM_BARO |
| 0x2       | TELEM_IMU  |
| 0x3       | TELEM_BATT |
| 0x4       | HEARTBEAT  |
| 0xF       | FAULT      |

Lower nibble - flags:

| Hex Value | Name   | Description                                            |
| --------- | ------ | ------------------------------------------------------ |
| 0x8       | FRAG   | 1 = this packet is a fragment of a larger message      |
| 0x4       | LAST   | 1 = this is the last (or only) fragment of the message |
| 0x2       | Unused |                                                        |
| 0x1       | Unused |                                                        |

Example TYPE byte values:

| TYPE | Meaning                           |
| ---- | --------------------------------- |
| 0x00 | Any standalone packet (flags = 0) |
| 0x08 | Any middle fragment               |
| 0x0C | Any last fragment                 |
| 0x10 | FAULT                             |

---

## 6. Payload Definitions

### 6.1 TELEM_GNSS (0x0_)

Payload size: 16 bytes

| Offset | Field     | Type    | Size | Units     | Notes                                         |
| ------ | --------- | ------- | ---- | --------- | --------------------------------------------- |
| 0      | time      | float32 | 4 B  | HHMMSS.ss | UTC time in HHMMSS.ss format (e.g. 134016.00) |
| 4      | latitude  | float32 | 4 B  | degrees   | Signed decimal degrees. Positive = North      |
| 8      | longitude | float32 | 4 B  | degrees   | Signed decimal degrees. Positive = East       |
| 12     | altitude  | float32 | 4 B  | metres    | Mean Sea Level altitude                       |

---

### 6.2 TELEM_BARO (0x1_)

Payload size: 6 bytes

| Offset | Field | Type | Size | Units | Notes |
|---|---|---|---|---|---|
| 0 | pressure | uint32 | 4 B | Pa | Atmospheric pressure in Pascals (e.g. 101000) |
| 4 | temperature | int16 | 2 B | deg C | Integer degrees Celsius (e.g. 25) |

---

### 6.3 TELEM_IMU (0x2_)

Payload size: 18 bytes

| Offset | Field | Type | Size | Notes |
|---|---|---|---|---|
| 0 | accel_x | int16 | 2 B | Accelerometer X axis |
| 2 | accel_y | int16 | 2 B | Accelerometer Y axis |
| 4 | accel_z | int16 | 2 B | Accelerometer Z axis |
| 6 | gyro_x | int16 | 2 B | Gyroscope X axis |
| 8 | gyro_y | int16 | 2 B | Gyroscope Y axis |
| 10 | gyro_z | int16 | 2 B | Gyroscope Z axis |
| 12 | mag_x | int16 | 2 B | Magnetometer X axis |
| 14 | mag_y | int16 | 2 B | Magnetometer Y axis |
| 16 | mag_z | int16 | 2 B | Magnetometer Z axis |

---

### 6.4 TELEM_BATT (0x3_)

Payload size: 4 bytes

| Offset | Field | Type | Size | Units | Notes |
|---|---|---|---|---|---|
| 0 | time_of_day | uint16 | 2 B | HHMM | Local time as HHMM integer (e.g. 1200 = 12:00) |
| 2 | percentage | uint8 | 1 B | % | State of charge, 0-100 |
| 3 | status | uint8 | 1 B | n/a | 0x00 = OK, 0x01 = ERROR |

---

### 6.5 HEARTBEAT (0x4_)

Payload size: 8 bytes

| Offset | Field | Type | Size | Units | Notes |
|---|---|---|---|---|---|
| 0 | uptime | uint32 | 4 B | seconds | Time since system boot |
| 4 | tx_count | uint16 | 2 B | n/a | Total packets transmitted since boot |
| 6 | error_count | uint16 | 2 B | n/a | Total transmit errors since boot |
 
---

### 6.6 FAULT (0xF0)

Payload size: 6 bytes

| Offset | Field      | Type   | Size | Notes                                                                     |
| ------ | ---------- | ------ | ---- | ------------------------------------------------------------------------- |
| 0      | fault_seq  | uint16 | 2 B  | SEQ_NUM of the packet that triggered the fault (0x0000 if not applicable) |
| 2      | fault_code | uint16 | 2 B  | Fault code                                                                |
| 4      | fault_src  | uint8  | 1 B  | 0x00=GNSS, 0x01=Baro, 0x02=IMU, 0x03=Batt, 0xFF=System                    |
| 5      | severity   | uint8  | 1 B  | 0x00=Info, 0x01=Warning, 0x02=Error, 0x03=Critical                        |

---

## 7. Fragmentation Protocol

When a logical message exceeds 248 bytes of payload it is split into multiple fragment packets. Each fragment is a complete, independently framed packet with its own SYNC, SEQ_NUM, and CRC.

### 7.1 Fragmentation Rules

- The transmitter is responsible for splitting and sequencing fragments
- All fragments of a logical message carry the same upper-nibble type as the message
- The FRAG flag is set on all fragments of a multi-packet message
- The LAST flag (bit 2) is set only on the final fragment
- SEQ_NUM increments per fragment since each fragment is treated as an independent packet for sequencing
- When FRAG is set, the first 2 bytes of PAYLOAD form a fragment header; the remaining bytes carry the fragment data

### 7.2 Fragment Header

When FRAG = 1, the first 2 bytes of PAYLOAD are:

Byte 0: frag_index  uint8, 0-based index of this fragment (0 = first)
Byte 1: frag_count  uint8, total number of fragments in this message

This allows the receiver to detect missing middle fragments without relying on SEQ_NUM gaps.
### 7.3 Reassembly (Receiver End)

1. On receipt of a packet with FRAG=1 and frag_index=0, begin collecting fragments
2. Append each fragment's data in order of frag_index
3. On receipt of LAST=1, confirm frag_index == frag_count - 1, finalise reassembly, deliver payload
4. Reassembly timeout: if the last fragment is not received within 200 ms of the first, discard accumulated data and log FAULT_FRAG_TIMEOUT
5. Missing fragment: if frag_index is not the expected next value, discard the partial message and log FAULT_FRAG_MISSING

---

## 8. Integrity and Error Handling

### 8.1 Sync Detection

The receiver scans the incoming byte stream for the two-byte sequence 0xAA 0x55. On loss of sync or after a CRC failure the receiver discards bytes one at a time until the next sync sequence is found.

### 8.2 CRC Verification

The receiver computes CRC-16/CCITT over bytes 2 through (5+N) of each received packet. If the computed value does not match the CRC16 field in the packet:

- Discard the packet
- Log the event with the received SEQ_NUM if readable, and record a FAULT_CRC entry
- Resume byte-by-byte scan for the next sync sequence

### 8.3 Sequence Number Tracking

The receiver maintains a single global last_seq counter. On each valid packet, if SEQ_NUM is not equal to (last_seq + 1) mod 65536:

- Log the gap with the expected and received SEQ_NUM values
- Update last_seq to the received value and continue

### 8.4 Unknown Packet Type

If the upper nibble of TYPE is not a recognised value, the packet is discarded and the unknown TYPE byte value is logged.

### 8.5 Ghost Packets

Ghost packets are malformed or random byte sequences that happen to contain the sync word 0xAA 0x55. The receiver handles them as follows:

- After sync is found, a valid packet requires a recognised TYPE upper nibble, LENGTH <= 248, and a passing CRC check
- A frame that fails any of these checks is discarded and the receiver re-enters sync scan mode
- The probability of a random 16-byte sequence passing a CRC-16 check is approximately 1/65536, so ghost packets will almost always be caught at the CRC stage
- All ghost packet events must be logged

### 8.6 Unexpected End of Transmission

If the transmitter stops sending mid-packet, the receiver detects this via a byte-level read timeout (10 ms after the last received byte). On timeout, any partially accumulated frame is discarded, FAULT_EOT is logged, and the receiver re-enters sync scan mode. If a fragmented message was in progress, FAULT_FRAG_TIMEOUT is also logged.

---

## 9. Timing and Data Rates

Expected nominal transmit intervals. The receiver should flag a sensor as potentially faulted if no packet is received within 3x the nominal interval.

| Packet Type | Nominal Interval (ms) | Rate (Hz) |
| ----------- | --------------------- | --------- |
| TELEM_GNSS  | 1000                  | 1         |
| TELEM_BARO  | 100                   | 10        |
| TELEM_IMU   | 20                    | 50        |
| TELEM_BATT  | 1000                  | 1         |
| HEARTBEAT   | 1000                  | 1         |
| FAULT       | On event              | On event  |


---

## 10. Fault Conditions

### 10.1 Fault Code Table

| fault_code | Name                | Description                                            |
| ---------- | ------------------- | ------------------------------------------------------ |
| 0x0001     | FAULT_GNSS_NO_FIX   | No valid GNSS fix for longer than 5  seconds           |
| 0x0002     | FAULT_GNSS_TIMEOUT  | No GNSS data received for longer than 2000 ms          |
| 0x0010     | FAULT_BARO_RANGE    | Pressure or temperature outside sensor operating range |
| 0x0011     | FAULT_BARO_TIMEOUT  | No barometer data for longer than 300 ms               |
| 0x0020     | FAULT_IMU_TIMEOUT   | No IMU data for longer than 100 ms                     |
| 0x0030     | FAULT_BATT_LOW      | Battery percentage below low threshold (20 %)          |
| 0x0031     | FAULT_BATT_CRITICAL | Battery percentage below critical threshold (10 %)     |
| 0x0032     | FAULT_BATT_ERROR    | Battery status field is 0x01 (ERROR)                   |
| 0x00F0     | FAULT_CRC           | Received packet failed CRC check                       |
| 0x00F1     | FAULT_FRAG_TIMEOUT  | Fragment reassembly timed out (200 ms)                 |
| 0x00F2     | FAULT_FRAG_MISSING  | Fragment received out of sequence                      |
| 0x00F3     | FAULT_EOT           | Unexpected end of transmission (partial frame timeout) |
| 0xFF00     | FAULT_SYSTEM_INIT   | System failed to initialise a subsystem on boot        |
| 0xFFFF     | FAULT_UNKNOWN       | Unclassified fault                                     |

### 10.2 Fault Severity Definitions

| severity | Value | Transmitter behaviour |
|---|---|---|
| Info | 0x00 | Log only, continue normal operation |
| Warning | 0x01 | Log and transmit FAULT packet, continue |
| Error | 0x02 | Log and transmit FAULT packet, attempt recovery |
| Critical | 0x03 | Log and transmit FAULT packet, halt affected subsystem |

---



