import struct

def decode_gnss(payload):
    time, lat, lon, alt = struct.unpack("<ffff", payload)
    return {"time": time, "lat": lat, "lon": lon, "alt": alt}

def decode_baro(payload):
    pressure_pa, temp_c = struct.unpack("<Ih", payload)
    return {"pressure_pa": pressure_pa, "temp_c": temp_c}

def decode_imu(payload):
    ax, ay, az, gx, gy, gz, mx, my, mz = struct.unpack("<9h", payload)
    return {"ax": ax, "ay": ay, "az": az, "gx": gx, "gy": gy, "gz": gz, "mx": mx, "my": my, "mz": mz}

def decode_batt(payload):
    time_hhmm, pct, status = struct.unpack("<hHB", payload)
    return {"time_hhmm": time_hhmm, "pct": pct, "status": status}

def decode_heartbeat(payload):
    uptime, tx_count, error_count = struct.unpack("<IHH", payload)
    return {"uptime": uptime, "tx_count": tx_count, "error_count": error_count}

def decode_fault(payload):
    fault_seq, fault_code, fault_src, severity = struct.unpack("<HHBB", payload)
    return {"fault_seq": fault_seq, "fault_code": fault_code, "fault_src": fault_src, "severity": severity}