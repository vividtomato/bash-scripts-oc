//Программа с проверкой влияния приоритетов на разные виды планирования потоков

#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <sched.h>
#include <sys/resource.h>

#define ITERS 100000
#define FREQ 10000

void set_priority(int policy, int priority) {
    struct sched_param param = {.sched_priority = priority};
    pthread_setschedparam(pthread_self(), policy, &param);
}

void* thr_func(void* arg) {
    char c = *(char*)arg;
    for(long i=0; i<ITERS; i++) {
        if(i%FREQ == 0) {
            putchar(c);
        }
    }
    return NULL;
}

void run_test(const char* policy_name, int policy, int p_main, int p1, int p2) {
    pthread_t t1, t2;
    char ids[] = {'1','2'};
    
    printf("%s: ", policy_name);
    
    pthread_create(&t1, NULL, thr_func, &ids[0]);
    pthread_create(&t2, NULL, thr_func, &ids[1]);
    
    set_priority(policy, p_main);
    pthread_setschedparam(t1, policy, &(struct sched_param){.sched_priority=p1});
    pthread_setschedparam(t2, policy, &(struct sched_param){.sched_priority=p2});
    
    for(long i=0; i<ITERS; i++) {
        if(i%FREQ == 0) {
            putchar('M');
        }
    }
    
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
    printf("\n");
}

void test_other_policy() {
    pthread_t t1, t2;
    char ids[] = {'1','2'};
    
    printf("SCHED_OTHER: ");
    
    setpriority(PRIO_PROCESS, 0, -10);
    pthread_create(&t1, NULL, thr_func, &ids[0]);
    setpriority(PRIO_PROCESS, 0, 10);
    pthread_create(&t2, NULL, thr_func, &ids[1]);
    
    for(long i=0; i<ITERS; i++) {
        if(i%FREQ == 0) {
            putchar('M');
        }
    }
    
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
    printf("\n");
}

int main() {
    run_test("SCHED_FIFO", SCHED_FIFO, 50, 90, 30);
    run_test("SCHED_RR", SCHED_RR, 50, 90, 30);
    test_other_policy();
    
    return 0;
}
