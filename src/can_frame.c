#include "can_frame.h"
#include "can_base_types.h"
#include <stddef.h>
#include <stdint.h>

static void push_bit(can_frame_bitstream_t *bitstream, can_bit_t bit){
    if(bitstream->len < CAN_MAX_BITS && bitstream != NULL){
        bitstream->bit[bitstream->len++] = bit;
    }
}

uint16_t compute_crc(const can_bit_t *bits, size_t len){
    uint16_t crc = 0;
    for (size_t i = 0; i < len; i++) {
        uint16_t nxt = (uint16_t)((bits[i] == CAN_RECESSIVE) ? 1u : 0u);
        uint16_t crc_nxt = nxt ^ (uint16_t)((crc >> 14) & 1u);
        crc = (uint16_t)((crc << 1) & 0x7FFFu);
        if (crc_nxt) {
            crc ^= 0x4599u;
        }
    }
    return crc;
}
