CC = gcc
CFLAGS = -Wall -Wextra -std=c11

all: microservices

microservices: microservices.c
	$(CC) $(CFLAGS) -o microservices microservices.c

clean:
	rm -f microservices
