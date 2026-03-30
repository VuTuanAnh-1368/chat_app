#include "configchat.h"
#include <string.h>
#include <stdio.h>
#include <arpa/inet.h>


int client_socks[MAX_CLIENTS];
char client_nickName[MAX_CLIENTS][NICKNAME_SIZE];
int count_clients = 0;
pthread_mutex_t client_mutex = PTHREAD_MUTEX_INITIALIZER;

void chatAdd(const char *nickName, int fd) {
    pthread_mutex_lock(&client_mutex);
	client_socks[count_clients] = fd;
	strncpy(client_nickName[count_clients],nickName, NICKNAME_SIZE);
	count_clients++;
	pthread_mutex_unlock(&client_mutex);
}

void chatRemove(int fd){
    int i, j;
    pthread_mutex_lock(&client_mutex);
    for (i = 0; i < count_clients; i++) {
        if (client_socks[i] == fd) {
            for (j = i; j < count_clients - 1; j++) {
                client_socks[j] = client_socks[j + 1];
                strncpy(client_nickName[j], client_nickName[j + 1], NICKNAME_SIZE);
            }
            count_clients--;
            break;
        }
    }
    pthread_mutex_unlock(&client_mutex);
}

void broadcast (const char *buffer, int fd) {
	int i;
	int check;
	pthread_mutex_lock(&client_mutex);
	for (i = 0; i < count_clients; i++) {
		check = client_socks[i];
		if (check != fd) {
			send(check, buffer, strlen(buffer), 0);
		}
	}
	pthread_mutex_unlock(&client_mutex);
}
