//Программа с перехватом Ctrl+C единожды и восстановлением обработчика, для потока

#include <stdio.h>
#include <pthread.h>
#include <signal.h>
#include <unistd.h>

void sigint_handler(int sig) {
    printf("\nThread: Caught SIGINT\n");
    signal(SIGINT, SIG_DFL); 
    pthread_exit(NULL);
}

void* thread_func(void* arg) {
    signal(SIGINT, sigint_handler);
    printf("Thread working\n");
    
    while(1) {
        sleep(1);
    }
    return NULL;
}

int main() {
    pthread_t tid;
    
    printf("Press Ctrl+C\n");
    
    pthread_create(&tid, NULL, thread_func, NULL);
    pthread_join(tid, NULL);
    
    printf("Thread has exited, main terminating\n");
    return 0;
}
