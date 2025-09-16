#include "socket_utils.h"
#include <iostream>
#include <cstring>

int create_socket(int domain, int type, int protocol) {
    int sockfd = socket(domain, type, protocol);
    if (sockfd == -1) {
        std::cerr << "Error creating socket" << std::endl;
        return -1;
    }
    return sockfd;
}

int bind_socket(int sockfd, const struct sockaddr* addr, socklen_t addrlen) {
    int bind_result = bind(sockfd, addr, addrlen);
    if (bind_result == -1) {
        std::cerr << "Error binding socket" << std::endl;
        return -1;
    }
    return 0;
}

int send_frame(int sockfd, const void* frame, size_t frame_len) {
    ssize_t sent = send(sockfd, frame, frame_len, 0);
    if (sent == -1) {
        std::cerr << "Error sending frame" << std::endl;
        return -1;
    }
    return 0;
}

int receive_frame(int sockfd, void* buffer, size_t buffer_len) {
    ssize_t received = recv(sockfd, buffer, buffer_len, 0);
    if (received == -1) {
        std::cerr << "Error receiving frame" << std::endl;
        return -1;
    }
    return received;
}
