#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>
#define PORT 8080

//creates a file_descriptor
void server_fd_create(int* server_fd){
	if((*server_fd = socket(AF_INET, SOCK_STREAM, 0)) < 0){
		perror("socket failure\n");
		exit(EXIT_FAILURE);
	}
}

//establish socket information
void socket_setup(int* server_fd, int opt, struct sockaddr_in address){
	if(setsockopt(*server_fd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))){
		perror("setsockopt");
		exit(EXIT_FAILURE);
	}

	if(bind(*server_fd, (struct sockaddr*)&address, sizeof(address)) < 0){
		perror("bind");
		exit(EXIT_FAILURE);
	}
}

int main(int argc, char const* argv[]){
	//address of server_fd
	int* server_fd = (int*)malloc(sizeof(int));
	server_fd_create(server_fd);

	//address structure definition (probably should implement flag system)
	struct sockaddr_in address;
	address.sin_family = AF_INET; //IPv4
	address.sin_addr.s_addr = INADDR_ANY; //0.0.0.0 (wildcard addr)
	address.sin_port = htons(PORT);

	//not entirely sure why these are here, but I will figure it out.
	int opt = 1;
	socklen_t addrlen = sizeof(address);

	//empty buffer
	//char buffer[1024] = {0};
	char* buffer = (char*)malloc(sizeof(char) * 1024);

	//set socket and bind to port
	socket_setup(server_fd, opt, address);

	int new_socket;
	//listening for connection
	printf("listening...\n");
	if(listen(*server_fd, 3) < 0){
		perror("listen");
		exit(EXIT_FAILURE);
	}

	if((new_socket = accept(*server_fd, (struct sockaddr*)&address, &addrlen)) < 0){
		perror("accept");
		exit(EXIT_FAILURE);
	}

	ssize_t valread;
	/*while(end_transmission == false){
		buffer = (char*)malloc(sizeof(char) * 1024);
		//I would need to reallocate it, freeing it means...
		valread = read(new_socket, buffer, 1024 - 1);
		printf("recieved message: %s\n", buffer);
		printf("sending return message...\n");
		send(new_socket, buffer, strlen(buffer), 0);
		//now I need to figure out how to stop and listen again...
		//so i need to get it to stop, it will read once but it doesn't wait again.
		//can i free the buffer?
		free(buffer);

	}*/
	/*
	buffer = (char*)malloc(sizeof(char) * 1024);
	valread = read(new_socket, buffer, 1024 - 1);
	printf("recieved message: %s\n", buffer);
	printf("sending return message...\n");
	send(new_socket, buffer, strlen(buffer), 0);
	free(buffer);

	buffer = (char*)malloc(sizeof(char) * 1024);
	valread = read(new_socket, buffer, 1024 - 1);
	printf("recieved message: %s\n", buffer);
	printf("sending return message...\n");
	send(new_socket, buffer, strlen(buffer), 0);
	free(buffer);
	*/

	//in principle this is the same code, but what's happening whenever that's different?
	int transmission_number = 0;
	bool transmission = true;
	while(transmission == true){
		buffer = (char*)malloc(sizeof(char) * 1024);
		valread = read(new_socket, buffer, 1024 - 1);
		if(valread == 0){
			transmission = false;
			break;
		}
		printf("recieved message: %s\n", buffer);
		printf("sending return message...\n");
		send(new_socket, buffer, strlen(buffer), 0);
		free(buffer);
		transmission_number++;
	}


	close(new_socket);
	close(*server_fd);
	return 0;


}
