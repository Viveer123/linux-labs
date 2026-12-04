#ifndef VIEW_H
#define VIEW_H

#include "model.h"

/* Печатает главное меню приложения */
void view_menu(void);
/* Печатает приглашение к вводу (без перевода строки) */
void view_ask(const char* s);
/* Печатает произвольное сообщение с переводом строки */
void view_msg(const char* s);
/* Печатает таблицу результатов: частичные суммы, nice потоков, итоги, время */
void view_result(const SumResult* r);
/* Прощальное сообщение при корректном выходе */
void view_bye(void);

#endif
