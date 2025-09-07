//Программа с перехватом Ctrl+Z единожды и восстановлением обработчика, для процесса

#include <stdio.h>
#include <signal.h>
#include <unistd.h>

void sigtstp_handler(int sig) {
    printf("\nCaught SIGTSTP (Ctrl+Z)\n");
    signal(SIGTSTP, SIG_DFL); 
}

int main() {
    signal(SIGTSTP, sigtstp_handler);
    
    printf("Press Ctrl+Z\n");
    
    while(1) 
        sleep(1);
    
    return 0;
}
