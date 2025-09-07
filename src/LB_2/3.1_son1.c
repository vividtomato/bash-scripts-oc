//Программа-потомок для демонстрации стандартной реакции на сигнал

#include <stdio.h>
#include <unistd.h>

int main() {
    printf("Son1 (PID: %d) started, default reaction to SIGUSR1\n", getpid());
    while (1) {
        sleep(1);
    }
    return 0;
}
