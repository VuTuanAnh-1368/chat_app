#ifndef CONFIGCHAT_H
#define CONFIGCHAT_H

#include <stddef.h>
#include <pthread.h>

#define BUFFER_SIZE 1024
#define NICKNAME_SIZE 30
#define MAX_CLIENTS 100
#define BACKLOG 10

#define SERVER_PORT 5000
#define SERVER_IP "127.0.0.1"


/**
 * @brief Add a new client to the chat.
 *
 * @param nickName The nickname of the client.
 * @param fd The file descriptor for the client socket.
 */
void chatAdd(const char *nickName, int fd);

/**
 * @brief Remove a client from the chat.
 *
 * @param fd The file descriptor for the client socket to be removed.
 */
void chatRemove(int fd);

/**
 * @brief Broadcast a message to all clients except the sender(fd).
 *
 * @param buffer The message to be broadcasted.
 * @param fd The file descriptor of the sender, which will not receive the message.
 */
void broadcast(const char *buffer, int fd);

#endif /* CONFIGCHAT_H */
