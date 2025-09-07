#define TRACEPOINT_CREATE_PROBES
#define TRACEPOINT_DEFINE
#include "fd-tracing.h"
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <string.h>

#define FIFO_PATH "/tmp/myfifo"
#define BUF_SIZE 100

int main() {
    if (mkfifo(FIFO_PATH, 0666) == -1) {
        perror("mkfifo");
        return 1;
    }
    tracepoint(fd_tracing, fifo_created, FIFO_PATH, getpid(), 0666);

    pid_t pid = fork();
    if (pid < 0) {
        perror("fork");
        return 1;
    }

    if (pid == 0) {
        int fd = open(FIFO_PATH, O_RDONLY);
        tracepoint(fd_tracing, fd_opened, fd, FIFO_PATH, O_RDONLY, getpid());
        
        char buf[BUF_SIZE];
        ssize_t bytes = read(fd, buf, BUF_SIZE);
        tracepoint(fd_tracing, data_transferred, fd, getpid(), "read", bytes);
        
        printf("Child received: %.*s\n", (int)bytes, buf);
        
        close(fd);
        tracepoint(fd_tracing, fd_closed, fd, getpid(), "fifo");
    } else {
        int fd = open(FIFO_PATH, O_WRONLY);
        tracepoint(fd_tracing, fd_opened, fd, FIFO_PATH, O_WRONLY, getpid());
        
        const char* msg = "Test fifo message";
        ssize_t written = write(fd, msg, strlen(msg)+1);
        tracepoint(fd_tracing, data_transferred, fd, getpid(), "write", written);
        
        close(fd);
        tracepoint(fd_tracing, fd_closed, fd, getpid(), "fifo");
        wait(NULL);
        unlink(FIFO_PATH);
    }

    return 0;
}
