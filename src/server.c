#include <netinet/in.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>

#include "erproc.h"

const char* START_MESSAGE = "It is EchoServeri\n"
							"tre write smth and you will imidiatly get you msg back\n"
							"to stop conversation whit server type \"quit\" to server\n";	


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
	bool isExit = false;

	write(client, START_MESSAGE, strlen(START_MESSAGE));

	while(!isExit) {
		write(client, "Client:  ", 9);
		nsize = read(client, buff, 256);
		if(nsize == -1) {
			isExit = true;
			continue;
		}

		if(nsize > 4){
			if(!strncmp("quit", buff, 4)) {
				isExit = true;
				continue;
			}
		}

		write(client, "Server:  ", 9);
		write(client, buff, nsize);
	}

	sleep(10);
	close(client);
	close(server);
	return 0;
}
