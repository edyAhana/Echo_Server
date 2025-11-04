#include <netinet/in.h>
#include <unistd.h>
#include <stdlib.h>


#include "erproc.h"

int main() {
	int server = Socket(AF_INET, SOCK_STREAM, 0);
	struct sockaddr_in adr = {0};
	adr.sin_family = AF_INET;
	adr.sin_port = htons(34345);
	Bind(server, (struct sockaddr*) &adr, sizeof(adr));
	
	Listen(server, 5);
	
	socklen_t socklen = sizeof (adr);
	int client = Accept(server, (struct sockaddr*) &adr, &socklen);

	ssize_t nsize = 0;
	char buff[256];
	nsize = read(client, buff, 256);
	
	if(nsize == -1) {
		perror("faild to read messege");
		exit(EXIT_FAILURE);
	}

	write(STDOUT_FILENO, buff, nsize);
	write(client, buff, nsize);
	return 0;
}
	

		
