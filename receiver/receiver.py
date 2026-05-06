import argparse
import serial

from packet_parser import parse_packet
from payload_decoder import decode_gnss, decode_baro, decode_imu, decode_batt, decode_heartbeat, decode_fault
from fragment_assembler import FragmentAssembler
from fault_logger import log_telemetry, log_fault, log_crc_error, log_eot, log_unknown_type, log_bad_length, log_seq_gap
FLAG_FRAG = 0x08

DECODERS = {
    0x0: decode_gnss,
    0x1: decode_baro,
    0x2: decode_imu,
    0x3: decode_batt,
    0x4: decode_heartbeat,
    0xF: decode_fault,
}

def handle_packet(type_upper, seq_num, payload):
    decoder = DECODERS.get(type_upper)
    if decoder is None:
        return
    fields = decoder(payload)
    if type_upper == 0xF:
        log_fault(fields["fault_seq"], fields["fault_code"], fields["fault_src"], fields["severity"])
    else:
        log_telemetry(type_upper, seq_num, fields)

def main():
    parser = argparse.ArgumentParser(description="STM32 telemetry receiver")
    parser.add_argument("--port", required=True, help="Serial port (e.g. /dev/cu.usbmodem1103)")
    parser.add_argument("--baud", type=int, default=115200)
    args = parser.parse_args()

    ser = serial.Serial(args.port, args.baud, timeout=0.010)
    print(f"Receiver listening on {args.port} at {args.baud} baud")

    assembler = FragmentAssembler()
    last_seq = None

    while True:
        packet = parse_packet(ser)
        assembler.check_timeout()

        if packet is None:
            continue

        error = packet.get("error")
        if error == "eot":
            log_eot()
            continue

        if error == "crc_fail":
            log_crc_error(packet["seq_num"])
            continue

        if error == "unknown_type":
            log_unknown_type(packet["type_byte"])
            continue
        if error == "bad_length":
            log_bad_length(packet["length"])
            continue
        seq_num = packet["seq_num"]
        if last_seq is not None:
            expected = (last_seq + 1) & 0xFFFF
            if seq_num != expected:
                log_seq_gap(expected, seq_num)
        last_seq = seq_num

        if packet["flags"] & FLAG_FRAG:
            result = assembler.feed(packet["upper"], packet["flags"], packet["payload"])
            if result is not None:
                type_upper, full_payload = result
                handle_packet(type_upper, seq_num, full_payload)
        else:
            handle_packet(packet["upper"], seq_num, packet["payload"])

if __name__ == "__main__":
    main()

