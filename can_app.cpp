#include "frame_definitions.h"
#include "shared_memory.h"
#include <iostream>
#include <thread>
#include <chrono>
#include <random>

std::mt19937 rng(std::random_device{}());
 
CanFrame generate_random_can_frame() {
    CanFrame frame;
    std::uniform_int_distribution<uint16_t> id_dist(0x000, 0x7FF); // Standard 11-bit ID
    std::uniform_int_distribution<uint8_t> dlc_dist(1, 8);
    std::uniform_int_distribution<uint8_t> data_dist(0x00, 0xFF);

    frame.id = id_dist(rng);
    frame.dlc = dlc_dist(rng);
    for (int i = 0; i < frame.dlc; ++i) {
        frame.data[i] = data_dist(rng);
    }
    return frame;
}

void can_sender() {
    while (true) {
        CanFrame frame = generate_random_can_frame();
        SharedMemory* shm = get_shared_memory();
        shm->can_to_eth = frame;
        sem_post(&shm->can_to_eth_ready);
        std::cout << "[CAN APP] Sending CAN frame to Gateway:\n";
        frame.print();
        std::this_thread::sleep_for(std::chrono::seconds(2));
    }
}

void can_receiver() {
    SharedMemory* shm = get_shared_memory();
    while (true) {
        sem_wait(&shm->eth_to_can_ready);
        EthernetFrame eth = shm->eth_to_can;
        std::cout << "[CAN APP] Received CAN frame from Gateway:\n";
        eth.print();
    }
}

int main() {
    create_shared_memory(false);
    std::thread t1(can_sender);
    std::thread t2(can_receiver);
    t1.join();
    t2.join();
    return 0;
}
