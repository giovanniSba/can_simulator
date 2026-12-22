#include "can_base_types.h"

can_seg_time_t* init_seg_time(
    uint8_t seg_sync, 
    uint8_t seg_prop,
    uint8_t seg_phase1,
    uint8_t seg_phase2
){
    can_seg_time_t *seg_time = (can_seg_time_t*) calloc(1, sizeof(can_seg_t));
    if(seg_time){
        return seg_time;
    }
    else{
        return NULL;
    }
}

void delete_seg_time(can_seg_time_t *seg_time){
    free(seg_time);
}