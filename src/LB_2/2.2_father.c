// Программы родителя и потомка с размещением в разных файлах, родитель

#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>

int main() {
    printf("Father: PID = %d, PPID = %d\n", getpid(), getppid());

    pid_t pid = fork();

    if (pid == 0) {
        execl("./son", "son", NULL);
        perror("execl");
        exit(1);
    } else {
        system("ps -l > father_processes.txt");
    }

    printf("Father: Program finished\n");
    return 0;
}
