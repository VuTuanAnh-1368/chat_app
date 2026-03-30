CC	:= gcc
CFLAGS	:= -Wall -Iinclude -pthread

SRC	:= src
INCL	:= include

all : server client

server:
	$(CC) $(CFLAGS) -o server \
	$(SRC)/server.c \
	$(SRC)/network.c \
	$(SRC)/configchat.c \

client:
	$(CC) $(CFLAGS) -o client \
	$(SRC)/client.c \
	$(SRC)/network.c \
	$(SRC)/configchat.c \

clean:
	rm -f server client
