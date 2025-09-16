#include "frame_definitions.h"
#include <iostream>
#include <iomanip>

void CanFrame::print() const {
    std::cout << "[CAN] ID: 0x" << std::hex << std::setw(3) << std::setfill('0') << id
              << " DLC: " << std::dec << (int)dlc << " Data: ";
    for (int i = 0; i < dlc; ++i) {
        std::cout << std::setw(2) << std::setfill('0') << std::hex << (int)data[i] << " ";
    }
    std::cout << std::dec << std::endl;
}

void EthernetFrame::print() const {
    std::cout << "[ETHERNET] Src MAC: ";
    for (int i = 0; i < 6; ++i) {
        std::cout << std::setw(2) << std::setfill('0') << std::hex << (int)src_mac[i];
        if (i != 5) std::cout << ":";
    }

    std::cout << " Dst MAC: ";
    for (int i = 0; i < 6; ++i) {
        std::cout << std::setw(2) << std::setfill('0') << std::hex << (int)dst_mac[i];
        if (i != 5) std::cout << ":";
    }

    std::cout << " EtherType: 0x" << std::setw(4) << std::setfill('0') << std::hex << ethertype
              << " Payload: ";
    for (int i = 0; i < 8; ++i) {
        std::cout << std::setw(2) << std::setfill('0') << std::hex << (int)payload[i] << " ";
    }
    std::cout << std::dec << std::endl;
}
