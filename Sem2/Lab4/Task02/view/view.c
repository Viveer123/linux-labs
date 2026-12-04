/* Представление: только вывод информации пользователю (MVC). */
#include <stdio.h>
#include "view.h"

void view_menu(void){
    printf("\n===== ЛР24 / Задание 2: сумма массива в потоках (MVC) =====\n");
    printf("1 — вычислить сумму массива в N потоков\n");
    printf("0 — выход\n");
    fflush(stdout);
}

void view_ask(const char* s){ printf("%s", s); fflush(stdout); }
void view_msg(const char* s){ printf("%s\n", s); }

void view_result(const SumResult* r){
    printf("\nМассив: %zu элементов, потоков: %d, запрошенная уступчивость: %d\n",
           r->size, r->nthreads, r->nice_requested);
    for(int i = 0; i < r->nthreads; i++)
        printf("  поток %2d: частичная сумма = %lld, фактический nice = %d\n",
               i + 1, r->partials[i], r->nice_applied[i]);
    printf("Итого параллельно (mutex): %lld за %.2f мс\n", r->total_parallel, r->ms_parallel);
    printf("Контроль в 1 поток:        %lld за %.2f мс\n", r->total_serial, r->ms_serial);
    printf("Совпадение результатов: %s\n",
           r->total_parallel == r->total_serial ? "ДА" : "НЕТ (гонка данных!)");
    if(r->ms_parallel > 0.0)
        printf("Ускорение: x%.2f\n", r->ms_serial / r->ms_parallel);
}

void view_bye(void){ printf("Выход: память освобождена, mutex уничтожен. Пока!\n"); }
