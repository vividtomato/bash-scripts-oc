//Программа демонстрирует работу с сигналами (SIGINT, SIGTERM, SIGUSR1) через sigaction(): замену обработчика, восстановление, блокировку

#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>
#include <string.h>

void sigint_handler(int sig) {
    printf("\nNew INT handler. Signal: %d\n", sig);
}

void sigusr_handler(int sig) {
    printf("\nNew USR handler. Signal: %d\n", sig);
}

void sigterm_handler(int sig) {
    printf("\nNew TERM handler. Signal: %d\n", sig);
}

int main() {
    struct sigaction act, old_term, old_int, old_usr1;

    printf("PID: %d\n", getpid());
    printf("Signals will be restored in 15 sec\n");
    printf("-USR1 %d\n", getpid());
    printf("-TERM %d\n", getpid());
    printf("-SIGINT %d\n", getpid());


    sigaction(SIGTERM, NULL, &old_term);
    sigaction(SIGINT, NULL, &old_int);
    sigaction(SIGUSR1, NULL, &old_usr1);

    act.sa_handler = sigint_handler;
    sigaction(SIGINT, &act, NULL);

    act.sa_handler = sigterm_handler;
    sigaction(SIGTERM, &act, NULL);

    act.sa_handler = sigusr_handler;
    sigaction(SIGUSR1, &act, NULL);

    sleep(15);

    sigaction(SIGTERM, &old_term, NULL);
    sigaction(SIGINT, &old_int, NULL);
    sigaction(SIGUSR1, &old_usr1, NULL);

    printf("\nSignals restored to default handlers\n");

    sigset_t mask;
    sigemptyset(&mask);
    sigaddset(&mask, SIGUSR1);
    
    printf("Blocking SIGUSR1 (for 15 sec)\n");
    sigprocmask(SIG_BLOCK, &mask, NULL);
    sleep(15);
    
    printf("Unblocking SIGUSR1\n");
    sigprocmask(SIG_UNBLOCK, &mask, NULL);

    return 0;
}
