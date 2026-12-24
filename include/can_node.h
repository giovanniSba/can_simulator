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

// struct to identify the action that the node is trying to perform
typedef enum{
    NODE_IDLE,
    NODE_RX, // Receiving a frame
    NODE_TX, // Transmitting a frame
    NODE_ERROR_FLAG, // Error flag
    NODE_ERROR_DELIM, // Error delimiter
    NODE_IFS, // Intermission
    NODE_SUSPEND // Suspend trasmission

} node_state_t;

typedef struct{
    const char *name; // unique name
    can_bit_t tx_bit; // bit that the node wants to transmit
    bool transmitting;  // true if the node is trasmitting

    // node actions FSM
    node_state_t state;
    bool resync_done; // only one resync for bit time
    
    // errors counter and state for error FSM
    uint16_t tec;
    uint16_t rec;
    error_state_t error_state; 


    // to force dominant bit
    bool enable_bit_override; // if true force tx_override_bit
    can_bit_t tx_override_bit;   

    // bit-timing and sync
    can_bit_t prev_bus; 
    uint8_t pos_in_bit; // TQ counter 
    uint8_t sample_tq;  // bit TQ length
    uint8_t bit_tq;  // TQ when the sampling happens
    uint8_t sjw;  // max fixing for resync 
    can_seg_time_t *seg_cfg;  // segments duration in TQ  
    uint8_t phase1_eff;  // real duration phase1
    uint8_t phase2_eff;  // real duration phase2

} can_node_t;

can_node_t* init_can_node(
    const char *name, 
    uint8_t sjw,
    can_seg_time_t *seg_cfg
);

void delete_can_node(can_node_t *node);

// return the actual bit that the node trasmit based on error state and override
can_bit_t node_effective_tx(const can_node_t *node);

// function called on tick
void on_node_tick(can_node_t* node, can_bit_t rx_bit);


#endif