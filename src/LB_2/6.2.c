// Программа для проверки наследования приоритета и политики планирования через fork() и exec()

#include <stdio.h>
#include <unistd.h>
#include <sys/time.h>
#include <sys/resource.h>
#include <sched.h>
#include <sys/wait.h>

void print_scheduling_info(const char* label) {
    printf("%s: PID=%d, nice=%d, policy=%d (", 
           label, getpid(), 
           getpriority(PRIO_PROCESS, 0),
           sched_getscheduler(0));
    
    switch(sched_getscheduler(0)) {
        case SCHED_OTHER: 
            printf("SCHED_OTHER"); 
            break;
        case SCHED_FIFO:  
            printf("SCHED_FIFO"); 
            break;
        case SCHED_RR:    
            printf("SCHED_RR"); 
            break;
    }
    printf(")\n");
}

int main() {
    nice(5);
    
    struct sched_param param = {.sched_priority = 50};
    if (sched_setscheduler(0, SCHED_RR, &param) == -1) {
        perror("sched");
        return 1;
    }

    print_scheduling_info("Parent before fork");

    pid_t pid = fork();
    if (pid == 0) {
        print_scheduling_info("Child before exec");
        
        nice(3);
        
        print_scheduling_info("Child after nice change");

        execl("/bin/sleep", "sleep", "5", NULL);
        perror("exec failed");
        return 1;
    }


    wait(NULL);
    print_scheduling_info("Parent after child exit");
    return 0;
}
