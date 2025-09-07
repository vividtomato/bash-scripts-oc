//Программа для организации смешанной очереди сигналов с sigqueue

#include <stdio.h>
#include <signal.h>
#include <unistd.h>

void handler(int sig) {
    if (sig >= SIGRTMIN)
        printf("Received RT signal %d\n", sig);
    else
        printf("Received ord signal %d\n", sig);
}

int main() {
    int signals[] = {SIGUSR1, SIGRTMIN+1, SIGUSR2, SIGRTMIN+2};
    const int num_signals = sizeof(signals)/sizeof(signals[0]);

    sigset_t mask;
    sigemptyset(&mask);
    for (int i = 0; i < num_signals; i++) {
        sigaddset(&mask, signals[i]);
    }

    struct sigaction act = {
        .sa_handler = handler,
        .sa_mask = mask,
        .sa_flags = 0
    };

    for (int i = 0; i < num_signals; i++) {
        sigaction(signals[i], &act, NULL);
    }

    sigprocmask(SIG_BLOCK, &mask, NULL);

    printf("Sending signals\n");
    union sigval val = {0};
    sigqueue(getpid(), SIGUSR1, val);
    sigqueue(getpid(), SIGRTMIN+2, val);
    sigqueue(getpid(), SIGRTMIN+1, val);
    sigqueue(getpid(), SIGUSR1, val);
    sigqueue(getpid(), SIGRTMIN+2, val);
    sigqueue(getpid(), SIGUSR2, val);
    sigqueue(getpid(), SIGUSR1, val);

    sleep(1); 
    printf("Unblocking\n");
    sigprocmask(SIG_UNBLOCK, &mask, NULL);
    sleep(1); 
    return 0;
}
