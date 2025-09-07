//Программа для наблюдения за нормальным завершением процесса, со сменой родителя и фиксацией состояния zombi, дочерняя

#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>

int main(int argc, char** argv) {
    int pid = getpid();
    char n = argv[1][0];
    FILE *fp = fopen("output.txt", "a"); //для записи состояния

    if (n == '1') {
        sleep(1);
        printf("A: Child %d\n", pid);
        fprintf(fp, "A: Child %d\n", pid);
    } else if (n == '2') {
        sleep(2);
        printf("B: Child %d PPID: %d\n", pid, getppid());
        fprintf(fp, "B: Child %d PPID: %d\n", pid, getppid());
    } else if (n == '3') {
        printf("C: Child %d\n", pid);
        fprintf(fp, "C: Child %d\n", pid);
    }

    fclose(fp);
    return 0;
}
