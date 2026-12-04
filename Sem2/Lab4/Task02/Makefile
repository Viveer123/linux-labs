CC=gcc
# ИЗМЕНЕНО: добавлен -pthread — обязательный флаг для POSIX-потоков
CCFLAGS=-Wall -Wextra -std=gnu11 -pthread
MAKE=make
PROGRAM=task02
OBJECTS=model/model.o view/view.o controller/controller.o

all: $(PROGRAM)

$(PROGRAM): make-model make-view make-controller task02.o
	$(CC) $(CCFLAGS) -o $(PROGRAM) task02.o $(OBJECTS)

task02.o: task02.c
	$(CC) $(CCFLAGS) -c -Icontroller task02.c

make-model:
	$(MAKE) -C model

make-view:
	$(MAKE) -C view

make-controller:
	$(MAKE) -C controller

# ДОБАВЛЕНО: цель stages — все 4 стадии компиляции явно
stages: make-model make-view make-controller
	$(CC) $(CCFLAGS) -Icontroller -Imodel -Iview -E task02.c -o task02.i
	$(CC) $(CCFLAGS) -Icontroller -Imodel -Iview -S task02.c -o task02.s
	$(CC) $(CCFLAGS) -Icontroller -Imodel -Iview -c task02.c -o task02.o
	$(CC) $(CCFLAGS) -o $(PROGRAM) task02.o $(OBJECTS)
	file task02.i task02.s task02.o $(PROGRAM)

clean:
	rm -f *.o *.i *.s $(PROGRAM)
	$(MAKE) -C model clean
	$(MAKE) -C view clean
	$(MAKE) -C controller clean

.PHONY: all stages clean make-model make-view make-controller
