#include "shared_memory.h"
#include <fcntl.h>
#include <sys/mman.h>
#include <unistd.h>
#include <cstring>
#include <iostream>

static SharedMemory* shm_ptr = nullptr;

int create_shared_memory(bool is_creator) {
    int fd = shm_open(SHM_NAME, O_CREAT | O_RDWR, 0666);
    if (fd < 0) return -1;

    ftruncate(fd, sizeof(SharedMemory));

    void* ptr = mmap(nullptr, sizeof(SharedMemory), PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
    if (ptr == MAP_FAILED) return -1;

    shm_ptr = static_cast<SharedMemory*>(ptr);

    if (is_creator) {
        memset(shm_ptr, 0, sizeof(SharedMemory));
        sem_init(&shm_ptr->can_to_eth_ready, 1, 0);
        sem_init(&shm_ptr->eth_to_can_ready, 1, 0);
    }

    return 0;
}

SharedMemory* get_shared_memory() {
    return shm_ptr;
}
