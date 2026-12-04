/* Модель: вся логика процессов (fork, wait, waitpid, nice, zombie).
   Вывода на экран здесь НЕТ — печатью занимается View (принцип MVC/SRP). */
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>   /* ИЗМЕНЕНО: в листингах был <wait.h>, корректно <sys/wait.h> */
#include <sys/resource.h>
#include <errno.h>
#include "model.h"

static pid_t zombie_pid = 0; /* PID потомка-зомби, которого ещё не «похоронили» */

int model_pdata_demo(PdataResult* out){
    int a = 10;
    pid_t pid = fork();
    if(pid == -1) return -1;
    if(pid == 0){
        a++; /* у потомка СВОЯ копия a */
        /* ИЗМЕНЕНО (листинг 24.1): вместо printf в потомке возвращаем значение
           через код завершения _exit(a) — модель не должна печатать (MVC) */
        _exit(a);
    }
    int status = 0;
    /* ИЗМЕНЕНО: wait() без аргумента из листинга -> waitpid() с разбором статуса */
    waitpid(pid, &status, 0);
    out->parent_pid  = getpid();
    out->parent_ppid = getppid();
    out->child_pid   = pid;
    out->parent_a    = a;
    out->child_a     = WIFEXITED(status) ? WEXITSTATUS(status) : -1;
    return 0;
}

int model_wait_demo(const char* path, WaitResult* out){
    pid_t pid = fork();
    if(pid == -1) return -1;
    if(pid == 0){
        execlp("ls", "ls", path, (char*)NULL);
        _exit(127); /* ИЗМЕНЕНО: если exec сорвался — код 127 вместо fprintf */
    }
    int status = 0;
    pid_t got = wait(&status);
    if(got == -1) return -1;
    out->child_pid   = got;
    out->exited_ok   = WIFEXITED(status) ? 1 : 0;
    out->exit_code   = out->exited_ok ? WEXITSTATUS(status) : -1;
    out->signaled    = WIFSIGNALED(status) ? 1 : 0;
    out->term_signal = out->signaled ? WTERMSIG(status) : 0;
    return 0;
}

int model_waitpid_demo(WaitpidResult* out){
    pid_t pid = fork();
    if(pid == -1) return -1;
    if(pid == 0){
        /* ИЗМЕНЕНО (листинг 24.4): вместо печати точек потомок просто «работает» 5 c */
        for(int i = 0; i < 5; i++) sleep(1);
        _exit(5);
    }
    int status = 0, polls = 0;
    /* ИЗМЕНЕНО: вместо fprintf считаем холостые опросы — результат отдаём во View */
    while(waitpid(pid, &status, WNOHANG) == 0){
        polls++;
        usleep(500000); /* 0.5 c между опросами */
    }
    out->child_pid = pid;
    out->polls     = polls;
    out->exited_ok = WIFEXITED(status) ? 1 : 0;
    out->exit_code = out->exited_ok ? WEXITSTATUS(status) : -1;
    out->signaled  = WIFSIGNALED(status) ? 1 : 0;
    return 0;
}

int model_nice_demo(int inc, NiceResult* out){
    errno = 0;
    long old = getpriority(PRIO_PROCESS, 0);
    if(old == -1 && errno){ out->ok = 0; return 0; }
    errno = 0;
    long nw = nice(inc);
    /* ИЗМЕНЕНО: проверяем errno, т.к. -1 — ещё и допустимое значение nice */
    if(nw == -1 && errno){ out->ok = 0; return 0; }
    out->old_nice = (int)old;
    out->new_nice = (int)nw;
    out->ok = 1;
    return 0;
}

pid_t model_zombie_create(void){
    if(zombie_pid > 0) return zombie_pid; /* зомби уже есть — возвращаем его */
    pid_t pid = fork();
    if(pid == -1) return -1;
    if(pid == 0){
        /* ИЗМЕНЕНО (листинг 24.7): вместо execlp("ls") — мгновенное завершение,
           зомби появляется без лишнего вывода ls */
        _exit(0);
    }
    zombie_pid = pid; /* родитель НЕ вызывает wait — потомок висит зомби */
    return pid;
}

int model_zombie_reap(WaitResult* out){
    if(zombie_pid <= 0) return 0;
    int status = 0;
    pid_t got = waitpid(zombie_pid, &status, 0);
    if(got == -1){ zombie_pid = 0; return -1; }
    out->child_pid   = got;
    out->exited_ok   = WIFEXITED(status) ? 1 : 0;
    out->exit_code   = out->exited_ok ? WEXITSTATUS(status) : -1;
    out->signaled    = WIFSIGNALED(status) ? 1 : 0;
    out->term_signal = out->signaled ? WTERMSIG(status) : 0;
    zombie_pid = 0;
    return 1;
}

void model_cleanup(void){
    if(zombie_pid > 0){
        int st;
        waitpid(zombie_pid, &st, 0); /* не оставляем зомби после выхода */
        zombie_pid = 0;
    }
}
