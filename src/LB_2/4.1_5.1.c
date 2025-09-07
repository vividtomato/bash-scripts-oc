//Программа для наблюдения за очередностью выполнения процессов через буквенный вывод (модификация 4.1)

#define _GNU_SOURCE
#include <stdio.h>
#include <pthread.h>

#define ITERS 10000000
#define FREQ 50000

void* thr_func(void* arg) {
    char c = *(char*)arg;
    for(long i=0; i<ITERS; i++) 
        if(i%FREQ == 0) 
            putchar(c);
    return NULL;
}

int main() {
    pthread_t t1, t2;
    char ids[] = {'1','2'};
    
    pthread_create(&t1, NULL, thr_func, &ids[0]);
    pthread_create(&t2, NULL, thr_func, &ids[1]);
    
    for(long i=0; i<ITERS; i++) 
        if(i%FREQ == 0) 
            putchar('M');
        
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
    return 0;
}
