#include <arpa/inet.h>
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>
#include <stdlib.h>
#define PORT 8080
#define BUFFER_SIZE 1024

//stackoverflow.com/questions/20064850/how-to-input-multi-word-string-in-c
#define OK 0
#define NO_INPUT 1
#define TOO_LONG 2
//now I need to try to understand the function in order to get why it's not sending...
static int getLine(char *prompt, char *buff, size_t size){
	int ch, extra;

	if(prompt != NULL){
		printf("%s", prompt);
		fflush(stdout);
	}
	if(fgets(buff, size, stdin) == NULL){
		return NO_INPUT;
	}

	if(buff[strlen(buff)-1] != '\n'){
		extra = 0;
		while(((ch = getchar()) != '\n') && (ch != EOF)){
			extra = 1;
		}
		return(extra == 1) ? TOO_LONG : OK;
	}

	buff[strlen(buff)] = '\0';
	return OK;
}

int main(int argc, char const* argv[]){

	int status, client_fd;
	struct sockaddr_in serv_addr;

	if((client_fd = socket(AF_INET, SOCK_STREAM, 0)) < 0){
		printf("\n Socket creation error \n");
		return -1;
	}

	serv_addr.sin_family = AF_INET;
	serv_addr.sin_port = htons(PORT);


	//convert IPv4 and IPv6 addr from text to binary
	if(inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr) <= 0){
		printf("\nInvalid address/Address is not supported\n");
		return -1;
	}

	if((status =  connect(client_fd,(struct sockaddr*)&serv_addr, sizeof(serv_addr))) <0){
		printf("\nConnection Failed\n");
		return -1;
	}

	/*char message[30] = {0};
	printf("send a message to the server:");
	scanf("%s", message);
	printf("message sent: %s\n", message);
	send(client_fd, message, strlen(message), 0);

	ssize_t valread;
	valread = read(client_fd, buffer, 1024 - 1);
	printf("%s\n", buffer);
	*/

	char* message;
	char* buffer;
	int transmission_number = 0;
	bool transmission = true;
	ssize_t valsend, valread;
	int rc;

	while(transmission == true){
		message = malloc(sizeof(char) * BUFFER_SIZE);
		printf("message size: %lu\n", sizeof(message));
		//printf("send messsage to server: ");
		//scanf("%s", message);
		rc = getLine("send message to server: ", message, BUFFER_SIZE);
		if(rc == NO_INPUT){
			printf("\nPlease send a message\n");
			continue;
		}
		if(rc == TOO_LONG){
			printf("\nShorten message please\n");
		}

		valsend = send(client_fd, message, strlen(message), 0);
		if(valsend == -1){
			transmission = false;
			break;
		}
		printf("message sent\n");
		free(message);

		buffer = (char*)malloc(sizeof(char) * 1024);
		valread = read(client_fd, buffer, 1024 - 1);
		printf("message from server: %s\n", buffer);
		free(buffer);

		transmission_number++;
	}

	/*char message_2[30] = {0};
	printf("send a message to the server:");
	scanf("%s", message_2);
	printf("message sent: %s\n", message_2);
	send(client_fd, message_2, strlen(message_2), 0);

	valread = read(client_fd, buffer, 1024 - 1);
	printf("%s\n", buffer);
	*/
	//bool end_transmission = false;

	/*while(end_transmission == false){
		char* message = (char*)malloc(sizeof(char) * 30);
		printf("Send a message to the server:");
		scanf("%s", message);
		printf("message sent: %s\n", message);
		send(client_fd, message, strlen(message), 0);
		//free(message);
	}*/

	close(client_fd);
	return 0;
}
