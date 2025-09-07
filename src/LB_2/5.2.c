//Изменение приоритета SCHED_OTHER процессов с помощью nice

#include <stdio.h>
#include <sys/resource.h>

int main() {
    int current = getpriority(PRIO_PROCESS, 0);
    printf("Current nice: %d\n", current);

    if (setpriority(PRIO_PROCESS, 0, 10) == -1) {
        perror("setpriority");
        return 1;
    }
    
    printf("New nice: %d\n", getpriority(PRIO_PROCESS, 0));
    return 0;
}
