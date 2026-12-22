#include <stdio.h>
#include <inttypes.h>

#include "can_base_types.h"
#include "can_node.h"
#include "node_container.h"
#include "can_bus.h"

static const char *bit_str(can_bit_t b) {
    return (b == CAN_DOMINANT) ? "DOM(0)" : "REC(1)";
}

static void on_node_tick(can_node_t *node, can_bit_t rx_bit) {
    printf("  %-6s tx=%s  rx=%s  tq=%u/%u\n",
           node->name,
           bit_str(node_effective_tx(node)),
           bit_str(rx_bit),
           node->pos_in_bit,
           node->bit_tq);

    node->prev_bus = rx_bit;
    node->pos_in_bit = (node->pos_in_bit + 1) % node->bit_tq;
}

int main(void) {
    node_container_t *container = init_node_container();
    can_bus_t bus = { .tick = 0, .state = CAN_RECESSIVE };

    can_node_t *ecu = init_can_node("ECU", 1, init_seg_time(1, 1, 2, 2));
    can_node_t *abs = init_can_node("ABS", 1, init_seg_time(1, 1, 2, 2));
    can_node_t *sns = init_can_node("SNS", 1, init_seg_time(1, 1, 2, 2));

    ecu->tx_bit = CAN_RECESSIVE;
    abs->tx_bit = CAN_RECESSIVE;
    sns->tx_bit = CAN_RECESSIVE;

    add_node(container, ecu);
    add_node(container, abs);
    add_node(container, sns);

    printf("Tick %" PRIu64 " (tutti RECESSIVE)\n", bus.tick);
    bus_step(&bus, container, on_node_tick);

    ecu->tx_bit = CAN_DOMINANT;
    printf("\nTick %" PRIu64 " (ECU trasmette DOMINANT)\n", bus.tick);
    bus_step(&bus, container, on_node_tick);

    ecu->tx_bit = CAN_RECESSIVE;
    abs->enable_bit_override = true;
    abs->tx_override_bit = CAN_DOMINANT;
    printf("\nTick %" PRIu64 " (ABS forza override DOMINANT)\n", bus.tick);
    bus_step(&bus, container, on_node_tick);

    abs->error_state = BUS_OFF;
    printf("\nTick %" PRIu64 " (ABS va in BUS_OFF)\n", bus.tick);
    bus_step(&bus, container, on_node_tick);

    delete_node_container(container);
    return 0;
}
