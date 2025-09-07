//Программа с собственным обработчиком сигнала, содержащим уведомление о начале его работы и возвратом посредством функции pthread_exit(NULL)

#include <stdio.h>
#include <unistd.h>
#include <pthread.h>
#include <signal.h>
#include <sys/time.h>

pthread_t t1, t2;

void sigusr1_handler(int sig) {
    struct timeval tv;
    gettimeofday(&tv, NULL);
    printf("Thread 2: Signal handler started at %ld.%03ld\n", tv.tv_sec, tv.tv_usec/1000);
    pthread_exit(NULL);
}

void* thread2_func(void* arg) {
    signal(SIGUSR1, sigusr1_handler);
    struct timeval start;
    gettimeofday(&start, NULL);
    printf("Thread 2 started at %ld.%03ld\n", start.tv_sec, start.tv_usec/1000);
    
    while(1) {
        struct timeval now;
        gettimeofday(&now, NULL);
        long elapsed_ms = (now.tv_sec - start.tv_sec) * 1000 + (now.tv_usec - start.tv_usec) / 1000;
        printf("Thread 2 working at %ld.%03ld (elapsed: %ld.%03ld sec)\n", 
               now.tv_sec, now.tv_usec/1000, elapsed_ms/1000, elapsed_ms%1000);
        sleep(1);
    }
    
    return NULL;
}

void* thread1_func(void* arg) {
    struct timeval start;
    gettimeofday(&start, NULL);
    printf("Thread 1 started at %ld.%03ld\n", start.tv_sec, start.tv_usec/1000);

    sleep(3);
    struct timeval ts2;
    gettimeofday(&ts2, NULL);
    printf("Sending termination signal at %ld.%03ld\n", ts2.tv_sec, ts2.tv_usec/1000);
    pthread_kill(t2, SIGUSR1);
    
    return NULL;
}

int main() {
    struct timeval start, end;
    gettimeofday(&start, NULL);
    printf("Program started at %ld.%03ld\n", start.tv_sec, start.tv_usec/1000);
    
    pthread_create(&t2, NULL, thread2_func, NULL);
    pthread_create(&t1, NULL, thread1_func, NULL);
    
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
    
    gettimeofday(&end, NULL);
    long elapsed = (end.tv_sec - start.tv_sec)*1000 + (end.tv_usec - start.tv_usec)/1000;
    printf("Program completed in %ld.%03ld seconds\n", elapsed/1000, elapsed%1000);
    
    return 0;
}
