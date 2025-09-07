//Программа с псевдораспараллеливанием вычислений посредством порождения процесса-потомка, длительный цикл

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

long cnt(int to) {
    long r = 0;
    for (int j = 0; j < to * 1000000; j++) {
        r += j;
    }
    return r;
}

int main() {
    pid_t pid = fork();
    long result = 0;
    int check = 0;

    if (pid == -1) {
        perror("Failed to fork");
        exit(1);
    }

    if (pid == 0) {
        printf("Child: PID = %d, PPID = %d\n", getpid(), getppid());
        for (int i = 0; i < 5; i++) { 
            result = cnt(10);
            check += 3;
            printf("Child: Iteration %d, Result = %ld, check = %d\n", i, result, check);
        }
    } else {
        // Родительский процесс
        printf("Parent: PID = %d, Child PID = %d, PPID = %d\n", getpid(), pid, getppid());
        for (int i = 0; i < 5; i++) { 
            result = cnt(10);
            check += 1;
            printf("Parent: Iteration %d, Result = %ld, check = %d\n", i, result, check);
        }
    }

    printf("Process %d: Finished\n", getpid());
    return 0;
}
