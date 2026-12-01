#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <errno.h>

struct service {
    const char *name;
    char *const *args;
};

pid_t start_service(const struct service *service)
{
    pid_t pid = fork();

    if (pid == -1) {
        perror("fork");
        return -1;
    }

    if (pid == 0) {
        printf("Starting: %s (PID=%d)\n", service->name, getpid());
        fflush(stdout);

        execvp(service->args[0], service->args);

        perror(service->args[0]);
        _exit(127);
    }

    printf("Parent: started %s, child PID=%d\n", service->name, pid);
    return pid;
}

int main(void)
{
    char *calendar_args[] = {"cal", NULL};
    char *browser_args[] = {
    "explorer.exe", "https://www.google.com", NULL
    };
    char *explorer_args[] = {"explorer.exe", ".", NULL};
    char *editor_args[] = {"nano", "editor-demo.txt", NULL};

    struct service services[] = {
        {"Linux calendar", calendar_args},
        {"Web browser", browser_args},
        {"Windows file explorer", explorer_args},
        {"Nano text editor", editor_args}
    };

    const int service_count =
        sizeof(services) / sizeof(services[0]);

    pid_t child_pids[4];
    int started = 0;

    printf("Microservices launcher\n");
    printf("Parent PID: %d\n\n", getpid());

    for (int i = 0; i < service_count; i++) {
        pid_t pid = start_service(&services[i]);

        if (pid != -1) {
            child_pids[started++] = pid;
        }
    }

    printf("\nParent: waiting for child processes...\n");

    for (int i = 0; i < started; i++) {
        int status;
        pid_t result;

        do {
            result = waitpid(child_pids[i], &status, 0);
        } while (result == -1 && errno == EINTR);

        if (result == -1) {
            perror("waitpid");
            continue;
        }

        if (WIFEXITED(status)) {
            printf("Child PID=%d finished with code %d\n",
                   result, WEXITSTATUS(status));
        } else if (WIFSIGNALED(status)) {
            printf("Child PID=%d terminated by signal %d\n",
                   result, WTERMSIG(status));
        }
    }

    printf("\nAll child processes have finished.\n");
    return 0;
}
