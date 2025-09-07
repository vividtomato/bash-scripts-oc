//Программа с отслеживанием состояния порожденных потомков через функцию waitpid()

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <signal.h>

void child_process(int id) {
    printf("Child process %d (PID: %d) started.\n", id, getpid());
    sleep(id * 2);
    printf("Child process %d (PID: %d) finished.\n", id, getpid());
    exit(0);
}

int main() {
    pid_t pids[3];
    int status;

    for (int i = 0; i < 3; i++) {
        pids[i] = fork();
        if (pids[i] == 0) {
            child_process(i + 1);
        }
    }

    pid_t terminated_pid = waitpid(pids[1], &status, 0);
    if (terminated_pid == pids[1]) {
        if (WIFEXITED(status)) {
            printf("Child process %d exited with status: %d\n", terminated_pid, WEXITSTATUS(status));
        } else if (WIFSIGNALED(status)) {
            printf("Child process %d killed by signal: %d\n", terminated_pid, WTERMSIG(status));
        }
    }

    for (int i = 0; i < 3; i++) {
        if (pids[i] != pids[1]) {
            waitpid(pids[i], &status, 0);
        }
    }

    printf("All child processes have finished.\n");
    return 0;
}
