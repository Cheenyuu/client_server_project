//do more reading for all these libraries
#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>
//not sure what this is
#define PORT 8080

int main(int argc, char const* argv[])
{

	//fd refers to "file descriptor"
	int server_fd, new_socket;
	//signed integer, defined by POSIX used to represent a byte count or error indication

	struct sockaddr_in address;
	ssize_t valread;
	address.sin_family = AF_INET;
	address.sin_addr.s_addr = INADDR_ANY;
	address.sin_port = htons(PORT);
	//no idea what this variable is
	int opt = 1;
	//does address have a size? Or is it just a known variable?
	socklen_t addrlen = sizeof(address);
	//initializer that sets all 1024 elements of the array to zero
	char buffer[1024] = { 0 };
	char* hello = "Hello from server";
	printf("creating socket\n");
	//Creating socket file descriptor
	if((server_fd = socket(AF_INET, SOCK_STREAM, 0)) < 0){
		perror("socket failed");
		exit(EXIT_FAILURE);
	}
	printf("created socket\n");
	//Forcefully attaching socket to the port 8080
	/*
	int setsockopt(int socket, int level, int option_name, const void *option_value, socklen_t option_len);
	*/



	printf("forcefully setting socket\n");
	if(setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))){
		perror("setsockopt");
		exit(EXIT_FAILURE);
	}

	if(bind(server_fd, (struct sockaddr*)&address, sizeof(address)) < 0){
		perror("bind");
		exit(EXIT_FAILURE);
	}

	printf("got to listening...\n");
	if(listen(server_fd, 3) < 0){
		perror("listen");
		exit(EXIT_FAILURE);
	}

	if((new_socket = accept(server_fd, (struct sockaddr*)&address, &addrlen)) < 0){
		perror("accept");
		exit(EXIT_FAILURE);
	}

	//subtract 1 for the null (?)
	//terminator at the end
	valread = read(new_socket, buffer, 1024 - 1);
	printf("%s\n", buffer);
	send(new_socket, hello, strlen(hello), 0);
	printf("hello message sent\n");
	close(new_socket);
	close(server_fd);
	return 0;
}
