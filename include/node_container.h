#ifndef NODE_CONTAINER_H
#define NODE_CONTAINER_H
#define MAX_NODES 32

#include "can_node.h"
#include "stdint.h"
#include "can_node.h"
#include "stdio.h"

typedef struct{
    can_node_t* nodes[MAX_NODES];
    size_t node_counter;
} node_container_t;

node_container_t* init_node_container();

void delete_node_container(node_container_t *nodes);

void add_node(node_container_t *nodes, can_node_t *node);

can_node_t* get_node(const node_container_t *container, size_t index);

#endif