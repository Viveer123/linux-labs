/* task02_execve2.c — ЛР #22, задание 2, листинг 22.6 (execve2.c)
 * Программа работает в том же процессе, окружение можно подменить,
 * argv[0] может быть любым.
 */
#include <stdio.h>
#include <unistd.h>
#include <errno.h>          /* ИЗМЕНЕНО */
#include <string.h>         /* ИЗМЕНЕНО */

int main(void)
{
    char *newprog_args[] = { "Tee-hee!", "new-prog_arg1", "newprog_arg2", NULL };
    char *newprog_envp[] = { "USER=abrakadabra", "HOME=/home/abrakadabra", NULL };

    printf("Old PID: %d\n", getpid());
    fflush(stdout);         /* ИЗМЕНЕНО: сброс буфера перед заменой образа */

    /* ИЗМЕНЕНО: ./newprog -> ./task02_newprog (имя по структуре репозитория) */
    execve("./task02_newprog", newprog_args, newprog_envp);

    fprintf(stderr, "execve error: %s\n", strerror(errno));
    return 1;
}
