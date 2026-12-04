CC=gcc
CCFLAGS=-Wall -Wextra -std=gnu11

view.o: view.c view.h
	$(CC) $(CCFLAGS) -I../model -c view.c -o view.o

clean:
	rm -f *.o

.PHONY: clean
