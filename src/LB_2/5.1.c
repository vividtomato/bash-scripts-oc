//Определение политики и приоритета процессов и нитей по умолчанию

#include <sched.h>
#include <stdio.h>

int main() {
    int policy = sched_getscheduler(0);
    printf("Policy: %s\n",
        policy == SCHED_OTHER ? "SCHED_OTHER" :
        policy == SCHED_FIFO  ? "SCHED_FIFO"  :
        policy == SCHED_RR    ? "SCHED_RR"    : "UNKNOWN");

    struct sched_param param;
    sched_getparam(0, &param);
    printf("Priority: %d\n", param.sched_priority);

    return 0;
}
