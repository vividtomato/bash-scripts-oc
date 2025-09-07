//Программа с использованием pipe

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

#define BUF 100

int main() {
    int fd[2];
    char buf[BUF];

    if (pipe(fd) == -1) {
        perror("pipe");
        return 1;
    }

    pid_t pid = fork();
    if (pid < 0) {
        perror("fork");
        return 1;
    }

    if (pid == 0) {
        close(fd[1]);
        read(fd[0], buf, BUF);
        printf("Child got: %s", buf);
        close(fd[0]);
    } else {
        close(fd[0]);
        write(fd[1], "Write message\n", 15);
        close(fd[1]);
        wait(NULL);
    }

    return 0;
}

