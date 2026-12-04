#ifndef MODEL_H
#define MODEL_H

#include <stddef.h>

#define MAX_THREADS 16
#define ARRAY_SIZE  10000000

/* Результат параллельного суммирования массива (вариант 1 задания 2) */
typedef struct {
    size_t size;                      /* размер массива */
    int nthreads;                     /* число потоков */
    int nice_requested;               /* запрошенная уступчивость потоков */
    long long partials[MAX_THREADS];  /* частичная сумма каждого потока */
    int nice_applied[MAX_THREADS];    /* фактическая уступчивость каждого потока */
    long long total_parallel;         /* общая сумма (собрана под mutex) */
    long long total_serial;           /* контрольная сумма в один поток */
    double ms_parallel;               /* время параллельного варианта, мс */
    double ms_serial;                 /* время однопоточного варианта, мс */
} SumResult;

/* Выделяет массив size элементов и заполняет случайными числами 0..9.
   Возвращает 0 при успехе, -1 при ошибке памяти */
int model_init(size_t size);

/* Делит массив на nthreads частей, считает сумму в потоках (mutex защищает
   общую переменную), каждому потоку задаёт уступчивость niceval (0..19).
   Дополнительно считает контрольную сумму одним потоком и замеряет время.
   Возвращает 0 при успехе, -1 при ошибке */
int model_run(int nthreads, int niceval, SumResult* out);

/* Освобождает память массива и уничтожает mutex (корректный выход) */
void model_cleanup(void);

#endif
