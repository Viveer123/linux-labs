/* Контроллер: интерпретирует действия пользователя и связывает Model и View. */
#include <stdio.h>
#include <stdlib.h>
#include "controller.h"
#include "model.h"
#include "view.h"

/* ИЗМЕНЕНО: безопасный ввод через fgets+strtol вместо scanf */
static int read_choice(void){
    char buf[64];
    if(!fgets(buf, sizeof buf, stdin)) return 0; /* EOF -> корректный выход */
    return (int)strtol(buf, NULL, 10);
}

void controller_run(void){
    for(;;){
        view_menu();
        switch(read_choice()){
        case 1: {
            PdataResult r;
            if(model_pdata_demo(&r) == 0) view_pdata(&r);
            else view_msg("Ошибка fork()");
            break;
        }
        case 2: {
            WaitResult r;
            view_msg("Запускаем ls . ...");
            if(model_wait_demo(".", &r) == 0) view_wait(&r);
            else view_msg("Ошибка fork()");
            break;
        }
        case 3: {
            WaitpidResult r;
            if(model_waitpid_demo(&r) == 0) view_waitpid(&r);
            else view_msg("Ошибка fork()");
            break;
        }
        case 4: {
            NiceResult r;
            model_nice_demo(5, &r);
            view_nice(&r);
            break;
        }
        case 5: {
            pid_t p = model_zombie_create();
            if(p > 0) view_zombie_created(p);
            else view_msg("Ошибка создания зомби");
            break;
        }
        case 6: {
            WaitResult r;
            int rc = model_zombie_reap(&r);
            if(rc == 1)       view_zombie_reaped(&r);
            else if(rc == 0)  view_msg("Зомби нет: сначала выполните пункт 5");
            else              view_msg("Ошибка waitpid()");
            break;
        }
        case 0:
            model_cleanup(); /* корректный выход: не оставляем зомби */
            view_bye();
            return;
        default:
            view_msg("Неизвестный пункт меню");
            break;
        }
    }
}
