#include "can_base_types.h"

// can_seg_time_t* init_seg_time(
//     uint8_t seg_sync, 
//     uint8_t seg_prop,
//     uint8_t seg_phase1,
//     uint8_t seg_phase2
// ){
//     can_seg_time_t *seg_time = (can_seg_time_t*) calloc(1, sizeof(can_seg_time_t));
//     if(seg_time){
//         seg_time->seg_sync = seg_sync;
//         seg_time->seg_prop = seg_prop;
//         seg_time->seg_phase1 = seg_phase1;
//         seg_time->seg_phase2 = seg_phase2;
//         return seg_time;
//     }
//     else{
//         return NULL;
//     }
// }

// void delete_seg_time(can_seg_time_t *seg_time){
//     free(seg_time);
// }