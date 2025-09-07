//Программа организации очереди для сигналов реального времени с sigqueue

#include <stdio.h>
#include <signal.h>
#include <unistd.h>

void handler(int sig) {
    printf("Received signal %d\n", sig);
}

int main() {
    sigset_t mask;
    sigemptyset(&mask);
    sigaddset(&mask, SIGRTMIN+1);
    sigaddset(&mask, SIGRTMIN+3);

    struct sigaction act = {
        .sa_handler = handler,
        .sa_mask = mask,
        .sa_flags = 0
    };
    
    sigaction(SIGRTMIN+3, &act, NULL);
    sigaction(SIGRTMIN+1, &act, NULL);

    sigprocmask(SIG_BLOCK, &mask, NULL);

    printf("Sending 3 SIGRTMIN+3 and 2 SIGRTMIN+1\n");
    union sigval val = {0};
    sigqueue(getpid(), SIGRTMIN+1, val);
    sigqueue(getpid(), SIGRTMIN+1, val);
    sigqueue(getpid(), SIGRTMIN+3, val);
    sigqueue(getpid(), SIGRTMIN+3, val);
    sigqueue(getpid(), SIGRTMIN+3, val);

    printf("Unblocking\n");
    sigprocmask(SIG_UNBLOCK, &mask, NULL);

    sleep(1);
    return 0;
}
