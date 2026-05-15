# CubeSat Telemetry Validation System

STM32-based telemetry validation system developed for the Perth Aerospace Student Team (PAST). The system simulates CubeSat sensor data, transmits structured telemetry packets over UART, and includes a deterministic fault injection engine to test ground-station receiver behaviour under fault conditions.

## Hardware

- STM32 Nucleo-L432KC
- USART2 @ 115200 baud

## Repository Structure

```
Core/
  Inc/        Firmware header files
  Src/        Firmware source files
Drivers/      STM32 HAL library
Startup/      Startup assembly
receiver/     Python ground-station receiver
```

## Firmware

The firmware simulates six sensor types — GNSS, barometer, IMU, battery, heartbeat, and fault — and transmits them as framed packets defined by the ICD. A fault injection engine activates scenarios on a fixed schedule to stress-test the receiver:

- Sensor timeouts (GNSS, baro, IMU)
- Out-of-range sensor values (baro pressure, battery percentage)
- Battery status errors
- CRC corruption
- Unexpected end of transmission

Build and flash firmware using STM32CubeIDE.

## Ground-Station Receiver

A Python receiver that parses the UART byte stream, validates CRC, decodes all payload types, detects sequence gaps, and logs faults.

```bash
cd receiver
pip install -r requirements.txt
python3 receiver.py --port /dev/cu.usbmodem1103
```

The `--port` argument varies by system. On macOS, run `ls /dev/cu.*` to find the device.

## Packet Format

Defined in `Telemetry Validation - ICD.md`.

```
[0xAA][0x55][TYPE][SEQ_L][SEQ_H][LEN][PAYLOAD...][CRC_L][CRC_H]
```

CRC-16/CCITT over header and payload.
