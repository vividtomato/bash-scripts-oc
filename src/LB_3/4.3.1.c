//Программа организации очереди для обычных сигналов с sigqueue

#include <stdio.h>
#include <signal.h>
#include <unistd.h>

void handler(int sig) {
    printf("Received signal %d\n", sig);
}

int main() {
    sigset_t mask;
    sigemptyset(&mask);
    sigaddset(&mask, SIGUSR1);
    sigaddset(&mask, SIGUSR2);

    struct sigaction act = {
        .sa_handler = handler,
        .sa_mask = mask,
        .sa_flags = 0
    };
    
    sigaction(SIGUSR1, &act, NULL);
    sigaction(SIGUSR2, &act, NULL);

    sigprocmask(SIG_BLOCK, &mask, NULL);
    

    printf("Sending 3 SIGUSR1 and 2 SIGUSR2\n");
    union sigval val = {0};
    sigqueue(getpid(), SIGUSR1, val);
    sigqueue(getpid(), SIGUSR2, val);
    sigqueue(getpid(), SIGUSR2, val);
    sigqueue(getpid(), SIGUSR1, val);
    sigqueue(getpid(), SIGUSR1, val);

    printf("Unblocking\n");
    sigprocmask(SIG_UNBLOCK, &mask, NULL);

    sleep(1);
    return 0;
}
