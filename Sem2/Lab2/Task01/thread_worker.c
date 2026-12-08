#include "thread_worker.h"
#include "function.h"

// Каждый поток вычисляет свой диапазон элементов массива.
// Потоки не используют mutex и не обращаются к одним индексам.
void *thread_worker(void *arg) {
    ThreadData *data = (ThreadData *)arg;

    for (size_t i = data->start; i < data->end; i++) {
        double x = data->x_min +
            (data->x_max - data->x_min) *
            (double)i / (double)(data->iterations - 1);

        data->results[i] = calculate_function(x);
    }

    return NULL;
}
