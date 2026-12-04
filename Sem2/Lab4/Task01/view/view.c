/* Представление: только вывод информации пользователю (MVC). */
#include <stdio.h>
#include "view.h"

void view_menu(void){
    printf("\n===== ЛР24 / Задание 1: процессы (MVC) =====\n");
    printf("1 — fork(): независимые копии данных + PID/PPID\n");
    printf("2 — wait(): запуск ls и разбор кода возврата\n");
    printf("3 — waitpid()+WNOHANG: неблокирующее ожидание (~5 c)\n");
    printf("4 — nice(): повысить уступчивость процесса на 5\n");
    printf("5 — создать процесс-зомби\n");
    printf("6 — «похоронить» зомби через waitpid()\n");
    printf("0 — выход\n");
    printf("Выбор: ");
    fflush(stdout);
}

void view_pdata(const PdataResult* r){
    printf("Родитель PID=%d PPID=%d, потомок PID=%d\n",
           (int)r->parent_pid, (int)r->parent_ppid, (int)r->child_pid);
    printf("a родителя = %d, a потомка = %d (копии данных независимы)\n",
           r->parent_a, r->child_a);
}

void view_wait(const WaitResult* r){
    if(r->exited_ok)
        printf("Потомок PID=%d завершился сам, код=%d\n", (int)r->child_pid, r->exit_code);
    else if(r->signaled)
        printf("Потомок PID=%d убит сигналом %d\n", (int)r->child_pid, r->term_signal);
}

void view_waitpid(const WaitpidResult* r){
    printf("Потомок PID=%d: холостых опросов WNOHANG=%d\n", (int)r->child_pid, r->polls);
    if(r->exited_ok)      printf("Завершился сам, код=%d\n", r->exit_code);
    else if(r->signaled)  printf("Убит сигналом\n");
}

void view_nice(const NiceResult* r){
    if(r->ok) printf("Уступчивость: была %d, стала %d\n", r->old_nice, r->new_nice);
    else      printf("Не удалось изменить уступчивость\n");
}

void view_zombie_created(pid_t pid){
    printf("Создан зомби PID=%d. Проверьте во втором терминале: ps -l | grep defunct\n", (int)pid);
    printf("Затем выберите пункт 6, чтобы «похоронить» его.\n");
}

void view_zombie_reaped(const WaitResult* r){
    printf("Зомби PID=%d похоронен, код=%d\n", (int)r->child_pid, r->exit_code);
}

void view_msg(const char* s){ printf("%s\n", s); }
void view_ask(const char* s){ printf("%s", s); fflush(stdout); }
void view_bye(void){ printf("Выход: потомки дождались, ресурсы освобождены. Пока!\n"); }
