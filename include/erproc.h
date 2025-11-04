#ifndef ERPROC_H
#define ERPROC_H

#include <stdio.h>
#include <sys/socket.h>
#include <stdlib.h>
#include <arpa/inet.h>
#include <stdbool.h>

int Socket(int domain, int type, int protocol);
void Bind(int sockfd, const struct sockaddr * addr, socklen_t addrlen);
void Listen(int sockfd, int backlog);
int Accept(int sockfd, struct sockaddr * addr, socklen_t * socklen);
void Inet_pton(int af, const char* src, void* dst);
void Connect(int sockfd, struct sockaddr* addr, socklen_t socklen);

#endif
