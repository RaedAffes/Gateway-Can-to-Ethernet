#include "frame_definitions.h"
#include "shared_memory.h"
#include <iostream>
#include <thread>
#include <chrono>
#include <cstring>

EthernetFrame convert_can_to_eth(const CanFrame& can) {
    EthernetFrame eth = {
        {0x22, 0x33, 0x44, 0x55, 0x66, 0x77},
        {0x88, 0x99, 0xAA, 0xBB, 0xCC, 0xDD},
        0x0800,
        {0}
    };
    memcpy(eth.payload, can.data, can.dlc);
    return eth;
}

CanFrame convert_eth_to_can(const EthernetFrame& eth) {
    CanFrame can = {0x123, 8, {0}};
    memcpy(can.data, eth.payload, 8);
    return can;
}

void gateway_thread() {
    SharedMemory* shm = get_shared_memory();
    while (true) {
        // BLOCK until CAN-to-Ethernet frame is ready
        sem_wait(&shm->can_to_eth_ready);
        EthernetFrame eth = convert_can_to_eth(shm->can_to_eth);
        shm->eth_to_can = eth;
        sem_post(&shm->eth_to_can_ready);
        std::cout << "[GATEWAY] Received CAN frame from shared memory:\n";
        shm->can_to_eth.print();
        std::cout << "[GATEWAY] Converted to Ethernet frame:\n";
        eth.print();

        // BLOCK until Ethernet-to-CAN frame is ready
        sem_wait(&shm->eth_to_can_ready);
        CanFrame can = convert_eth_to_can(shm->eth_to_can);
        shm->can_to_eth = can;
        sem_post(&shm->can_to_eth_ready);
        std::cout << "[GATEWAY] Received Ethernet frame from shared memory:\n";
        shm->eth_to_can.print();
        std::cout << "[GATEWAY] Converted to CAN frame:\n";
        can.print();
    }
}

int main() {
    create_shared_memory(true);
    std::cout << "[GATEWAY] Started. Translating frames...\n";
    gateway_thread();
    return 0;
}
