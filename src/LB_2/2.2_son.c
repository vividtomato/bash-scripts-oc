// Программы родителя и потомка с размещением в разных файлах, потомок

#include <stdio.h>
#include <unistd.h>

int main() {
    printf("Son: PID = %d, PPID = %d\n", getpid(), getppid());

    for (int i = 0; i < 3; i++) {
        printf("Son: Step %d\n", i);
        sleep(1);
    }

    printf("Son: Finished\n");
    return 0;
}
