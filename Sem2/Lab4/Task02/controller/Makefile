CC=gcc
CCFLAGS=-Wall -Wextra -std=gnu11 -pthread

controller.o: controller.c controller.h
	$(CC) $(CCFLAGS) -I../model -I../view -c controller.c -o controller.o

clean:
	rm -f *.o

.PHONY: clean
