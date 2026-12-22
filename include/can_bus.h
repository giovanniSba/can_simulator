#ifndef CAN_BUS_H
#define CAN_BUS_H

#include <stdint.h>
#include "can_base_types.h"

typedef struct{
    uint8_t tick; // each 'tick' is a time quant
    can_bit_t state; // actual bus state
} can_bus_t;

// Purpose:
// 1. calculate global state
// 2. Notify every node for sync, sample and FSM updates 
// 3. Increment global tick
void bus_step(can_bus_t *bus); 

#endif