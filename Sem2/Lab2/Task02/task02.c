/* task02.c — ЛР #22, задание 2, листинг 22.5 (execve1.c)
 * Образ текущего процесса заменяется программой uname -a.
 */
#include <stdio.h>
#include <unistd.h>
#include <errno.h>          /* расшифровка кода ошибки */
#include <string.h>         /* для strerror() */

extern char **environ;

int main(void)
{
    char *uname_args[] = { "uname", "-a", NULL };

    /* ИЗМЕНЕНО: показываем PID до передачи управления */
    printf("task02: мой PID = %d, запускаю uname -a через execve()\n", getpid());
    fflush(stdout);         /* ИЗМЕНЕНО: иначе буфер потеряется при execve() */

    execve("/bin/uname", uname_args, environ);

    /* Сюда попадаем только при ошибке: успешный execve() не возвращает управления.
     * ИЗМЕНЕНО: убрана избыточная проверка if (... == -1) */
    fprintf(stderr, "execve error: %s\n", strerror(errno));
    return 1;
}
