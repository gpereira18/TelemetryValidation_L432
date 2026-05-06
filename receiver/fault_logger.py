import time

START_TIME = time.monotonic()

FAULT_CODES = {
    0x0001: "FAULT_GNSS_NO_FIX",
    0x0002: "FAULT_GNSS_TIMEOUT",
    0x0010: "FAULT_BARO_RANGE",
    0x0011: "FAULT_BARO_TIMEOUT",
    0x0020: "FAULT_IMU_TIMEOUT",
    0x0030: "FAULT_BATT_LOW",
    0x0031: "FAULT_BATT_CRITICAL",
    0x0032: "FAULT_BATT_ERROR",
    0x00F0: "FAULT_CRC",
    0x00F1: "FAULT_FRAG_TIMEOUT",
    0x00F2: "FAULT_FRAG_MISSING",
    0x00F3: "FAULT_EOT",
    0xFF00: "FAULT_SYSTEM_INIT",
    0xFFFF: "FAULT_UNKNOWN",
}

FAULT_SOURCES = {
    0x00: "GNSS",
    0x01: "Baro",
    0x02: "IMU",
    0x03: "Batt",
    0xFF: "System",
}

SEVERITIES = {
    0x00: "Info",
    0x01: "Warning",
    0x02: "Error",
    0x03: "Critical",
}

PACKET_NAMES = {
    0x0: "TELEM_GNSS",
    0x1: "TELEM_BARO",
    0x2: "TELEM_IMU",
    0x3: "TELEM_BATT",
    0x4: "HEARTBEAT",
    0xF: "FAULT",
}

def _timestamp():
    elapsed = time.monotonic() - START_TIME
    return f"t={elapsed:.3f}s"

def log_fault(fault_seq, fault_code, fault_src, severity):
    name = FAULT_CODES.get(fault_code, f"Unknown(0x{fault_code:04X})")
    src = FAULT_SOURCES.get(fault_src, f"Unknown(0x{fault_src:02X}")
    sev = SEVERITIES.get(severity, f"Unknown(0x{severity:02X})")
    print(f"[{_timestamp()}] [FAULT  ] {name} seq={fault_seq} src={src} severity={sev}")

def log_telemetry(type_upper, seq_num, fields):
    name = PACKET_NAMES.get(type_upper, f"0x{type_upper:X}")
    print(f"[{_timestamp()}] [{name:10s}] seq={seq_num} {fields}")

def log_crc_error(seq_num):
    print(f"[{_timestamp()}] [CRC  ] FAULT_CRC seq={seq_num}")

def log_eot():
    print(f"[{_timestamp()}] [EOT  ] FAULT_EOT partial frame timeout")

def log_unknown_type(type_byte):
    print(f"[{_timestamp()}] [GHOST  ] unknown type byte 0x{type_byte:02X}")

def log_bad_length(length):
    print(f"[{_timestamp()}] [GHOST  ] invalid length {length}")

def log_seq_gap(expected, received):
    print(f"[{_timestamp()}] [GHOST  ] sequence gap {expected} -> {received}")

def log_frag_timeout():
    print(f"[{_timestamp()}] [FRAG   ] FAULT_FRAG_TIMEOUT frame timeout")
    
def log_frag_missing():
    print(f"[{_timestamp()}] [FRAG   ] FAULT_FRAG_MISSING missing fragment")
     
    
    