//Программа с многократным перехватом Ctrl+C и восстановлением обработчика, для процесса

#include <stdio.h>
#include <signal.h>
#include <unistd.h>

int counter = 0;
struct sigaction old_action;

void sigint_handler(int sig) {
    printf("\nCapture #%d (press %d to restore)\n", ++counter, 2-counter);
    
    if(counter >= 3) {
        sigaction(SIGINT, &old_action, NULL);
        printf("Handler restored\n");
    }
}

int main() {
    struct sigaction new_action;
    new_action.sa_handler = sigint_handler;
    sigemptyset(&new_action.sa_mask);
    new_action.sa_flags = 0;
    
    sigaction(SIGINT, &new_action, &old_action);
    
    printf("Press Ctrl+C 3 times\n");
    
    while(1) 
    	sleep(1);
    
    return 0;
}
