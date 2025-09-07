//Изменение политики для всех потоков одного процесса при условии их равных приоритетов

#define _GNU_SOURCE
#include <stdio.h>
#include <pthread.h>
#include <sched.h>
#include <unistd.h>

#define ITERS 1000000
#define FREQ 10000

void* thread_func(void* arg) {
    char id = *(char*)arg;
    for(long i=0; i<ITERS; i++) {
        if(i%FREQ == 0) {
            putchar(id);
        }
    }
    return NULL;
}

void set_thread_policy(pthread_t thread, int policy, int priority) {
    struct sched_param param = {.sched_priority = priority};
    pthread_setschedparam(thread, policy, &param);
}

int main() {
    pthread_t t1, t2, t3;
    char ids[] = {'1', '2', '3'};
    struct sched_param param = {.sched_priority = 50};

    printf("All RR\n");
    pthread_create(&t1, NULL, thread_func, &ids[0]);
    pthread_create(&t2, NULL, thread_func, &ids[1]);
    pthread_create(&t3, NULL, thread_func, &ids[2]);
    set_thread_policy(t1, SCHED_RR, 50);
    set_thread_policy(t2, SCHED_RR, 50);
    set_thread_policy(t3, SCHED_RR, 50);
    
    for(long i=0; i<ITERS; i++) {
        if(i%FREQ == 0)
            putchar('M');
    }
    
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
    pthread_join(t3, NULL);
    printf("\n\n");
    
    printf("All SCHED_OTHER\n");
    pthread_create(&t1, NULL, thread_func, &ids[0]);
    pthread_create(&t2, NULL, thread_func, &ids[1]);
    pthread_create(&t3, NULL, thread_func, &ids[2]);
    set_thread_policy(t1, SCHED_OTHER, 50);
    set_thread_policy(t2, SCHED_OTHER, 50);
    set_thread_policy(t3, SCHED_OTHER, 50);
    
    for(long i=0; i<ITERS; i++) {
        if(i%FREQ == 0)
            putchar('M');
    }
    
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
    pthread_join(t3, NULL);
    printf("\n\n");

    printf("All SCHED_FIFO\n");
    pthread_create(&t1, NULL, thread_func, &ids[0]);
    pthread_create(&t2, NULL, thread_func, &ids[1]);
    pthread_create(&t3, NULL, thread_func, &ids[2]);
    set_thread_policy(t1, SCHED_FIFO, 50);
    set_thread_policy(t2, SCHED_FIFO, 50);
    set_thread_policy(t3, SCHED_FIFO, 50);
    
    for(long i=0; i<ITERS; i++) {
        if(i%FREQ == 0)
            putchar('M');
    }
    
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
    pthread_join(t3, NULL);
    printf("\n\n");


    printf("One SCHED_RR, others SCHED_OTHER\n");
    pthread_create(&t1, NULL, thread_func, &ids[0]);
    pthread_create(&t2, NULL, thread_func, &ids[1]);
    pthread_create(&t3, NULL, thread_func, &ids[2]);
    set_thread_policy(t1, SCHED_RR, 50);
    
    for(long i=0; i<ITERS; i++) {
        if(i%FREQ == 0) putchar('M');
    }
    
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
    pthread_join(t3, NULL);
    printf("\n\n");

    printf("Two SCHED_RR, one SCHED_OTHER\n");
    pthread_create(&t1, NULL, thread_func, &ids[0]);
    pthread_create(&t2, NULL, thread_func, &ids[1]);
    pthread_create(&t3, NULL, thread_func, &ids[2]);
    set_thread_policy(t1, SCHED_RR, 50);
    set_thread_policy(t2, SCHED_RR, 50);
    
    for(long i=0; i<ITERS; i++) {
        if(i%FREQ == 0)
            putchar('M');
    }
    
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
    pthread_join(t3, NULL);
    printf("\n\n");

    printf("One SCHED_FIFO, one SCHED_RR, one SCHED_OTHER\n");
    pthread_create(&t1, NULL, thread_func, &ids[0]);
    pthread_create(&t2, NULL, thread_func, &ids[1]);
    pthread_create(&t3, NULL, thread_func, &ids[2]);
    set_thread_policy(t1, SCHED_FIFO, 50);
    set_thread_policy(t2, SCHED_RR, 50);
    
    for(long i=0; i<ITERS; i++) {
        if(i%FREQ == 0)
           putchar('M');
    }
    
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
    pthread_join(t3, NULL);
    printf("\n");

    return 0;
}
