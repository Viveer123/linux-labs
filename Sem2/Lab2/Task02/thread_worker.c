#include "thread_worker.h"
#include "function.h"

// Поток вычисляет свой диапазон элементов массива.
// Запись результата защищена мьютексом.
void *thread_worker(void *arg) {
    ThreadData *data = (ThreadData *)arg;

    for (size_t i = data->start; i < data->end; i++) {
        double x = data->x_min +
            (data->x_max - data->x_min) *
            (double)i / (double)(data->iterations - 1);

        double result = calculate_function(x);

        pthread_mutex_lock(data->mutex);
        data->results[i] = result;
        pthread_mutex_unlock(data->mutex);
    }

    return NULL;
}
