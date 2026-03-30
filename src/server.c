#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <arpa/inet.h>
#include <string.h>
#include "configchat.h"
#include "network.h"

/**
 * @brief Handle client connection in a separate thread.
 * * This function receives the nickname from the client, adds it to the chat,
 * * broadcasts a welcome message, and handles incoming messages from the client.
 * * It continues to broadcast messages until the client disconnects.
 * 
 * @param arg A pointer to the client file descriptor.
 * @return void* 
 */
void *handle_client(void *arg);

int main() {
	int listen_fd;
	int *client_fd;

	/* Create a server socket */
	listen_fd = make_server_socket(SERVER_PORT, BACKLOG);
	if (listen_fd < 0) {
		fprintf(stderr, "Failed to create server socket\n");
		return 1;
	}

	printf("Chat server start....\n");

	while(1) {
		/* Accept a new client connection */
		client_fd = malloc(sizeof(int));
		*client_fd = accept(listen_fd, NULL, NULL);
		if (*client_fd < 0) {
			perror("Accept failed");
			free(client_fd);
			continue;
		}
		/* Create a thread to handle the client */
		pthread_t tid;
		pthread_create(&tid, NULL, handle_client, client_fd);
		pthread_detach(tid);
	}

	close(listen_fd);
	return 0;

}


void *handle_client(void *arg) {
	int client_fd = *(int *)arg;
	char nickName[NICKNAME_SIZE];
	char buffer[BUFFER_SIZE];
	int read_size;
	free(arg);

	/* Receive the nickname from the client */
	if((read_size = recv(client_fd, nickName, NICKNAME_SIZE, 0)) <= 0) {
		close(client_fd);
		return NULL;
	}
	nickName[read_size] = '\0';
	printf("Nickname client %s\n", nickName);
	/* Add the client to the chat */
	chatAdd(nickName, client_fd);
	/* Broadcast a welcome message */
	snprintf(buffer, sizeof(buffer), ">> Welcome %s join chat room\n", nickName);
	broadcast(buffer, -1);

	/* Handle incoming messages from the client */
	while((read_size = recv(client_fd, buffer, BUFFER_SIZE - 1, 0)) > 0 ) {
		buffer[read_size] = '\0';
		char msg[BUFFER_SIZE + NICKNAME_SIZE + 6];
		snprintf(msg, sizeof(msg), "@%s: %s", nickName, buffer);
	//	printf("msg from client: \n%s",msg);
		broadcast(msg, client_fd);
	}

	/* Client disconnected */
	chatRemove(client_fd);

	/* Broadcast a goodbye message */
	snprintf(buffer, sizeof(buffer),">>%s has left the chat.\n", nickName);
	broadcast(buffer, -1);

	close(client_fd);
	return NULL;
}
