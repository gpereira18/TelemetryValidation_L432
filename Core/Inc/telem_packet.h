#ifndef TELEM_PACKET_H
#define TELEM_PACKET_H

#include <stdint.h>

#define FLAG_FRAG 0x08
#define FLAG_LAST 0x04

void telem_send_packet(uint8_t type, const uint8_t *payload, uint8_t len);
void telem_send_fragmented(uint8_t type_upper, const uint8_t *data, uint16_t total_len);

extern uint8_t g_inject_corrupt_crc;

#endif
