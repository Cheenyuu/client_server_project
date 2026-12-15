#include <stdio.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <string.h>
#include <stdlib.h>

//it has been a very long time since I've coded in C... let's see how this goes!




int main(){
	printf("Hello world!\n");

	//char message[1024] = {0};
	//scanf("%s", message);
	//printf("%s\n", message);

	//memset(message, 0, sizeof(message));
	//printf("erased message: %s\n", message);

	char* message = malloc(sizeof(char) * 1024);
	printf("size: %lu\n", sizeof(message));

	return 0;
}
