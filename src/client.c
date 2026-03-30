#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <arpa/inet.h>
#include <pthread.h>
#include "network.h"
#include "configchat.h"

/**
 * @brief Client program for a chat application. 
 * 
 * @param arg Pointer to the socket file descriptor.
 * @return void*
 */
void *handle_recv(void *arg);

int main () {

	int sock_fd;
	int *new_fd = malloc(sizeof(int));
	char nickName[NICKNAME_SIZE];
	char buffer[BUFFER_SIZE];

	/* Create a client socket */
        sock_fd = make_client_socket(SERVER_IP, SERVER_PORT);
	*new_fd = sock_fd;
	if (sock_fd < 0) {
		perror("Failed to create socket");
		free(new_fd);
		return 1;
	}

	/* Send nickname to server */
	printf("Enter your nickname: ");
	fgets(nickName, NICKNAME_SIZE, stdin);
	nickName[strcspn(nickName,"\n")]= '\0';
	send(sock_fd, nickName, strlen(nickName),0);

	/* Create a thread to handle incoming messages */
	pthread_t recv_msg;
	pthread_create(&recv_msg, NULL, handle_recv, new_fd);
	pthread_detach(recv_msg);

	/* Main loop to send messages */
	while(fgets(buffer, BUFFER_SIZE, stdin)) {
		send(sock_fd, buffer, strlen(buffer), 0);
	}

	free(new_fd);
	close(sock_fd);
	return 0;
}

void *handle_recv(void *arg) {
	int sock_fd = *(int *)arg;
	char buffer[BUFFER_SIZE];
	int len;
	while ((len = recv(sock_fd, buffer, BUFFER_SIZE, 0)) >  0) {
		buffer[len] = '\0';
		printf("%s", buffer);
	}
	printf("Server disconnected!\n");
	return NULL;

}
