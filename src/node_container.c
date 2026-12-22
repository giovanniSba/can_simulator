#include "node_container.h"

node_container_t* init_node_container(){
    node_container_t *container = (node_container_t*)calloc(1, sizeof(node_container_t));
    if(container){
        return container;
    }
    else{
        return NULL;
    }
}

void delete_node_container(node_container_t *container){
    if(!container){
        return;
    }

    // delete every node first
    for(size_t i = 0; i < container->node_counter; i++){
        delete_can_node(container->nodes[i]);
    }

    free(container);
}

void add_node(node_container_t *container, can_node_t *node){
    if(!container || !node){
        return;
    }

    if(container->node_counter >= MAX_NODES){
        printf("ERROR: CAN nodes limit reached\n");
        return;
    }

    container->nodes[container->node_counter++] = node;
}

can_node_t* get_node(const node_container_t *container, size_t index){
    if(!container){
        return NULL;
    }

    if(index >= container->node_counter){
        printf("ERROR: index out of bounds\n");
        return NULL;
    }

    return container->nodes[index];
}