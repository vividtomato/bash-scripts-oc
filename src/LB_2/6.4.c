//Программа для изучения наследования дескрипторов, обработчиков и политики при использовании clone()

#define _GNU_SOURCE
#include <stdio.h>
#include <sched.h>
#include <unistd.h>
#include <sys/wait.h>
#include <fcntl.h>
#include <stdlib.h>
#include <signal.h>
#include <sys/resource.h>

#define STACK_SIZE (1024 * 1024)

void sig_handler(int sig) {
    printf("PID %d caught SIGUSR1\n", getpid());
}

int child_func(void *arg) {
    int *fd = (int *)arg;
    write(*fd, "Child wrote via shared fd\n", 26);
    printf("Child PID=%d, nice=%d, policy=%d\n", 
           getpid(), 
           getpriority(PRIO_PROCESS, 0),
           sched_getscheduler(0));
    raise(SIGUSR1);
    return 0;
}

int main() {
    int fd = open("clone_test.txt", O_CREAT|O_RDWR, 0644);
    nice(5);
    struct sched_param param = {0};
    sched_setscheduler(0, SCHED_OTHER, &param);
    signal(SIGUSR1, sig_handler);
    
    char *stack = malloc(STACK_SIZE);
    pid_t pid = clone(child_func, stack + STACK_SIZE, 
                     CLONE_FILES | CLONE_SIGHAND | CLONE_VM | SIGCHLD, 
                     &fd);
    
    sleep(1);
    lseek(fd, 0, SEEK_SET);
    char buf[100];
    read(fd, buf, 100);
    printf("Parent read: %s", buf);
    
    close(fd);
    free(stack);
    return 0;
}
