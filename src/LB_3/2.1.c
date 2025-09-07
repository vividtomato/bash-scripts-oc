//Программа с перехватом Ctrl+C единожды и восстановлением обработчика, для процесса

#include <stdio.h>
#include <signal.h>
#include <unistd.h>

void sigint_handler(int sig) {
    printf("\nProcess: Caught SIGINT (once)\n");
    signal(SIGINT, SIG_DFL); 
}

int main() {
    signal(SIGINT, sigint_handler);
    printf("Press Ctrl+C\n");
    
    while(1) 
    	sleep(1);
    return 0;
}
