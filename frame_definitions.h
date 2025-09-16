#ifndef FRAME_DEFINITIONS_H
#define FRAME_DEFINITIONS_H

#include <cstdint>
#include <cstring>
#include <iostream>
#include <iomanip>

struct CanFrame {
    uint32_t id;
    uint8_t dlc;
    uint8_t data[8];

    void print() const {
        std::cout << "[CAN] ID: 0x"
                  << std::uppercase << std::hex << std::setw(3) << std::setfill('0') << id
                  << " DLC: " << std::dec << static_cast<int>(dlc) << " Data:";
        for (int i = 0; i < dlc; ++i) {
            std::cout << " " << std::hex << std::uppercase << std::setw(2)
                      << std::setfill('0') << static_cast<int>(data[i]);
        }
        std::cout << std::dec << std::endl;
    }
};

struct EthernetFrame {
    uint8_t src_mac[6];
    uint8_t dst_mac[6];
    uint16_t ethertype;
    uint8_t payload[46];

    void print() const {
        std::cout << "[ETHERNET] Src MAC:";
        for (int i = 0; i < 6; ++i) {
            std::cout << " " << std::hex << std::uppercase << std::setw(2)
                      << std::setfill('0') << static_cast<int>(src_mac[i]);
        }

        std::cout << " Dst MAC:";
        for (int i = 0; i < 6; ++i) {
            std::cout << " " << std::hex << std::uppercase << std::setw(2)
                      << std::setfill('0') << static_cast<int>(dst_mac[i]);
        }

        std::cout << " Type: 0x"
                  << std::hex << std::uppercase << std::setw(4) << std::setfill('0') << ethertype
                  << " Payload:";
        for (int i = 0; i < 8; ++i) {
            std::cout << " " << std::hex << std::uppercase << std::setw(2)
                      << std::setfill('0') << static_cast<int>(payload[i]);
        }
        std::cout << std::dec << std::endl;
    }
};

#endif
