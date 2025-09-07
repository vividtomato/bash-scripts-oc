#define TRACEPOINT_CREATE_PROBES
#define TRACEPOINT_DEFINE
#include "fd-tracing.h"
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <string.h>

#define BUF_SIZE 100

int main() {
    int fd[2];
    char buf[BUF_SIZE];
    
    if (pipe(fd) == -1) {
        perror("pipe");
        return 1;
    }
    tracepoint(fd_tracing, pipe_created, fd[0], fd[1], getpid());

    pid_t pid = fork();
    if (pid < 0) {
        perror("fork");
        return 1;
    }

    if (pid == 0) {
        close(fd[1]);
        tracepoint(fd_tracing, fd_closed, fd[1], getpid(), "pipe write end");
        
        ssize_t bytes = read(fd[0], buf, BUF_SIZE);
        tracepoint(fd_tracing, data_transferred, fd[0], getpid(), "read", bytes);
        
        printf("Child received: %.*s\n", (int)bytes, buf);
        
        close(fd[0]);
        tracepoint(fd_tracing, fd_closed, fd[0], getpid(), "pipe read end");
    } else {
        close(fd[0]);
        tracepoint(fd_tracing, fd_closed, fd[0], getpid(), "pipe read end");
        
        const char* msg = "Test pipe message";
        ssize_t written = write(fd[1], msg, strlen(msg)+1);
        tracepoint(fd_tracing, data_transferred, fd[1], getpid(), "write", written);
        
        close(fd[1]);
        tracepoint(fd_tracing, fd_closed, fd[1], getpid(), "pipe write end");
        wait(NULL);
    }

    return 0;
}
