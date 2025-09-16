#include "frame_definitions.h"
#include "shared_memory.h"
#include <iostream>
#include <thread>
#include <chrono>
#include <random>
#include <cstring>

EthernetFrame generate_random_ethernet_frame() {
    EthernetFrame frame;
    std::random_device rd;
    std::mt19937 rng(rd());
    std::uniform_int_distribution<int> byte_dist(0x00, 0xFF);

    // Generate random MAC addresses
    for (int i = 0; i < 6; ++i) {
        frame.src_mac[i] = byte_dist(rng);
        frame.dst_mac[i] = byte_dist(rng);  // ✅ fixed: was dest_mac
    }

    // Random ethertype
    frame.ethertype = 0x0800;

    // Random payload (only using 8 bytes for CAN compatibility)
    for (int i = 0; i < 8; ++i) {
        frame.payload[i] = byte_dist(rng);
    }

    return frame;
}

void ethernet_thread() {
    SharedMemory* shm = get_shared_memory();
    while (true) {
        EthernetFrame frame = generate_random_ethernet_frame();
        shm->eth_to_can = frame;
        sem_post(&shm->eth_to_can_ready);
        std::cout << "[ETHERNET APP] Sent Ethernet frame to shared memory:\n";
        frame.print();

        if (sem_trywait(&shm->can_to_eth_ready) == 0) {
            CanFrame can = shm->can_to_eth;
            std::cout << "[ETHERNET APP] Received CAN frame from shared memory:\n";
            can.print();
        }

        std::this_thread::sleep_for(std::chrono::seconds(1));
    }
}

int main() {
    create_shared_memory(false);
    std::cout << "[ETHERNET APP] Started sending/receiving Ethernet frames...\n";
    ethernet_thread();
    return 0;
}
