#include <stdio.h>
#include "file_handler.h"

// Запись результатов выполняет главный поток после завершения вычислений.
int save_results(const char *filename,
                 double x_min,
                 double x_max,
                 size_t iterations,
                 const double *results) {
    FILE *file = fopen(filename, "w");

    if (file == NULL) {
        perror("Cannot create result file");
        return -1;
    }

    for (size_t i = 0; i < iterations; i++) {
        double x = x_min +
            (x_max - x_min) * (double)i / (double)(iterations - 1);

        if (fprintf(file, "%.10f %.10f\n", x, results[i]) < 0) {
            fprintf(stderr, "Error writing results\n");
            fclose(file);
            return -1;
        }
    }

    if (fclose(file) != 0) {
        perror("Error closing result file");
        return -1;
    }

    return 0;
}
