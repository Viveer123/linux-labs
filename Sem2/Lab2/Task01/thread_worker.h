#ifndef THREAD_WORKER_H
#define THREAD_WORKER_H

#include <stddef.h>

// Параметры вычислительного потока.
typedef struct {
    double x_min;
    double x_max;
    size_t iterations;
    size_t start;
    size_t end;
    double *results;
} ThreadData;

// Функция, выполняемая отдельным потоком.
void *thread_worker(void *arg);

#endif
