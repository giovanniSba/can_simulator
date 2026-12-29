#include "can_frame.h"
#include "can_base_types.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

static void push_bit(can_frame_bitstream_t *bitstream, can_bit_t bit) {
    // controlla prima il puntatore per evitare UB, poi il limite del buffer
    if (!bitstream || bitstream->len >= CAN_MAX_BITS) {
        return;
    }
    bitstream->bits[bitstream->len++] = bit;
}

uint16_t compute_crc(const can_bit_t *bits, size_t len) {
    uint16_t crc = 0;
    for (size_t i = 0; i < len; i++) {
        uint16_t nxt = (bits[i] == CAN_RECESSIVE) ? 1u : 0u;
        uint16_t crc_nxt = nxt ^ (uint16_t)((crc >> 14) & 1u);
        crc = (uint16_t)((crc << 1) & 0x7FFFu);
        if (crc_nxt) {
            crc ^= 0x4599u;
        }
    }
    return crc;
}

// append an integer field with bit stuffing (e salva i bit non stuffati per il CRC)
static void append_field(can_frame_bitstream_t *bs,
                         can_frame_bitstream_t *raw_crc_buf,
                         uint32_t value,
                         int width,
                         int *run_len,
                         can_bit_t *last_bit) {
    for (int i = width - 1; i >= 0; i--) {
        uint32_t raw = (value >> i) & 1u; // extract each bit
        can_bit_t bit = raw ? CAN_RECESSIVE : CAN_DOMINANT; // convert the bit to can_bit_t

        push_bit(raw_crc_buf, bit); // CRC calcolato sui bit senza stuff bit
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

    can_frame_bitstream_t crc_buf = {0}; // buffer d'appoggio non stuffato per il CRC
    int run_len = 1;
    can_bit_t last_bit = CAN_DOMINANT;

    // SoF
    push_bit(out, CAN_DOMINANT);
    push_bit(&crc_buf, CAN_DOMINANT);

    // arbitration and control fields (IDE: 0 = standard, 1 = extended)
    append_field(out, &crc_buf, frame->id & 0x7FFu, 11, &run_len, &last_bit);
    append_field(out, &crc_buf, frame->rtr ? 1u : 0u, 1, &run_len, &last_bit);
    append_field(out, &crc_buf, frame->ide ? 1u : 0u, 1, &run_len, &last_bit);
    append_field(out, &crc_buf, 0u, 1, &run_len, &last_bit); // r0 = 0 (reserved)
    append_field(out, &crc_buf, frame->dlc, 4, &run_len, &last_bit);

    // data field
    for (uint8_t i = 0; i < frame->dlc; i++) {
        append_field(out, &crc_buf, frame->data[i], 8, &run_len, &last_bit);
    }

    // CRC (calcolato sui bit puliti, poi appeso con stuffing)
    uint16_t crc = compute_crc(crc_buf.bits, crc_buf.len);
    out->crc_start = out->len;
    append_field(out, &crc_buf, crc, 15, &run_len, &last_bit);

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

/*
 * Bitstream -> Frame
 */

// remove the stuffing to get the original bit stream
static size_t destuff_bits(const can_bit_t *in, size_t len, can_bit_t *out) {
    if (!in || !out || len == 0) { // evita UB su in[0]
        return 0;
    }

    size_t out_len = 0;
    int count = 1; // count consecutive equal bits
    can_bit_t last = in[0];

    // first bit
    out[out_len++] = in[0];

    for (size_t i = 1; i < len; i++) {
        can_bit_t b = in[i];

        if (count == 5) {
            // stuff detected, skip bit
            count = 1;
            last = b;
            continue;
        }

        out[out_len++] = b;

        if (b == last) {
            count++;
        } else {
            last = b;
            count = 1;
        }
    }
    return out_len;
}

// convert bits to an uint32_t
static uint32_t read_bits(const can_bit_t *bits, size_t *pos, int width) {
    uint32_t val = 0;
    for (int i = 0; i < width; i++) {
        // insert bits one by one in the val
        val <<= 1;
        if (bits[(*pos)++] == CAN_RECESSIVE) {
            val |= 1u;
        }
    }
    return val;
}

bool bitstream_to_frame(
    const can_frame_bitstream_t *in,
    size_t in_len,
    can_frame_t *out,
    uint16_t *out_rx_crc
) {
    // frame min len = 44 (e limite massimo del buffer locale)
    if (!in || !out || in_len < 44 || in_len > CAN_MAX_BITS) {
        return false;
    }

    can_bit_t cleaned_bits[CAN_MAX_BITS];

    // stuffing: stuffing isn't applied to the fixed tail (CRC DEL + ACK + ACK DEL + EOF = 10 bit)
    size_t tail_start = in_len - 10;
    size_t body_len = destuff_bits(in->bits, tail_start, cleaned_bits);
    for (size_t i = tail_start; i < in_len && body_len < CAN_MAX_BITS; i++) {
        cleaned_bits[body_len++] = in->bits[i];
    }

    memset(out, 0, sizeof(*out)); // clean the out field
    size_t pos = 0;

    // SoF + arbitration + control
    pos++; // SoF
    out->id = read_bits(cleaned_bits, &pos, 11);
    out->rtr = read_bits(cleaned_bits, &pos, 1) != 0;
    out->ide = read_bits(cleaned_bits, &pos, 1) != 0;
    pos++; // r0
    out->dlc = (uint8_t)read_bits(cleaned_bits, &pos, 4);

    // check DLC and to have enough bits for payload + CRC
    // in CAN 2.0 dlc can't be > 8
    if (out->dlc > 8 || pos + (size_t)out->dlc * 8 + 15 > body_len) {
        return false;
    }

    // read data
    for (uint8_t i = 0; i < out->dlc; i++) {
        out->data[i] = (uint8_t)read_bits(cleaned_bits, &pos, 8);
    }

    // calculate CRC on [SoF:Data] and check with the read one
    size_t crc_data_len = pos;
    uint16_t calc_crc = compute_crc(cleaned_bits, crc_data_len);
    uint16_t rx_crc = (uint16_t)read_bits(cleaned_bits, &pos, 15);

    // In bitstream_to_frame, dopo calc_crc e rx_crc:
    if (calc_crc != rx_crc) {
        printf("CRC mismatch: body_len=%zu pos=%zu calc=0x%04X rx=0x%04X\n",
               body_len, pos, calc_crc, rx_crc);
    }

    out->crc = calc_crc;
    out->crc_valid = (calc_crc == rx_crc);
    if (out_rx_crc) {
        *out_rx_crc = rx_crc;
    }

    return true;
}
