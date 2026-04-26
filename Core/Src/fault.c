#include "fault.h"
#include "telem_packet.h"

extern uint16_t g_error_count;

void fault_emit(uint16_t fault_seq, uint16_t fault_code, uint8_t fault_src, uint8_t severity) {
    uint8_t payload[6];

    payload[0] = (uint8_t)(fault_seq & 0xFF);
    payload[1] = (uint8_t)((fault_seq >> 8) & 0xFF);
    payload[2] = (uint8_t)(fault_code & 0xFF);
    payload[3] = (uint8_t)((fault_code >> 8) & 0xFF);
    payload[4] = fault_src;
    payload[5] = severity;

    telem_send_packet(0xF0, payload, 6);
    g_error_count++;
}