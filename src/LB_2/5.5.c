//Проверка конкуренции процессов с разными политиками и одинаковыми приоритетами

#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sched.h>
#include <sys/wait.h>

#define ITERS 100000000
#define FREQ 1000000

void process_func(char id) {
    sleep(2);
    for(long i=0; i<ITERS; i++) {
        if(i%FREQ == 0) {
            putchar(id);
        }
    }
    exit(0);
}

int main() {
    struct sched_param param = {.sched_priority = 50};
    sched_setscheduler(0, SCHED_RR, &param);
    
    pid_t p_fifo = fork();
    if (p_fifo == 0) {
        sched_setscheduler(0, SCHED_FIFO, &param);
        process_func('F');
    }
    
    pid_t p_rr = fork();
    if (p_rr == 0) {
        sched_setscheduler(0, SCHED_RR, &param);
        process_func('R');
    }


    pid_t p_other = fork();
    if (p_other == 0) {
        param.sched_priority = 0;
        sched_setscheduler(0, SCHED_OTHER, &param);
        process_func('O');
    }

    waitpid(p_fifo, NULL, 0);
    waitpid(p_rr, NULL, 0);
    waitpid(p_other, NULL, 0);
    return 0;
}
