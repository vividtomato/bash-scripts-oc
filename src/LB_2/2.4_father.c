//Программа для наблюдения за нормальным завершением процесса, со сменой родителя и фиксацией состояния zombie, родительская

#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>

int main() {
    int father_pid = getpid();
    FILE *fp = fopen("output.txt", "w");

//нормальное завершение
    printf("Situation A: Father %d\n", father_pid);
    pid_t pid1 = fork();
    if (pid1 == 0) {
        execl("./son", "son", "1", NULL);
        exit(1);
    }
    wait(NULL);

    sleep(2);

//со сменой родителя
    printf("Situation B: Father %d\n", father_pid);
    pid_t pid2 = fork();
    if (pid2 == 0) {
        execl("./son", "son", "2", NULL);
        exit(1);
    }
    sleep(1);
    pid_t pid_cont = fork();
    if (pid_cont != 0) {
        exit(0);
    }

//перевод в zombie
    sleep(2);
    printf("Situation C: Father %d\n", getpid());
    pid_t pid3 = fork();
    if (pid3 == 0) {
        execl("./son", "son", "3", NULL);
        exit(1);
    }
    sleep(1);
    char command[100];
    snprintf(command, sizeof(command), "ps -o pid,ppid,state,comm -p %d", pid3);
    system(command);
    fprintf(fp, "Situation C table:\n");
    FILE *temp = popen(command, "r");
    char buffer[256];
    while (fgets(buffer, sizeof(buffer), temp) != NULL) {
        fprintf(fp, "%s", buffer);
    }
    pclose(temp);

    fclose(fp);
    return 0;
}
