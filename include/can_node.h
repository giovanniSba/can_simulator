#ifndef CAN_NODE_H
#define CAN_NODE_H
#include <stdbool.h>
#include <stdint.h>
#include "can_base_types.h"

typedef enum{
    ACTIVE,
    PASSIVE,
    BUS_OFF
} error_state_t;

typedef struct{
    const char *name; // unique name
    can_bit_t tx_bit; // bit that the node wants to transmit
    
    // errors counter and state for FSM
    uint16_t tec;
    uint16_t rec;
    error_state_t error_state; 

    // to force dominant bit
    bool enable_bit_override; // if true force tx_override_bit
    can_bit_t tx_override_bit;   



    
    


} can_node_t;

#endif