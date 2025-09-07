//Определение границ приоритетов всех типов планирования

#define _GNU_SOURCE
#include <stdio.h>
#include <sched.h>

int main() {
    printf("Priority ranges for scheduling policies:\n");
    
    printf("SCHED_OTHER (default): %d - %d\n",
           sched_get_priority_min(SCHED_OTHER),
           sched_get_priority_max(SCHED_OTHER));
    
    printf("SCHED_FIFO (real-time): %d - %d\n",
           sched_get_priority_min(SCHED_FIFO),
           sched_get_priority_max(SCHED_FIFO));
    
    printf("SCHED_RR (round-robin): %d - %d\n",
           sched_get_priority_min(SCHED_RR),
           sched_get_priority_max(SCHED_RR));
    
    return 0;
}
