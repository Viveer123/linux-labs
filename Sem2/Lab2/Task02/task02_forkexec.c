/* task02_forkexec.c — ЛР #22, листинг 22.9 (forkexec1.c), РАСШИРЕН
 * Многозадачность "во всей красе": родитель + 3 потомка (sleep, своя программа, ps).
 */
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/wait.h>       /* ИЗМЕНЕНО: waitpid() */

extern char **environ;

int main(void)
{
    char ppid_str[16];
    pid_t p1, p2, p3, done;
    int status, i;

    snprintf(ppid_str, sizeof(ppid_str), "%d", getpid());

    char *sleep_args[] = { "sleep", "5", NULL };
    char *own_args[]   = { "task02_newprog", "--hold", NULL };
    /* ИЗМЕНЕНО: ps показывает только наших потомков */
    char *ps_args[]    = { "ps", "-o", "pid,ppid,stat,cmd", "--ppid", ppid_str, NULL };

    printf("I'm parent with PID=%d\n", getpid());
    fflush(stdout);

    /* потомок 1: sleep 5 */
    p1 = fork();
    if (p1 == -1) { perror("fork"); return 1; }
    if (p1 == 0) {
        execve("/bin/sleep", sleep_args, environ);
        fprintf(stderr, "execve error: %s\n", strerror(errno));
        _exit(127);
    }
    /* ИЗМЕНЕНО (упражнение 2): ветка else убрана как избыточная —
     * после успешного execve() код ниже выполняет только родитель */

    /* потомок 2: наша программа, задержится на 5 с (--hold) */
    p2 = fork();
    if (p2 == -1) { perror("fork"); return 1; }
    if (p2 == 0) {
        execve("./task02_newprog", own_args, environ);
        fprintf(stderr, "execve error: %s\n", strerror(errno));
        _exit(127);
    }

    sleep(1);               /* даём потомкам поработать */

    /* потомок 3: ps — снимок дерева наших процессов */
    p3 = fork();
    if (p3 == -1) { perror("fork"); return 1; }
    if (p3 == 0) {
        execve("/bin/ps", ps_args, environ);
        fprintf(stderr, "execve error: %s\n", strerror(errno));
        _exit(127);
    }

    /* родитель продолжает работать параллельно с потомками */
    for (i = 1; i <= 3; i++) {
        printf("parent %d: работаю, шаг %d\n", getpid(), i);
        fflush(stdout);
        sleep(1);
    }

    /* ИЗМЕНЕНО: собираем коды завершения всех потомков (чтобы не было зомби) */
    while ((done = waitpid(-1, &status, 0)) > 0)
        printf("parent: потомок %d завершён, код %d\n",
               done, WIFEXITED(status) ? WEXITSTATUS(status) : -1);

    printf("parent %d: все потомки завершены\n", getpid());
    return 0;
}
