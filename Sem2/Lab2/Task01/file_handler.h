#ifndef FILE_HANDLER_H
#define FILE_HANDLER_H

#include <stddef.h>

// Сохраняет рассчитанные значения в текстовый файл.
int save_results(const char *filename,
                 double x_min,
                 double x_max,
                 size_t iterations,
                 const double *results);

#endif
