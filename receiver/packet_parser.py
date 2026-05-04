import struct
from crc16 import crc16_compute

SYNC1 = 0xAA
SYNC2 = 0x55

KNOWN_TYPES = {0x0, 0x1, 0x2, 0x3, 0x4, 0xF}

def read_exact(ser, n):
    buf = b""
    while len(buf) < n:
        chunk = ser.read(n-len(buf))
        if not chunk:
            raise TimeoutError("partial frame")
        buf += chunk
    return buf

def parse_packet(ser):
    b1 = ser.read(1)
    if not b1 or b1[0] != SYNC1:
        return None

    b2 = ser.read(1)
    if not b2 or b2[0] != SYNC2:
        return None

    try:
        header = read_exact(ser, 4)
    except TimeoutError:
        return {"error": "eot"}

    packet_type = header[0] 
    seq_num = struct.unpack_from("<H", header, 1)[0]
    length = header[3]
    upper = (packet_type >> 4) & 0xF
    flags = packet_type & 0x0F

    if upper not in KNOWN_TYPES:
        return {"error": "unknown_type", "payload_type": packet_type}

    if length > 248:
        return {"error": "bad_length", "length": length}

    try:
        payload = read_exact(ser, length)
        crc_bytes = read_exact(ser, 2)
    except TimeoutError:
        return {"error": "eot"}

    received_crc = struct.unpack("<H", crc_bytes)[0]
    computed_crc = crc16_compute(header + payload)

    if received_crc != computed_crc:
        return {"error": "crc_mismatch", "seq_num": seq_num, "received_crc": received_crc, "computed_crc": computed_crc}

    return {
        "type": packet_type,
        "upper": upper,
        "flags": flags,
        "seq_num": seq_num,
        "length": length,
        "payload": payload,
        "error": None,
    }