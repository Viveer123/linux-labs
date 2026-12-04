/* Модель: генерация массива и многопоточное суммирование (pthread).
   Вывода на экран нет — печатью занимается View (MVC/SRP). */
#include <stdlib.h>
#include <time.h>
#include <errno.h>
#include <unistd.h>
#include <pthread.h>
#include <sys/resource.h>
#include <sys/syscall.h>
#include "model.h"

static int* arr = NULL;
static size_t arr_size = 0;
static long long total = 0;                          /* общая сумма */
static pthread_mutex_t total_mutex = PTHREAD_MUTEX_INITIALIZER; /* защита total */

/* Аргумент одного потока: свой диапазон и место для результата */
typedef struct {
    size_t start, end;
    int niceval;
    long long partial;
    int nice_applied;
} WorkerArg;

static double now_ms(void){
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec * 1000.0 + ts.tv_nsec / 1e6;
}

static void* worker(void* p){
    WorkerArg* a = (WorkerArg*)p;
    /* ДОБАВЛЕНО: уступчивость ПОТОКА. В Linux nice — свойство отдельной задачи,
       поэтому меняем его через setpriority() по TID (syscall SYS_gettid),
       а не через nice() — тот менял бы уступчивость всего процесса */
    id_t tid = (id_t)syscall(SYS_gettid);
    if(a->niceval > 0) setpriority(PRIO_PROCESS, tid, a->niceval);
    errno = 0;
    long cur = getpriority(PRIO_PROCESS, tid);
    a->nice_applied = (cur == -1 && errno) ? -100 : (int)cur;

    /* Асинхронно считаем сумму своей части (локальная переменная — без гонки) */
    long long s = 0;
    for(size_t i = a->start; i < a->end; i++) s += arr[i];
    a->partial = s;

    /* Синхронизация: доступ к общей сумме только под mutex (защита от гонки) */
    pthread_mutex_lock(&total_mutex);
    total += s;
    pthread_mutex_unlock(&total_mutex);
    return NULL;
}

int model_init(size_t size){
    arr = malloc(size * sizeof(int));
    if(!arr) return -1;
    arr_size = size;
    srand((unsigned)time(NULL));
    for(size_t i = 0; i < size; i++) arr[i] = rand() % 10;
    return 0;
}

int model_run(int nthreads, int niceval, SumResult* out){
    if(!arr || nthreads < 1 || nthreads > MAX_THREADS) return -1;
    total = 0;
    pthread_t tids[MAX_THREADS];
    WorkerArg args[MAX_THREADS];
    size_t chunk = arr_size / (size_t)nthreads;

    double t0 = now_ms();
    int created = 0;
    for(int i = 0; i < nthreads; i++){
        args[i].start = chunk * (size_t)i;
        /* остаток от деления достаётся последнему потоку */
        args[i].end = (i == nthreads - 1) ? arr_size : chunk * (size_t)(i + 1);
        args[i].niceval = niceval;
        args[i].partial = 0;
        args[i].nice_applied = -100;
        if(pthread_create(&tids[i], NULL, worker, &args[i]) != 0) break;
        created++;
    }
    /* Синхронизация завершения: ждём все созданные потоки */
    for(int i = 0; i < created; i++) pthread_join(tids[i], NULL);
    double t1 = now_ms();
    if(created != nthreads) return -1;

    /* Контрольный однопоточный расчёт для проверки и сравнения времени */
    long long serial = 0;
    for(size_t i = 0; i < arr_size; i++) serial += arr[i];
    double t2 = now_ms();

    out->size = arr_size;
    out->nthreads = nthreads;
    out->nice_requested = niceval;
    for(int i = 0; i < nthreads; i++){
        out->partials[i] = args[i].partial;
        out->nice_applied[i] = args[i].nice_applied;
    }
    out->total_parallel = total;
    out->total_serial = serial;
    out->ms_parallel = t1 - t0;
    out->ms_serial = t2 - t1;
    return 0;
}

void model_cleanup(void){
    free(arr);
    arr = NULL;
    arr_size = 0;
    pthread_mutex_destroy(&total_mutex);
}
