//Программа-потомок для демонстрации обработки сигнала

#include <stdio.h>
#include <unistd.h>
#include <signal.h>
#include <stdlib.h>

void handler(int sig) {
    printf("Son3 (PID: %d) received SIGUSR1, handling it\n", getpid());
    exit(0);
}

int main() {
    signal(SIGUSR1, handler);
    printf("Son3 (PID: %d) started, will handle SIGUSR1\n", getpid());
    while (1) {
        sleep(1);
    }
    return 0;
}
