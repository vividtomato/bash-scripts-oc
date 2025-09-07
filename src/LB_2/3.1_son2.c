//Программа-потомок для демонстрации игнорирования сигнала

#include <stdio.h>
#include <unistd.h>
#include <signal.h>

int main() {
    signal(SIGUSR1, SIG_IGN);
    printf("Son2 (PID: %d) started, ignoring SIGUSR1\n", getpid());
    sleep(5);
    printf("Son2 (PID: %d) exiting\n", getpid());
    return 0;
}
