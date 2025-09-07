//Программа для проверки приоритетов для разных типов сигналов

#include <stdio.h>
#include <signal.h>
#include <unistd.h>

void handler(int sig) {
    printf("Received signal %d\n", sig);
}

int main() {
    struct sigaction act = { .sa_handler = handler };
    sigaction(SIGRTMIN+3, &act, NULL);
    sigaction(SIGRTMIN+1, &act, NULL);

    sigset_t mask;
    sigemptyset(&mask);
    sigaddset(&mask, SIGRTMIN+3);
    sigaddset(&mask, SIGRTMIN+1);
    sigprocmask(SIG_BLOCK, &mask, NULL);

    printf("Sending 3 SIGRTMIN+3 and 2 SIGRTMIN+1\n");
    union sigval val = {0};
    sigqueue(getpid(), SIGRTMIN+3, val);
    sigqueue(getpid(), SIGRTMIN+1, val);
    sigqueue(getpid(), SIGRTMIN+1, val);
    sigqueue(getpid(), SIGRTMIN+3, val);
    sigqueue(getpid(), SIGRTMIN+3, val);

    printf("Unblocking\n");
    sigprocmask(SIG_UNBLOCK, &mask, NULL);

    sleep(1);
    return 0;
}
