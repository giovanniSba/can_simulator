#include <stdio.h>
#include <inttypes.h>

#include "can_base_types.h"
#include "can_node.h"
#include "node_container.h"
#include "can_bus.h"

static const char *bit_str(can_bit_t b) {
    return (b == CAN_DOMINANT) ? "DOM(0)" : "REC(1)";
}

static void trace_node_tick(can_node_t *node, can_bit_t rx_bit) {
    printf("  %-4s tx=%s  rx=%s\n",
           node->name,
           bit_str(node_effective_tx(node)),
           bit_str(rx_bit));

    on_node_tick(node, rx_bit);
}

int main(void) {
    node_container_t *container = init_node_container();
    can_bus_t bus = { .tick = 0, .state = CAN_RECESSIVE };

    can_node_t *ecu = init_can_node("ECU");
    can_node_t *abs = init_can_node("ABS");
    can_node_t *sns = init_can_node("SNS");

    add_node(container, ecu);
    add_node(container, abs);
    add_node(container, sns);

    printf("Tick %" PRIu64 " (tutti NODE_IDLE)\n", bus.tick);
    bus_step(&bus, container, trace_node_tick);

    ecu->state = NODE_TX;
    ecu->tx_bit = CAN_DOMINANT;
    printf("\nTick %" PRIu64 " (ECU in NODE_TX trasmette DOMINANT)\n", bus.tick);
    bus_step(&bus, container, trace_node_tick);

    ecu->tx_bit = CAN_RECESSIVE;
    abs->state = NODE_RX;
    abs->enable_bit_override = true;
    abs->tx_override_bit = CAN_DOMINANT;
    printf("\nTick %" PRIu64 " (ABS in NODE_RX forza override DOMINANT)\n", bus.tick);
    bus_step(&bus, container, trace_node_tick);

    abs->error_state = ERROR_BUS_OFF;
    printf("\nTick %" PRIu64 " (ABS va in ERROR_BUS_OFF con override attivo)\n", bus.tick);
    bus_step(&bus, container, trace_node_tick);

    sns->state = NODE_ERROR_FLAG;
    sns->tx_bit = CAN_DOMINANT;
    printf("\nTick %" PRIu64 " (SNS in NODE_ERROR_FLAG attivo)\n", bus.tick);
    bus_step(&bus, container, trace_node_tick);
    delete_node_container(container);


    return 0;
}
