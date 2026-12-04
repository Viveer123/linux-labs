#ifndef CONTROLLER_H
#define CONTROLLER_H

/* Главный цикл приложения: меню (View) -> ввод параметров -> расчёт (Model)
   -> вывод результата (View). Выход по 0/EOF с корректной очисткой ресурсов. */
void controller_run(void);

#endif
