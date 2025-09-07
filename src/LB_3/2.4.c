//Программа с многократным перехватом Ctrl+C и восстановлением обработчика, для потока

#include <stdio.h>
#include <pthread.h>
#include <signal.h>
#include <unistd.h>

static int counter = 0;
static struct sigaction old_action;

void thread_sigint_handler(int sig) {
    printf("\nCapture #%d (press %d to restore)\n", ++counter, 2-counter);
    if(counter >= 3) {
        sigaction(SIGINT, &old_action, NULL);
        printf("Thread: handler restored\n");
    }
}

void* thread_func(void* arg) {
    struct sigaction new_action;
    new_action.sa_handler = thread_sigint_handler;
    sigemptyset(&new_action.sa_mask);
    new_action.sa_flags = 0;
    
    sigaction(SIGINT, &new_action, &old_action);

    while(1) {
        sleep(1);
    }
    return NULL;
}

int main() {
    pthread_t tid;
    
    printf("Press Ctrl+C 3 times\n");
    
    pthread_create(&tid, NULL, thread_func, NULL);
    pthread_join(tid, NULL);
    return 0;
}
