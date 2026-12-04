#ifndef MODEL_H
#define MODEL_H

#include <sys/types.h>

/* Результат демо fork(): независимые копии данных (по листингу 24.1) */
typedef struct {
    pid_t parent_pid;   /* PID родителя */
    pid_t parent_ppid;  /* PPID родителя */
    pid_t child_pid;    /* PID потомка */
    int parent_a;       /* значение a в родителе */
    int child_a;        /* значение a в потомке (пришло через код завершения) */
} PdataResult;

/* Результат ожидания потомка через wait() (по листингу 24.2) */
typedef struct {
    pid_t child_pid;
    int exited_ok;      /* WIFEXITED: завершился сам */
    int exit_code;      /* WEXITSTATUS: код возврата */
    int signaled;       /* WIFSIGNALED: убит сигналом */
    int term_signal;    /* WTERMSIG: номер сигнала */
} WaitResult;

/* Результат опроса через waitpid(..., WNOHANG) (по листингу 24.4) */
typedef struct {
    pid_t child_pid;
    int polls;          /* сколько раз waitpid вернул 0 (потомок ещё жил) */
    int exited_ok;
    int exit_code;
    int signaled;
} WaitpidResult;

/* Результат изменения уступчивости nice() (по листингу 24.5) */
typedef struct {
    int old_nice;
    int new_nice;
    int ok;             /* 1 — успех, 0 — ошибка */
} NiceResult;

/* fork(): потомок меняет СВОЮ копию a, родитель ждёт и сравнивает значения */
int model_pdata_demo(PdataResult* out);

/* Потомок выполняет ls для каталога path, родитель ждёт wait() и разбирает статус */
int model_wait_demo(const char* path, WaitResult* out);

/* Родитель НЕ блокируется: опрашивает потомка waitpid()+WNOHANG до его завершения */
int model_waitpid_demo(WaitpidResult* out);

/* Повышает уступчивость текущего процесса на inc и возвращает было/стало */
int model_nice_demo(int inc, NiceResult* out);

/* Создаёт зомби: потомок сразу завершается, родитель НЕ вызывает wait().
   Возвращает PID зомби (или -1 при ошибке) */
pid_t model_zombie_create(void);

/* «Хоронит» зомби через waitpid(). 1 — успех, 0 — зомби нет, -1 — ошибка */
int model_zombie_reap(WaitResult* out);

/* Корректное завершение программы: убирает оставшихся зомби */
void model_cleanup(void);

#endif
