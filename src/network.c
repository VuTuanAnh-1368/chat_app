#include "network.h"
#include <arpa/inet.h>
#include <unistd.h>
#include <string.h>
#include <stdio.h>

int make_server_socket(unsigned short port, int backlog) {
    int listen_fd;
	struct sockaddr_in serv_add;

	listen_fd = socket(AF_INET, SOCK_STREAM, 0);
	if (listen_fd < 0) {
		perror("Socket failed");
        close(listen_fd);
		return -1;
	}

	memset(&serv_add, 0, sizeof(serv_add));
	serv_add.sin_family = AF_INET;
	serv_add.sin_addr.s_addr = htonl(INADDR_ANY);
	serv_add.sin_port = htons(port);

	if (bind(listen_fd, (struct sockaddr *)&serv_add, sizeof(struct sockaddr)) < 0) {
		perror("Bind failed");
        close(listen_fd);
		return -1;
	}

	if (listen(listen_fd, backlog) < 0) {
		perror("listen failed");
        close(listen_fd);
		return -1;
	}
    return listen_fd;
}

int make_client_socket(const char *host, unsigned short port) {
    int sock_fd;
	struct sockaddr_in serv_addr;

	sock_fd = socket(AF_INET, SOCK_STREAM, 0);
	serv_addr.sin_family = AF_INET;
	serv_addr.sin_port = htons(port);
	if (inet_pton(AF_INET, host, &serv_addr.sin_addr) != 1 ){
		perror("Invalid address");
        close(sock_fd);
		return -1;
	}

	if (connect(sock_fd, (struct sockaddr *)&serv_addr, sizeof(struct sockaddr)) <0 ) {
		perror("Connect failed");
        close(sock_fd);
		return -1;
	}
    return sock_fd;
}
