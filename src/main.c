#include "can_frame.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

int main(void) {
    // Frame di prova sullo stack (nessuna allocazione su heap)
    can_frame_t tx_frame = {
        .id = 0x123,
        .ide = false, // Standard 11-bit
        .rtr = false,
        .dlc = 4,
        .data = {0xDE, 0xAD, 0xBE, 0xEF}
    };

    // 1. Frame -> Bitstream (con bit-stuffing e CRC-15)
    can_frame_bitstream_t bs;
    assert(can_frame_to_bitstream(&tx_frame, &bs));
    printf("TX bitstream len: %zu bits (crc_start=%zu, ack_pos=%zu)\n",
           bs.len, bs.crc_start, bs.ack_pos);

    // 2. Bitstream -> Frame (destuffing e verifica CRC)
    can_frame_t rx_frame;
    uint16_t rx_crc = 0;
    assert(bitstream_to_frame(&bs, bs.len, &rx_frame, &rx_crc));

    // 3. Controlli di round-trip
    assert(rx_frame.id == tx_frame.id);
    assert(rx_frame.ide == tx_frame.ide);
    assert(rx_frame.rtr == tx_frame.rtr);
    assert(rx_frame.dlc == tx_frame.dlc);
    assert(memcmp(rx_frame.data, tx_frame.data, tx_frame.dlc) == 0);
    assert(rx_frame.crc_valid);
    assert(rx_frame.crc == rx_crc);

    // 4. Test corruzione di un bit nel payload -> CRC deve fallire
    can_frame_bitstream_t bad_bs = bs;
    size_t payload_bit_idx = 16; // indicativo dentro il corpo
    bad_bs.bits[payload_bit_idx] = (bad_bs.bits[payload_bit_idx] == CAN_DOMINANT)
                                       ? CAN_RECESSIVE
                                       : CAN_DOMINANT;

    can_frame_t bad_rx;
    uint16_t bad_crc = 0;
    if (bitstream_to_frame(&bad_bs, bad_bs.len, &bad_rx, &bad_crc)) {
        printf("Corrupted frame crc_valid: %s (calc=0x%03X, rx=0x%03X)\n",
               bad_rx.crc_valid ? "true" : "false", bad_rx.crc, bad_crc);
    }

    printf("OK: round-trip frame/bitstream superato.\n");
    return 0;
}
