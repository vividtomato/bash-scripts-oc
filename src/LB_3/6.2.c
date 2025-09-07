//Программа с использованием FIFO

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/wait.h>
#include <sys/stat.h>

#define FIFO "/tmp/fifo"
#define BUF 100

int main() {
    if (mkfifo(FIFO, 0666) == -1) {
        perror("mkfifo");
        return 1;
    }

    pid_t pid = fork();
    if (pid < 0) {
        perror("fork");
        return 1;
    }

    if (pid == 0) {
        char buf[BUF];
        int fd = open(FIFO, O_RDONLY);
        read(fd, buf, BUF);
        printf("Child got: %s", buf);
        close(fd);
    } else {
        int fd = open(FIFO, O_WRONLY);
        write(fd, "Write message\n", 15);
        close(fd);
        wait(NULL);
        unlink(FIFO);
    }

    return 0;
}

