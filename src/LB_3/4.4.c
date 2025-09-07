//Программа для проверки, что обработка равноприоритетных RT сигналов происходит в порядке FIFO

#include <stdio.h>
#include <signal.h>
#include <unistd.h>
#include <string.h>

void handler(int sig, siginfo_t *info, void *ucontext) {
    printf("Processed signal %d with value %d\n", sig, info->si_value.sival_int);
}

int main() {
    const int rt_sig_0 = SIGRTMIN + 0;

    sigset_t mask;
    sigemptyset(&mask);
    sigaddset(&mask, rt_sig_0);
    sigprocmask(SIG_BLOCK, &mask, NULL);

    struct sigaction act = {
        .sa_sigaction = handler,
        .sa_flags = SA_SIGINFO
    };
    sigaction(rt_sig_0, &act, NULL);

    union sigval val;
    val.sival_int = 1;
    sigqueue(getpid(), rt_sig_0, val);
    val.sival_int = 3;
    sigqueue(getpid(), rt_sig_0, val);
    val.sival_int = 6;
    sigqueue(getpid(), rt_sig_0, val);
    val.sival_int = 9;
    sigqueue(getpid(), rt_sig_0, val);
    val.sival_int = 12;
    sigqueue(getpid(), rt_sig_0, val);

    printf("Unblocking\n");
    sigprocmask(SIG_UNBLOCK, &mask, NULL);

    sleep(1);
    return 0;
}
