#ifndef VIEW_H
#define VIEW_H

#include <sys/types.h>
#include "model.h"

/* Печатает главное меню приложения */
void view_menu(void);
/* Печатает результат демо fork() (PID/PPID и значения a) */
void view_pdata(const PdataResult* r);
/* Печатает результат wait(): код возврата или сигнал */
void view_wait(const WaitResult* r);
/* Печатает результат waitpid()+WNOHANG: число опросов и статус */
void view_waitpid(const WaitpidResult* r);
/* Печатает результат nice(): была/стала уступчивость */
void view_nice(const NiceResult* r);
/* Сообщает о созданном зомби и подсказывает команду ps */
void view_zombie_created(pid_t pid);
/* Сообщает, что зомби «похоронен» */
void view_zombie_reaped(const WaitResult* r);
/* Печатает произвольное сообщение с переводом строки */
void view_msg(const char* s);
/* Печатает приглашение к вводу (без перевода строки) */
void view_ask(const char* s);
/* Прощальное сообщение при корректном выходе */
void view_bye(void);

#endif
