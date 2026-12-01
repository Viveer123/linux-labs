/* task02_newprog.c — ЛР #22, листинг 22.7 (newprog.c)
 * Печатает своё окружение, аргументы и PID.
 */
#include <stdio.h>
#include <string.h>         /* ИЗМЕНЕНО: для strcmp() */
#include <unistd.h>

extern char **environ;

int main(int argc, char **argv)
{
    int i;

    printf("ENVIRONMENT:\n");
    for (i = 0; environ[i] != NULL; i++)
        printf("environ[%d]=%s\n", i, environ[i]);
    if (i == 0)             /* ИЗМЕНЕНО: случай пустого окружения (execve с NULL) */
        printf("(окружение пустое — execve() получил NULL)\n");

    printf("ARGUMENTS:\n");
    for (i = 0; i < argc; i++)
        printf("argv[%d]=%s\n", i, argv[i]);

    /* ИЗМЕНЕНО: добавлен PPID, чтобы видеть родителя в дереве процессов */
    printf("New PID: %d, PPID: %d\n", getpid(), getppid());
    fflush(stdout);

    /* ИЗМЕНЕНО: ключ --hold — процесс живёт 5 с, его видно в ps */
    if (argc > 1 && strcmp(argv[1], "--hold") == 0)
        sleep(5);

    return 0;
}
