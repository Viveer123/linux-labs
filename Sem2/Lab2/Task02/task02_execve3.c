/* task02_execve3.c — ЛР #22, задание 2, листинг 22.8 (execve3.c), 
 * БЫЛО:  execve("/usr/bin/env", env_args, NULL) — печать пустого окружения.
 * СТАЛО: запуск "микросервисов" в отдельных процессах:
 *        своя программа (пустое окружение), редактор nano, проводник mc, браузер.
 */
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/wait.h>       /* ИЗМЕНЕНО: waitpid() */

extern char **environ;

/* ИЗМЕНЕНО: обёртка fork() + execve() + waitpid() вместо одиночного execve() */
static void launch(const char *title, const char *path,
                   char *const argv[], char *const envp[])
{
    int status = 0;
    pid_t pid;

    if (access(path, X_OK) != 0) {   /* ИЗМЕНЕНО: программы нет — пропускаем */
        printf("[пропуск] %s: %s не найден\n\n", title, path);
        return;
    }

    fflush(stdout);                  /* чтобы буфер не задвоился в потомке */
    pid = fork();
    if (pid == -1) { perror("fork"); return; }

    if (pid == 0) {                  /* потомок */
        execve(path, argv, envp);
        fprintf(stderr, "execve(%s): %s\n", path, strerror(errno));
        _exit(127);
    }

    /* родитель; ветка else не нужна — после execve() управления нет */
    printf("[родитель %d] запустил %s -> PID %d\n", getpid(), title, pid);
    fflush(stdout);
    waitpid(pid, &status, 0);
    printf("[родитель] %s завершён, код выхода %d\n\n",
           title, WIFEXITED(status) ? WEXITSTATUS(status) : -1);
    fflush(stdout);
}

int main(void)
{
    printf("task02_execve3: PID родителя = %d\n\n", getpid());

    /* 1. Своя программа с ПУСТЫМ окружением — как в оригинальном листинге 22.8 */
    char *own_args[] = { "task02_newprog", "empty-env", NULL };
    launch("своя программа (пустое окружение)", "./task02_newprog", own_args, NULL);

    /* 2. Текстовый редактор. ВАЖНО: nano нужен TERM, поэтому environ, а не NULL */
    char *nano_args[] = { "nano", "task02_notes.txt", NULL };
    launch("редактор nano (выход Ctrl+X)", "/usr/bin/nano", nano_args, environ);

    /* 3. Проводник Midnight Commander (выход F10) */
    char *mc_args[] = { "mc", NULL };
    launch("проводник mc (выход F10)", "/usr/bin/mc", mc_args, environ);

    /* 4. Браузер: в WSL это wslview (открывает браузер Windows), иначе xdg-open */
    const char *browser = "/usr/bin/wslview";
    if (access(browser, X_OK) != 0)
        browser = "/usr/bin/xdg-open";
    char *browser_args[] = { "wslview", "https://github.com/Viveer123/linux-labs", NULL };
    launch("браузер", browser, browser_args, environ);

    printf("task02_execve3: все микросервисы отработали, родитель %d завершается\n",
           getpid());
    return 0;
}
