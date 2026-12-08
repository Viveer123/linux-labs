#ifndef THREAD_WORKER_H
#define THREAD_WORKER_H

#include <stddef.h>
#include <pthread.h>

// Параметры вычислительного потока.
typedef struct {
    double x_min;
    double x_max;
    size_t iterations;
    size_t start;
    size_t end;
    double *results;
    pthread_mutex_t *mutex;
} ThreadData;

void *thread_worker(void *arg);

#endif
