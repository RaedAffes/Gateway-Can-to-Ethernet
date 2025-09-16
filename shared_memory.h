#ifndef SHARED_MEMORY_H
#define SHARED_MEMORY_H

#include "frame_definitions.h"
#include <semaphore.h>

#define SHM_NAME "/can_eth_gateway_shm"

struct SharedMemory {
    CanFrame can_to_eth;
    EthernetFrame eth_to_can;
    sem_t can_to_eth_ready;
    sem_t eth_to_can_ready;
};

int create_shared_memory(bool is_creator);
SharedMemory* get_shared_memory();

#endif
