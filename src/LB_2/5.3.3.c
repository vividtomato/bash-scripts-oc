//Изучение поведения SCHED_FIFO при разных приоритетах, определение порядка предоставления процессора процессам

#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <sched.h>

#define ITERS 10000000
#define FREQ 80000

void set_priority(int policy, int priority) {
    struct sched_param param = {.sched_priority = priority};
    pthread_setschedparam(pthread_self(), policy, &param);
}

void* thr_func(void* arg) {
    char c = *(char*)arg;
    for(long i=0; i<ITERS; i++)
        if(i%FREQ == 0) 
            putchar(c);
    return NULL;
}

void run_test(int p_main, int p1, int p2) {
    pthread_t t1, t2;
    char ids[] = {'1','2'};
    
    printf("Priorities: Main=%d, Thread1=%d, Thread2=%d\n", p_main, p1, p2);
    
    pthread_create(&t1, NULL, thr_func, &ids[0]);
    pthread_create(&t2, NULL, thr_func, &ids[1]);
    
    set_priority(SCHED_FIFO, p_main);
    pthread_setschedparam(t1, SCHED_FIFO, &(struct sched_param){.sched_priority=p1});
    pthread_setschedparam(t2, SCHED_FIFO, &(struct sched_param){.sched_priority=p2});
    
    for(long i=0; i<ITERS; i++)
        if(i%FREQ == 0) 
            putchar('M');
    
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
    printf("\n");
}

int main() {
    run_test(0, 90, 30);
    return 0;
}
