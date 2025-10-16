CC = gcc
CFLAGS = -Wall -Wextra -std=c99 
# Pour lier avec la librairie de threads (bien que non utilisée ici, c'est utile)
LDFLAGS = -pthread 

all: server client

server: server.c
	$(CC) $(CFLAGS) server.c -o server $(LDFLAGS)

client: client.c
	$(CC) $(CFLAGS) client.c -o client $(LDFLAGS)

clean:
	rm -f server client