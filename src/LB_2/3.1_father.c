//Программа демонстрирует все возможные реакции процесса на поступление сигнала. Каждый потомок son1–son3 реагирует по-разному: по умолчанию, игнорирует, обрабатывает

#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <signal.h>

int main() {
    pid_t son1, son2, son3;

    son1 = fork();
    if (son1 == 0) {
        execl("./3.1_son1", "3.1_son1", NULL);
        exit(1);
    }

    son2 = fork();
    if (son2 == 0) {
        execl("./3.1_son2", "3.1_son2", NULL);
        exit(1);
    }

    son3 = fork();
    if (son3 == 0) {
        execl("./3.1_son3", "3.1_son3", NULL);
        exit(1);
    }

    sleep(1);
    system("ps -s > before.txt");

    sleep(1);

//Подача сигнала
    printf("Father sending SIGUSR1 to son1 (%d)\n", son1);
    kill(son1, SIGUSR1);
    printf("Father sending SIGUSR1 to son2 (%d)\n", son2);
    kill(son2, SIGUSR1);
    printf("Father sending SIGUSR1 to son3 (%d)\n", son3);
    kill(son3, SIGUSR1);

    sleep(2);
    system("ps -s > after.txt");

    wait(NULL);
    wait(NULL);
    wait(NULL);
    printf("All done\n");
    return 0;
}
