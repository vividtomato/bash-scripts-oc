// Демонстрация разделения ресурсов между нитями (общий доступ к данным)

#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <sched.h>
#include <sys/syscall.h>
#include <sys/wait.h>
#include <string.h>

#define STACK_SIZE (1024 * 1024)
#define ITERATIONS 1000

int shared_counter = 0;

void* thread_work(void* arg) {
    int id = *(int*)arg;
    printf("Thread %d (TID: %ld, PID: %d) started\n", id, syscall(SYS_gettid), getpid());

    for (long i = 0; i < ITERATIONS; i++) {
        shared_counter++; 
    }
    
    printf("Thread %d: shared_counter = %d\n", id, shared_counter);
    printf("Thread %d exiting\n", id);
    return NULL;
}

int clone_work(void* arg) {
    int id = *(int*)arg;
    printf("Clone %d (TID: %ld, PID: %d) started\n", id, syscall(SYS_gettid), getpid());

    for (long i = 0; i < ITERATIONS; i++) {
        shared_counter++;
    }
    
    printf("Clone %d: shared_counter = %d\n", id, shared_counter);
    printf("Clone %d exiting\n", id);
    return 0;
}

int main() {
    pthread_t t1, t2;
    int ids[] = {1, 2, 3};
    pid_t cid;

    printf("Main thread (TID: %ld, PID: %d) started\n", syscall(SYS_gettid), getpid());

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

    int flags = CLONE_VM | CLONE_FS | CLONE_FILES | CLONE_SIGHAND | CLONE_SYSVSEM | CLONE_THREAD;

    cid = clone(clone_work, stack_top, flags, &ids[2]);
    if (cid == -1) {
        perror("clone");
        free(stack);
        exit(1);
    }

    for (long i = 0; i < ITERATIONS; i++) {
        shared_counter++;
    }

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
    sleep(3);

    printf("Main thread: final shared_counter = %d\n", shared_counter);
    printf("Main thread (TID: %ld) exiting\n", syscall(SYS_gettid));
    
    free(stack);
    return 0;
}
