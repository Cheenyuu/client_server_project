#include <stdio.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <string.h>

//it has been a very long time since I've coded in C... let's see how this goes!




int main(){
	printf("Hello world!\n");

	char message[1024] = {0};
	scanf("%s", message);
	printf("%s\n", message);

	memset(message, 0, sizeof(message));
	printf("erased message: %s\n", message);

	return 0;
}
