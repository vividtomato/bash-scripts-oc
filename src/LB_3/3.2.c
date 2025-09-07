//Программа демонстрирует надёжную работу с сигналами (через блокировку) и отложенное выполнение отложенных сигналов

#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>

void check_pending() {
    sigset_t pending;
    sigpending(&pending);
    printf("Pending:");
    for (int i = 1; i < NSIG; i++) {
        if (sigismember(&pending, i)) {
            printf(" %d", i);
        }
    }
    printf("\n");
}

void handler(int sig) {
    printf("\nHandling %d\n", sig);
    sleep(10);
    printf("Finished %d\n", sig);
    check_pending();
}

int main() {
    struct sigaction sa;
    sigset_t all;

    sigfillset(&all);
    sa.sa_handler = handler;
    sa.sa_flags = 0;
    sa.sa_mask = all;
    
    printf("PID: %d\n", getpid());
    printf("Signals will be restored in 20 sec\n");
    printf("-USR1 %d\n", getpid());
    printf("-TERM %d\n", getpid());
    printf("-SIGINT %d\n", getpid());

    sigaction(SIGINT, &sa, NULL);
    sigaction(SIGTERM, &sa, NULL);
    sigaction(SIGUSR1, &sa, NULL);
    sleep(20);
    
    sigset_t unblock;
    sigemptyset(&unblock);
    sigprocmask(SIG_SETMASK, &unblock, NULL);
    printf("All signals unblocked\n");

    signal(SIGINT, SIG_DFL);
    signal(SIGTERM, SIG_DFL);
    signal(SIGUSR1, SIG_DFL);
    printf("Default handlers restored\n");
    
    sleep(2);
    printf("\nProgram finished\n");
    return 0;
}
