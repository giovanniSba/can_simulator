#include "can_node.h"

can_node_t* init_can_node( const char *name){
    can_node_t *node = (can_node_t*)calloc(1, sizeof(can_node_t));

    if(!node){
        return NULL;
    }
    
    node->name = name;
    node->tx_bit = CAN_RECESSIVE;
    node->error_state = ERROR_ACTIVE;
    node->state = NODE_IDLE;
    node->enable_bit_override = false;
    node->prev_bus = CAN_RECESSIVE;
    
    // // time quant bit duration (REMOVED)
    // node->sjw = sjw;
    // node->bit_tq = seg_cfg->seg_sync + seg_cfg->seg_prop + seg_cfg->seg_phase1 + seg_cfg->seg_phase2;
    // // sample time quant (between seg_phase1 e seg_phase2)
    // node->sample_tq = seg_cfg->seg_sync + seg_cfg->seg_prop + seg_cfg->seg_phase1;
    // node->seg_cfg = seg_cfg;

    // // set phase_eff to cfg params
    // node->phase1_eff = seg_cfg->seg_phase1;
    // node->phase2_eff = seg_cfg->seg_phase2;

    return node;
}

void delete_can_node(can_node_t *node){
    // free(node->seg_cfg);
    free(node);
}

can_bit_t node_effective_tx(const can_node_t *node){
    can_bit_t result = CAN_RECESSIVE;

    if(node->error_state == ERROR_BUS_OFF){
        result = CAN_RECESSIVE;
    }
    else if(node->enable_bit_override){
        result = node->tx_override_bit;
    }
    else{
        switch (node->state)
        {
        case NODE_TX:
        case NODE_ERROR_FLAG:
            result = node->tx_bit;
            break;
        default:
            result = CAN_RECESSIVE;
            break;
        }
    }

    return result;
}


void on_node_tick(can_node_t* node, can_bit_t rx_bit){
    // check if the signal move from REC to DOM
    bool is_dom = (node->prev_bus == CAN_RECESSIVE && rx_bit == CAN_DOMINANT);
    node->prev_bus = rx_bit;
}


// identify che actual segment based on seg duration and pos_in_bit
// static inline can_seg_t node_current_seg(const can_node_t *node){
//     const can_seg_time_t *cfg = node->seg_cfg;
//     uint8_t sync_end = cfg->seg_sync;
//     uint8_t prop_end = sync_end + cfg->seg_prop;
//     uint8_t phase1_end = prop_end + cfg->seg_phase1; // sample time

//     can_seg_t actual_seg = SEG_SYNC;
//     if(node->pos_in_bit < sync_end) actual_seg = SEG_SYNC;
//     else if(node->pos_in_bit < prop_end) actual_seg = SEG_PROP;
//     else if(node->pos_in_bit < phase1_end) actual_seg = SEG_PHASE1;
//     else actual_seg = SEG_PHASE2;
    
//     return actual_seg;
// }

// static inline reset_seg_time_to_cfg(can_node_t *node){
//     const can_seg_time_t *cfg = node->seg_cfg;

//     node->pos_in_bit = 0;
//     node->phase1_eff = cfg->seg_phase1;
//     node->phase2_eff = cfg->seg_phase2;
// }
// (REMOVED)
// void on_node_tick(can_node_t* node, can_bit_t rx_bit){
//     const can_seg_time_t *cfg = node->seg_cfg;
//     // check if the signal move from REC to DOM
//     bool is_dom = (node->prev_bus == CAN_RECESSIVE && rx_bit == CAN_DOMINANT);
//     node->prev_bus = rx_bit;
    
//     if(is_dom){
//         // hard sync
//         if(node->state == NODE_IDLE){
//             // received a SoF, perform an hard sync
//             reset_seg_time_to_cfg(node); //reset params
//             node->state = NODE_RX;
//             node->resync_done = false;
//         }
//         else if(node->state == NODE_TX){
//             // received a SoF while trying to trasmit
//             reset_seg_time_to_cfg(node);
//             node->resync_done = false;
//         }

//         // resync
//         if(
//             (node->state == NODE_RX || node->state == NODE_TX) && 
//             !node->resync_done
//         ){
//             // check if the REC->DOM change happened before or after the sample point

//             node->resync_done = true;
//         }
//     }
// }

