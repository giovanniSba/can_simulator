#include "can_node.h"

can_node_t* init_can_node(
    const char *name, 
    uint8_t sjw,
    can_seg_time_t *seg_cfg
){
    if(!seg_cfg)
        return NULL;
    
    can_node_t *node = (can_node_t*)calloc(1, sizeof(can_node_t));

    if(!node){
        return NULL;
    }
    
    node->name = name;
    node->tx_bit = CAN_RECESSIVE;
    node->sjw = sjw;
    node->error_state = ACTIVE;
    node->enable_bit_override = false;
    node->prev_bus = CAN_RECESSIVE;
    
    // time quant bit duration
    node->bit_tq = seg_cfg->seg_sync + seg_cfg->seg_prop + seg_cfg->seg_phase1 + seg_cfg->seg_phase2;
    // sample time quant (between seg_phase1 e seg_phase2)
    node->sample_tq = seg_cfg->seg_sync + seg_cfg->seg_prop + seg_cfg->seg_phase1;
    node->seg_cfg = seg_cfg;

    return node;
}

void delete_can_node(can_node_t *node){
    free(node->seg_cfg);
    free(node);
}

can_bit_t node_effective_tx(const can_node_t *node){
    if(node->error_state == BUS_OFF){
        return CAN_RECESSIVE;
    }
    if(node->enable_bit_override){
        return node->tx_override_bit;
    }

    return node->tx_bit;
}

