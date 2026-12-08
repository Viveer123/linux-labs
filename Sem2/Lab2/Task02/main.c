#define _POSIX_C_SOURCE 199309L

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <pthread.h>
#include <time.h>

#include "thread_worker.h"
#include "file_handler.h"

#define THREAD_COUNT 4
#define OUTPUT_FILE "funtion_data.txt"

// Главная функция управляет вводом, потоками и сохранением результатов.
int main(void) {
    double x_min, x_max;
    size_t iterations;

    printf("Enter minimum value of x: ");
    if (scanf("%lf", &x_min) != 1 || !isfinite(x_min)) {
        fprintf(stderr, "Invalid minimum value\n");
        return 1;
    }

    printf("Enter maximum value of x: ");
    if (scanf("%lf", &x_max) != 1 || !isfinite(x_max)) {
        fprintf(stderr, "Invalid maximum value\n");
        return 1;
    }

    if (x_min >= x_max) {
        fprintf(stderr, "Error: x_min must be less than x_max\n");
        return 1;
    }

    printf("Enter number of iterations: ");
    if (scanf("%zu", &iterations) != 1 ||
        iterations < 2 || iterations > 10000000) {
        fprintf(stderr, "Iterations must be between 2 and 10000000\n");
        return 1;
    }

    double *results = malloc(iterations * sizeof(double));
    if (results == NULL) {
        perror("Memory allocation error");
        return 1;
    }

    pthread_t threads[THREAD_COUNT];
    ThreadData thread_data[THREAD_COUNT];
    pthread_mutex_t results_mutex;

    if (pthread_mutex_init(&results_mutex, NULL) != 0) {
        fprintf(stderr, "Mutex initialization error\n");
        free(results);
        return 1;
    }

    struct timespec start, end;

    if (clock_gettime(CLOCK_MONOTONIC, &start) != 0) {
        perror("clock_gettime");
        free(results);
        return 1;
    }

    size_t created = 0;
    size_t chunk = iterations / THREAD_COUNT;

    // Распределяем вычисления между четырьмя потоками.
    for (size_t i = 0; i < THREAD_COUNT; i++) {
        thread_data[i].x_min = x_min;
        thread_data[i].x_max = x_max;
        thread_data[i].iterations = iterations;
        thread_data[i].start = i * chunk;
        thread_data[i].end =
            (i == THREAD_COUNT - 1) ? iterations : (i + 1) * chunk;
        thread_data[i].results = results;
        thread_data[i].mutex = &results_mutex;

        int error = pthread_create(
            &threads[i], NULL, thread_worker, &thread_data[i]
        );

        if (error != 0) {
            fprintf(stderr, "Cannot create thread %zu: %d\n", i, error);
            break;
        }

        created++;
    }

    // Дожидаемся завершения всех успешно созданных потоков.
    for (size_t i = 0; i < created; i++) {
        pthread_join(threads[i], NULL);
    }

    pthread_mutex_destroy(&results_mutex);

    if (created != THREAD_COUNT) {
        free(results);
        return 1;
    }

    // Сохраняем результаты после окончания всех вычислений.
    if (save_results(OUTPUT_FILE, x_min, x_max,
                     iterations, results) != 0) {
        free(results);
        return 1;
    }

    if (clock_gettime(CLOCK_MONOTONIC, &end) != 0) {
        perror("clock_gettime");
        free(results);
        return 1;
    }

    double elapsed_time =
        (end.tv_sec - start.tv_sec) +
        (end.tv_nsec - start.tv_nsec) / 1000000000.0;

    printf("\nCalculation completed successfully!\n");
    printf("Function: y = sin(5x + 1) - cos(x)\n");
    printf("X range: %.4f ... %.4f\n", x_min, x_max);
    printf("Number of iterations: %zu\n", iterations);
    printf("Number of threads: %d\n", THREAD_COUNT);
    printf("Data saved to %s\n", OUTPUT_FILE);
    printf("Execution time: %.9f seconds\n", elapsed_time);

    free(results);
    return 0;
}
