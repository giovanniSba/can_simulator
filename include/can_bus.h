#ifndef CAN_BUS_H
#define CAN_BUS_H

#include <stdint.h>
#include "can_base_types.h"
#include "can_node.h"
#include "node_container.h"

typedef struct{
    uint64_t tick; // each 'tick' is a time quant
    can_bit_t state; // actual bus state
} can_bus_t;

// simulate wired-and
can_bit_t compute_bus_bit(can_bus_t *bus, node_container_t *container);

// Purpose:
// 1. calculate global state
// 2. Notify every node for sync, sample and FSM updates 
// 3. Increment global tick
// call back function for nodes internal logic allows to decouple bus from nodes
void bus_step(can_bus_t *bus, node_container_t *container, void (*node_tick)(can_node_t* node, can_bit_t rx_bit)); 

#endif