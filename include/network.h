#ifndef NETWORK_H
#define NETWORK_H

/**
 * @brief Create a server socket.
 *
 * @param port The port number to listen on.
 * @param backlog The maximum number of pending connections.
 * @return int The file descriptor for the server socket, or -1 on error.
 */
int make_server_socket(unsigned short port, int backlog);

/**
 * @brief Create a client socket and connect to the specified server.
 *
 * @param host The server's IP address or hostname. 
 * @param port The port number to connect to.
 * @return int The file descriptor for the client socket, or -1 on error.
 */
int make_client_socket(const char *host, unsigned short port);

#endif /* NETWORK_H */
