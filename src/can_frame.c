#include "can_frame.h"
#include "can_base_types.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

static void push_bit(can_frame_bitstream_t *bitstream, can_bit_t bit){
    if(bitstream->len < CAN_MAX_BITS && bitstream != NULL){
        bitstream->bits[bitstream->len++] = bit;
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

// append an integer field with bit stuffing
static void append_field(can_frame_bitstream_t *bs,
                         uint32_t value,
                         int width,
                         int *run_len,
                         can_bit_t *last_bit) {
    for (int i = width - 1; i >= 0; i--) {
        uint32_t raw = (value >> i) & 1u; // extract each bit
        can_bit_t bit = raw ? CAN_RECESSIVE : CAN_DOMINANT; // convert the bit to can_bit_t

        push_bit(bs, bit);

        // stuffing
        if (bit == *last_bit) {
            (*run_len)++;

            if (*run_len == 5) { // 5 consecutive equal bits
                can_bit_t stuffed = (bit == CAN_DOMINANT) ? CAN_RECESSIVE : CAN_DOMINANT;
                push_bit(bs, stuffed);
                *last_bit = stuffed;
                *run_len = 1;
            }
        } else {
            *last_bit = bit;
            *run_len = 1;
        }
    }
}

bool can_frame_to_bitstream(const can_frame_t *frame,
                            can_frame_bitstream_t *out) {
    if (!frame || !out || frame->dlc > 8) {
        return false;
    }

    memset(out, 0, sizeof(*out));

    can_frame_bitstream_t unstuffed = {0};
    int run_len = 1;
    can_bit_t last_bit = CAN_DOMINANT;

    // SoF
    push_bit(out, CAN_DOMINANT);
    push_bit(&unstuffed, CAN_DOMINANT);

    // arbitration and control fields
    append_field(out, frame->id & 0x7FFu, 11, &run_len, &last_bit);
    append_field(out, frame->rtr ? 1u : 0u, 1, &run_len, &last_bit);
    append_field(out, frame->ide ? 0u : 1u, 1, &run_len, &last_bit);
    append_field(out, 0u, 1, &run_len, &last_bit); // r0  = 0 (reserved)
    append_field(out, frame->dlc, 4, &run_len, &last_bit);

    // data field
    for (uint8_t i = 0; i < frame->dlc; i++) {
        append_field(out, frame->data[i], 8, &run_len, &last_bit);
    }

    // CRC
    for (size_t i = 0; i < out->len; i++) {
        push_bit(&unstuffed, out->bits[i]);
    }
    uint16_t crc = compute_crc(unstuffed.bits, unstuffed.len);
    out->crc_start = out->len;
    append_field(out, crc, 15, &run_len, &last_bit);

    // fixed fields in TX
    push_bit(out, CAN_RECESSIVE); // CRC del

    out->ack_pos = out->len;
    push_bit(out, CAN_RECESSIVE); // ACK slot
    push_bit(out, CAN_RECESSIVE); // ACK del

    // EoF (7 bit)
    for (int i = 0; i < 7; i++) {
        push_bit(out, CAN_RECESSIVE);
    }

    return true;
}
