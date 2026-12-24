#ifndef CAN_BASE_TYPES_H
#define CAN_BASE_TYPES_H

#include <stdint.h>
#include <stdlib.h>

// define the dominant and recessive state
typedef enum{
    CAN_DOMINANT = 0,
    CAN_RECESSIVE
} can_bit_t;

// need to simulate the 4 segment of CAN bus bit-time

// typedef enum{ 
//     SEG_SYNC = 0, 
//     SEG_PROP,  // delay of the signal on the cable and through the transceivers
//     SEG_PHASE1,  // can be lengthened to resync 
//     SEG_PHASE2  // can be shortened to resync 
// } can_seg_t;

// define how much TQ each segmente need
// typedef struct{
//     uint8_t seg_sync; // always 1
//     uint8_t seg_prop;
//     uint8_t seg_phase1; 
//     uint8_t seg_phase2;
// } can_seg_time_t;


// can_seg_time_t* init_seg_time(
//     uint8_t seg_sync, 
//     uint8_t seg_prop,
//     uint8_t seg_phase1,
//     uint8_t seg_phase2
// );

// void delete_seg_time(can_seg_time_t *seg_time);

#endif