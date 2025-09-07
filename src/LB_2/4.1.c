//Программа с созданием нескольких нитей с использованием pthread_create() и clone()

#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <sched.h>
#include <sys/syscall.h>
#include <sys/wait.h>

#define STACK_SIZE (1024 * 1024)
#define ITERATIONS 100000

void* thread_work(void* arg) {
    int id = *(int*)arg;
    printf("Thread %d (TID: %ld, PID: %d) started\n", id, syscall(SYS_gettid), getpid());

    long int counter = 0;
    for (long i = 0; i < ITERATIONS; i++) {
        for (long j = 0; j < ITERATIONS; j++) {
            counter++;
        }
    }
    
    printf("Thread %d (TID: %ld, PID: %d) exiting\n", id, syscall(SYS_gettid), getpid());
    return NULL;
}

int clone_work(void* arg) {
    int id = *(int*)arg;
    printf("Clone %d (TID: %ld, PID: %d) started\n", id, syscall(SYS_gettid), getpid());

    long int counter = 0;
    for (long i = 0; i < ITERATIONS; i++) {
        for (long j = 0; j < ITERATIONS; j++) {
            counter++;
        }
    }
    
    printf("Clone %d (TID: %ld, PID: %d) exiting\n", id, syscall(SYS_gettid), getpid());
    return 0;
}

int main() {
    pthread_t t1, t2;
    int ids[] = {1, 2, 3};
    pid_t cid;

    if (pthread_create(&t1, NULL, thread_work, &ids[0]) != 0) {
        perror("pthread_create t1");
        exit(1);
    }
    if (pthread_create(&t2, NULL, thread_work, &ids[1]) != 0) {
        perror("pthread_create t2");
        exit(1);
    }

    char* stack = malloc(STACK_SIZE);
    if (!stack) {
        perror("malloc");
        exit(1);
    }
    char* stack_top = stack + STACK_SIZE;

    int flags = CLONE_VM | CLONE_FS | CLONE_FILES | CLONE_SIGHAND | CLONE_THREAD | CLONE_SYSVSEM;

    cid = clone(clone_work, stack_top, flags, &ids[2]);
    if (cid == -1) {
        perror("clone");
        free(stack);
        exit(1);
    }

    printf("Main thread (TID: %ld, PID: %d) started\n", syscall(SYS_gettid), getpid());

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
    waitpid(cid, NULL, 0);

    printf("Main thread (TID: %ld, PID: %d) exiting\n", syscall(SYS_gettid), getpid());
    
    free(stack);
    return 0;
}
