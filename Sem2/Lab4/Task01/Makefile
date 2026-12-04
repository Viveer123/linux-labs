CC=gcc
CCFLAGS=-Wall -Wextra -std=gnu11
MAKE=make
PROGRAM=task01
OBJECTS=model/model.o view/view.o controller/controller.o

all: $(PROGRAM)

$(PROGRAM): make-model make-view make-controller task01.o
	$(CC) $(CCFLAGS) -o $(PROGRAM) task01.o $(OBJECTS)

task01.o: task01.c
	$(CC) $(CCFLAGS) -c -Icontroller task01.c

make-model:
	$(MAKE) -C model

make-view:
	$(MAKE) -C view

make-controller:
	$(MAKE) -C controller

# ИЗМЕНЕНО/ДОБАВЛЕНО: цель stages — все 4 стадии компиляции явно
stages: make-model make-view make-controller
	$(CC) $(CCFLAGS) -Icontroller -Imodel -Iview -E task01.c -o task01.i
	$(CC) $(CCFLAGS) -Icontroller -Imodel -Iview -S task01.c -o task01.s
	$(CC) $(CCFLAGS) -Icontroller -Imodel -Iview -c task01.c -o task01.o
	$(CC) $(CCFLAGS) -o $(PROGRAM) task01.o $(OBJECTS)
	file task01.i task01.s task01.o $(PROGRAM)

clean:
	rm -f *.o *.i *.s $(PROGRAM)
	$(MAKE) -C model clean
	$(MAKE) -C view clean
	$(MAKE) -C controller clean

.PHONY: all stages clean make-model make-view make-controller
