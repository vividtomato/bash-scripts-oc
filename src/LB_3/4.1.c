//Программа для проверки приоритетов для нескольких сигналов реального времени

#include <stdio.h>
#include <signal.h>
#include <unistd.h>

void handler(int sig) {
    printf("Received signal %d\n", sig);
}

int main() {
    int signals[] = {
        SIGRTMIN, SIGRTMIN+1, SIGRTMIN+10, SIGRTMAX
    };

    sigset_t mask;
    sigemptyset(&mask);
    for (size_t i = 0; i < sizeof(signals)/sizeof(signals[0]); i++) {
        sigaddset(&mask, signals[i]);
    }

    struct sigaction act = {
        .sa_handler = handler,
        .sa_mask = mask,
        .sa_flags = 0
    };

    for (size_t i = 0; i < sizeof(signals)/sizeof(signals[0]); i++) {
        sigaction(signals[i], &act, NULL);
    }

    sigprocmask(SIG_BLOCK, &mask, NULL);

    kill(getpid(), SIGRTMIN+1);
    kill(getpid(), SIGRTMAX);
    kill(getpid(), SIGRTMIN);
    kill(getpid(), SIGRTMIN+10);

    printf("Unblocking\n");
    sigprocmask(SIG_UNBLOCK, &mask, NULL);

    sleep(1);
    return 0;
}
