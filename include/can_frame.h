#ifndef CAN_FRAME_H
#define CAN_FRAME_H

/*
 * Frame structure:
 * |SoF:1|ID:11|RTR:1|IDE:1|R:1|DLC:4|DATA:64|CRC:15|DEL:1|ACK:1|DEL:1|EOF:7|
 */

#include "can_base_types.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define CAN_MAX_BITS 256

typedef enum{
    CAN_FRAME_STANDARD = 0,
    CAN_FRAME_EXTENDED
} can_frame_type_t;

// frame logic representation
typedef struct{
    uint32_t id; // frame ID
    bool rtr;   // Remote Trasmission Request: tells if the node is carrying data or requesting to another node
    can_frame_type_t ide;
    // RB0 is a reserved bit, not needed here
    uint8_t dlc; // Data Length Code
    uint8_t data[8]; // Data length capped to 64 bit
    uint16_t crc;
    bool crc_valid;
} can_frame_t;

// actual frame in the bus
typedef struct{
    can_bit_t bits[CAN_MAX_BITS];
    size_t len;
    size_t crc_start;
    size_t ack_pos;
} can_frame_bitstream_t;

// calculate frame crc
uint16_t compute_crc(const can_bit_t *bits, size_t len);

// convert a frame struct to a bitstream format
bool can_frame_to_bitstream(const can_frame_t *in, can_frame_bitstream_t *out);

// convert bitstream to a frame
bool bitstream_to_frame(
    const can_frame_bitstream_t *in,
    size_t in_len,
    can_frame_t *out,
    uint16_t* out_rx_crc // to check it with the one calculated
);

#endif
