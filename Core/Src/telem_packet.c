#include "telem_packet.h"
#include "crc16.h"
#include "main.h"
#include <string.h>
#include <stdint.h>

extern UART_HandleTypeDef huart2;

static uint16_t g_seq_num = 0;
uint8_t g_inject_corrupt_crc = 0;

void telem_send_packet(uint8_t type, const uint8_t *payload, uint8_t len)
{
    uint8_t buf[256];

    /*Sync bytes*/
    buf[0] = 0xAA;
    buf[1] = 0x55;

    /*Header*/
    buf[2] = type;
    buf[3] = (uint8_t)(g_seq_num & 0xFF);
    buf[4] = (uint8_t)((g_seq_num >> 8) & 0xFF);
    buf[5] = len;

    /*Payload*/
    memcpy(&buf[6], payload, len);

    /*CRC*/
    uint16_t crc = crc16_ccitt(&buf[2], 4 + len);
    buf[6 + len] = (uint8_t)(crc & 0xFF);
    buf[7 + len] = (uint8_t)((crc >> 8) & 0xFF);

    if (g_inject_corrupt_crc) {
        buf[7 + len] ^= 0x80;
        g_inject_corrupt_crc = 0;
    }

    /*Transmit*/
    HAL_UART_Transmit(&huart2, buf, 8 + len, HAL_MAX_DELAY);
    g_seq_num++;
}

void telem_send_fragmented(uint8_t type_upper, const uint8_t *data, uint16_t total_len)
{
    uint8_t frag_count = (uint8_t)((total_len + 245) / 246);
    uint16_t offset = 0;

    for (uint8_t i = 0; i< frag_count; i++)
    {
        uint8_t frag_payload[248];
        uint16_t remaining = total_len - offset;
        uint8_t chunk;
        if (remaining > 246) {
            chunk = 246;
        }  
        else {
            chunk = (uint8_t)remaining;
        }
        
        /*Fragment header*/
        frag_payload[0] = i;
        frag_payload[1] = frag_count;

        /*Fragment data*/
        memcpy(&frag_payload[2], &data[offset], chunk);

        /*Flags: FRAG always set, LAST flag on final fragment*/
        uint8_t flags = FLAG_FRAG;
        if (i == frag_count - 1) {
            flags |= FLAG_LAST;
        }

        /*Send fragment*/
        telem_send_packet(type_upper | flags, frag_payload, 2 + chunk);

        /*Update offset*/
        offset += chunk;
    }
}