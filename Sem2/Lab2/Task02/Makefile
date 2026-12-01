# Makefile — ЛР #22, задание 2 (Sem2/Lab2/Task02)
# ИЗМЕНЕНО: каждая программа собирается ПО СТАДИЯМ: .c -> .i -> .s -> .o -> бинарник

CC     = gcc
CFLAGS = -Wall -Wextra -g

all: task02 task02_execve2 task02_execve3 task02_forkexec task02_newprog

# ---------- task02 (листинг 22.5) ----------
task02.i: task02.c
	$(CC) -E task02.c -o task02.i

task02.s: task02.i
	$(CC) $(CFLAGS) -S task02.i -o task02.s

task02.o: task02.s
	$(CC) $(CFLAGS) -c task02.s -o task02.o

task02: task02.o
	$(CC) $(CFLAGS) -o task02 task02.o

# ---------- task02_newprog (листинг 22.7) ----------
task02_newprog.i: task02_newprog.c
	$(CC) -E task02_newprog.c -o task02_newprog.i

task02_newprog.s: task02_newprog.i
	$(CC) $(CFLAGS) -S task02_newprog.i -o task02_newprog.s

task02_newprog.o: task02_newprog.s
	$(CC) $(CFLAGS) -c task02_newprog.s -o task02_newprog.o

task02_newprog: task02_newprog.o
	$(CC) $(CFLAGS) -o task02_newprog task02_newprog.o

# ---------- task02_execve2 (листинг 22.6) ----------
task02_execve2.i: task02_execve2.c
	$(CC) -E task02_execve2.c -o task02_execve2.i

task02_execve2.s: task02_execve2.i
	$(CC) $(CFLAGS) -S task02_execve2.i -o task02_execve2.s

task02_execve2.o: task02_execve2.s
	$(CC) $(CFLAGS) -c task02_execve2.s -o task02_execve2.o

# ИЗМЕНЕНО: зависимость от task02_newprog — его запускает execve()
task02_execve2: task02_execve2.o task02_newprog
	$(CC) $(CFLAGS) -o task02_execve2 task02_execve2.o

# ---------- task02_execve3 (листинг 22.8, переделан) ----------
task02_execve3.i: task02_execve3.c
	$(CC) -E task02_execve3.c -o task02_execve3.i

task02_execve3.s: task02_execve3.i
	$(CC) $(CFLAGS) -S task02_execve3.i -o task02_execve3.s

task02_execve3.o: task02_execve3.s
	$(CC) $(CFLAGS) -c task02_execve3.s -o task02_execve3.o

task02_execve3: task02_execve3.o task02_newprog
	$(CC) $(CFLAGS) -o task02_execve3 task02_execve3.o

# ---------- task02_forkexec (листинг 22.9, расширен) ----------
task02_forkexec.i: task02_forkexec.c
	$(CC) -E task02_forkexec.c -o task02_forkexec.i

task02_forkexec.s: task02_forkexec.i
	$(CC) $(CFLAGS) -S task02_forkexec.i -o task02_forkexec.s

task02_forkexec.o: task02_forkexec.s
	$(CC) $(CFLAGS) -c task02_forkexec.s -o task02_forkexec.o

task02_forkexec: task02_forkexec.o task02_newprog
	$(CC) $(CFLAGS) -o task02_forkexec task02_forkexec.o

# ---------- служебные цели ----------
info: all
	./task02_info.sh

run: all
	./task02_run.sh

clean:
	rm -f *.i *.s *.o
	rm -f task02 task02_newprog task02_execve2 task02_execve3 task02_forkexec

.PHONY: all clean info run
