/* Контроллер: интерпретирует действия пользователя, связывает Model и View. */
#include <stdio.h>
#include <stdlib.h>
#include "controller.h"
#include "model.h"
#include "view.h"

/* ИЗМЕНЕНО: безопасный ввод fgets+strtol; def — значение по умолчанию,
   -1 при EOF (сигнал к корректному выходу) */
static int ask_int(const char* prompt, int def){
    view_ask(prompt);
    char buf[64];
    if(!fgets(buf, sizeof buf, stdin)) return -1;
    char* end;
    long v = strtol(buf, &end, 10);
    if(end == buf) return def; /* пустая строка — значение по умолчанию */
    return (int)v;
}

void controller_run(void){
    if(model_init(ARRAY_SIZE) != 0){
        view_msg("Не удалось выделить память под массив");
        return;
    }
    view_msg("Массив из 10 000 000 чисел (0..9) сгенерирован.");
    for(;;){
        view_menu();
        int c = ask_int("Выбор: ", 0);
        if(c <= 0) break; /* 0 или EOF — корректный выход */
        if(c != 1){ view_msg("Неизвестный пункт меню"); continue; }

        int n = ask_int("Число потоков (1..16): ", 4);
        if(n < 1 || n > MAX_THREADS){ view_msg("Допустимо 1..16"); continue; }
        int nv = ask_int("Уступчивость потоков (0..19): ", 0);
        if(nv < 0 || nv > 19){ view_msg("Допустимо 0..19"); continue; }

        SumResult r;
        if(model_run(n, nv, &r) == 0) view_result(&r);
        else view_msg("Ошибка вычисления (не удалось создать потоки)");
    }
    model_cleanup();
    view_bye();
}
