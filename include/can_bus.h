#ifndef CAN_BUS_H
#define CAN_BUS_H

#include <stdint.h>
#include "can_base_types.h"
#include "can_node.h"
#include "node_container.h"

typedef struct{
    uint64_t tick; // each 'tick' is a bit time 
    can_bit_t state; // actual bus state
} can_bus_t;

// simulate wired-and
can_bit_t compute_bus_bit(can_bus_t *bus, node_container_t *container);

void bus_step(can_bus_t *bus, node_container_t *container, void (*node_tick)(can_node_t* node, can_bit_t rx_bit)); 

#endif