//Программа с псевдораспараллеливанием вычислений посредством порождения процесса-потомка, однократные вычисления

#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>

int main() {
    pid_t pid = fork();
    int result = 0;
    int check = 0;
    
    if(pid == -1) {
        perror("Failed to fork");
        exit(1);
    }
    if (pid == 0) {
        printf("Child: PID = %d, PPID = %d\n", getpid(), getppid());
        for (int i = 0; i < 128; i++) {
            result += i;
        }
        check += 3;
        printf("Child: Sum = %d, check = %d\n", result, check);
    } else {
        printf("Parent: PID = %d, Child PID = %d, PPID = %d\n", getpid(), pid, getppid());
        for (int i = 0; i < 128; i++) {
            result -= i;
        }
        check += 1;
        printf("Parent: Sum = %d, check = %d\n", result, check);
    }

    printf("Process %d: Finished\n", getpid());
    return 0;
}
