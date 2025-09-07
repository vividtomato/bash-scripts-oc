//Программа для проверки наследования обработки сигналов fork() и exec(), родитель

#include <stdio.h>
#include <unistd.h>
#include <signal.h>
#include <sys/wait.h>

void handler(int sig) {
    printf("PID %d: Catch %d\n", getpid(), sig);
}

int main() {
    signal(SIGUSR1, handler);
    signal(SIGUSR2, SIG_IGN);

    printf("Parent PID=%d\n", getpid());

    if (fork() == 0) {
        printf("Clild PID=%d before exec()\n", getpid());
        raise(SIGUSR1);
        raise(SIGUSR2); 
 
        execl("./child_6.3", "child_6.3", NULL);
        perror("exec");
        return 1;
    }

    wait(NULL);
    return 0;
}
