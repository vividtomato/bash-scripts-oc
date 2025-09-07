//Программа, создающая процессы с использованием различных функций семейства exec() с разными параметрами

#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>

int main() {
    pid_t child_pid;

    char *echo_args[] = {"echo", "Echo successfully used", NULL};
    char *ls_args[] = {"ls", "-l", NULL};
    char *env_args[] = {"env", NULL};

    char *custom_env[] = {"CUSTOM_ENV=111", NULL};

    child_pid = fork();

    if (child_pid == -1) {
        perror("fork");
        exit(1);
    }

    if (child_pid == 0) {
        sleep(1);
        printf("Using execv():\n");
        execv("/bin/echo", echo_args);
        perror("execv failed");
        exit(1);
    }

    child_pid = fork();

    if (child_pid == -1) {
        perror("fork");
        exit(1);
    }

    if (child_pid == 0) {
        sleep(2);
        printf("Using execvp():\n");
        execvp("ls", ls_args);
        perror("execvp failed");
        exit(1);
    }

    child_pid = fork();

    if (child_pid == -1) {
        perror("fork");
        exit(1);
    }

    if (child_pid == 0) {
        sleep(3);
        printf("Using execve():\n");
        execve("/usr/bin/env", env_args, custom_env);
        perror("execve failed");
        exit(1);
    }

    printf("Parent: All child processes started\n");
    return 0;
}
