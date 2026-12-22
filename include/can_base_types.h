#ifndef CAN_BASE_TYPES_H
#define CAN_BASE_TYPES_H

#include <stdint.h>

// define the dominant and recessive state
typedef enum{
    CAN_DOMINANT = 0,
    CAN_RECESSIVE
} can_bit_t;

// need to simulate the 4 segment of CAN bus bit-time

typedef enum{ 
    SEG_SYNC = 0, 
    SEG_PROP,
    SEG_PHASE1,
    SEG_PHASE2
} can_seg_t;

// define how much TQ each segmente need
typedef struct{
    uint8_t seg_sync; // always 1
    uint8_t seg_prop;
    uint8_t seg_phase1; 
    uint8_t seg_phase2;
} can_seg_time_t;

#endif