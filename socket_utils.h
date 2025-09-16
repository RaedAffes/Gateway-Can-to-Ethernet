#ifndef SOCKET_UTILS_H
#define SOCKET_UTILS_H

#include <netinet/in.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>
#include <arpa/inet.h>

int create_socket(int domain, int type, int protocol);
int bind_socket(int sockfd, const struct sockaddr* addr, socklen_t addrlen);
int send_frame(int sockfd, const void* frame, size_t frame_len);
int receive_frame(int sockfd, void* buffer, size_t buffer_len);

#endif
