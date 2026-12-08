CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -O2 -pthread
LDFLAGS = -pthread -lm

TARGET = task2

SOURCES = main.c function.c thread_worker.c file_handler.c
PREPROCESSED = main.i function.i thread_worker.i file_handler.i
ASSEMBLY = main.s function.s thread_worker.s file_handler.s
OBJECTS = main.o function.o thread_worker.o file_handler.o

all: $(TARGET)

main.i: main.c
	$(CC) $(CFLAGS) -E -C main.c -o main.i

function.i: function.c
	$(CC) $(CFLAGS) -E -C function.c -o function.i

thread_worker.i: thread_worker.c
	$(CC) $(CFLAGS) -E -C thread_worker.c -o thread_worker.i

file_handler.i: file_handler.c
	$(CC) $(CFLAGS) -E -C file_handler.c -o file_handler.i

main.s: main.i
	$(CC) $(CFLAGS) -S main.i -o main.s

function.s: function.i
	$(CC) $(CFLAGS) -S function.i -o function.s

thread_worker.s: thread_worker.i
	$(CC) $(CFLAGS) -S thread_worker.i -o thread_worker.s

file_handler.s: file_handler.i
	$(CC) $(CFLAGS) -S file_handler.i -o file_handler.s

main.o: main.s
	$(CC) $(CFLAGS) -c main.s -o main.o

function.o: function.s
	$(CC) $(CFLAGS) -c function.s -o function.o

thread_worker.o: thread_worker.s
	$(CC) $(CFLAGS) -c thread_worker.s -o thread_worker.o

file_handler.o: file_handler.s
	$(CC) $(CFLAGS) -c file_handler.s -o file_handler.o

$(TARGET): $(OBJECTS)
	$(CC) $(OBJECTS) -o $(TARGET) $(LDFLAGS)

clean:
	rm -f $(PREPROCESSED) $(ASSEMBLY) $(OBJECTS) $(TARGET)

.PHONY: all clean
