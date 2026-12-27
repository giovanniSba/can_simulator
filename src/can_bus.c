#include "can_bus.h"

can_bit_t compute_bus_bit(can_bus_t *bus, node_container_t *container){
    if(!container){
        return CAN_RECESSIVE;
    }

    // see every node
    for(size_t i = 0; i < container->node_counter; i++){
        if(node_effective_tx(get_node(container, i)) == CAN_DOMINANT){
            // Dominant bit found
            return CAN_DOMINANT;
        }
    }

    return CAN_RECESSIVE;
}


void bus_step(can_bus_t *bus, node_container_t *container, void (*node_tick)(can_node_t* node, can_bit_t rx_bit)){
    if(!bus || !container){
        return;
    }

    // compute bus state
    bus->state = compute_bus_bit(bus, container);

    // notify to every node
    if(node_tick){
        for(size_t i = 0; i < container->node_counter; i++){
            node_tick(get_node(container, i), bus->state);
        }
    }

    bus->tick++;
}
