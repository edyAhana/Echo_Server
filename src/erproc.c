#include "erproc.h"

int Socket(int domain, int type, int protocol) {
	int id = socket(domain, type, protocol);
	if (id == -1) {
		perror("failed to init socket");
		exit(EXIT_FAILURE);
	}
	return id;
}

void Bind(int sockfd, const struct sockaddr * addr, socklen_t addrlen) {
	int flag = bind(sockfd, addr, addrlen);
	if(flag) {
		perror("failed to bind");
		exit(EXIT_FAILURE);
	}
}

void Listen(int sockfd, int backlog) {
	int flag = listen(sockfd, backlog);
	if(flag) {
		perror("failed to listen clients");
		exit(EXIT_FAILURE);
	}
}

int Accept(int sockfd, struct sockaddr * addr, socklen_t * socklen) {
	int client = accept(sockfd, addr, socklen);
	if(client == -1) {
		perror("failed to accept client");
		exit(EXIT_FAILURE);
	}
	return client;
}

void Inet_pton(int af, const char* src, void* dst) {
	int flag = inet_pton(af, src, dst);
	if(flag == 0) {
		printf("src does not contain a character string representing a valid network address in specified address family");
		exit(EXIT_FAILURE);
	}

	if(flag == -1) {
		perror("failed to convert address");
		exit(EXIT_FAILURE);
	}
}

void Connect(int sockfd, struct sockaddr* addr, socklen_t socklen) {
	int flag = connect(sockfd, addr, socklen);
	if(flag == -1) {
		perror("failed to connect");
		exit(EXIT_FAILURE);
	}
}
