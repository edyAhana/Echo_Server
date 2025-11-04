#include <netinet/in.h>
#include <unistd.h>

#include "erproc.h"

int main() {
	int client = Socket(AF_INET, SOCK_STREAM, 0);
	struct sockaddr_in adr = {0};
	adr.sin_family = AF_INET;
	adr.sin_port = htons(34345);
	Inet_pton(AF_INET, "127.0.0.1", &adr.sin_addr);
	Connect(client, (struct sockaddr*) &adr, sizeof adr);

	write(client, "hello\n", 6);
		
	ssize_t nsize = 0;
	char buff[256];
	nsize = read(client, buff, 256);
	
	if(nsize == -1) {
		perror("faild to read messege");
		exit(EXIT_FAILURE);
	}

	write(STDOUT_FILENO, buff, nsize);
	close(client);
	return 0;
}
