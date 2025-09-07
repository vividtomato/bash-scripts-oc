//Программа с разделением памяти и синхронизацией между потоками на запись-чтение семафоры, мьютексы и очереди (100000 итераций для сравнения затрат по времени)

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <string.h>
#include <sys/time.h>

#define ITER 10000

struct msgbuf { 
    long mtype; 
    char mtext[32]; 
};

typedef struct {
    pthread_mutex_t mutex;
    pthread_cond_t cond;
    int ready;
    char data[32];
} shared_mem_mutex;

char sem_data[32];
int sem_flag = 1;
pthread_mutex_t sem_mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t sem_cond = PTHREAD_COND_INITIALIZER;

void *sem_writer(void *arg) {
    for (int i = 0; i < ITER; i++) {
        pthread_mutex_lock(&sem_mutex);
        while (!sem_flag)
            pthread_cond_wait(&sem_cond, &sem_mutex);
        sprintf(sem_data, "%d", i);
        sem_flag = 0;
        pthread_cond_signal(&sem_cond);
        pthread_mutex_unlock(&sem_mutex);
    }
    return NULL;
}

void *sem_reader(void *arg) {
    for (int i = 0; i < ITER; i++) {
        pthread_mutex_lock(&sem_mutex);
        while (sem_flag)
            pthread_cond_wait(&sem_cond, &sem_mutex);
        atoi(sem_data);
        sem_flag = 1;
        pthread_cond_signal(&sem_cond);
        pthread_mutex_unlock(&sem_mutex);
    }
    return NULL;
}

void sem_method() {
    struct timeval start, end;
    gettimeofday(&start, NULL);

    pthread_t writer, reader;
    pthread_create(&writer, NULL, sem_writer, NULL);
    pthread_create(&reader, NULL, sem_reader, NULL);
    pthread_join(writer, NULL);
    pthread_join(reader, NULL);

    gettimeofday(&end, NULL);
    double elapsed = (end.tv_sec - start.tv_sec) + (end.tv_usec - start.tv_usec) / 1000000.0;
    printf("Semaphores (threads): %.4f sec\n", elapsed);
}

shared_mem_mutex shm;

void *mutex_writer(void *arg) {
    for (int i = 0; i < ITER; i++) {
        pthread_mutex_lock(&shm.mutex);
        while (shm.ready)
            pthread_cond_wait(&shm.cond, &shm.mutex);
        sprintf(shm.data, "%d", i);
        shm.ready = 1;
        pthread_cond_signal(&shm.cond);
        pthread_mutex_unlock(&shm.mutex);
    }
    return NULL;
}

void *mutex_reader(void *arg) {
    for (int i = 0; i < ITER; i++) {
        pthread_mutex_lock(&shm.mutex);
        while (!shm.ready)
            pthread_cond_wait(&shm.cond, &shm.mutex);
        atoi(shm.data);
        shm.ready = 0;
        pthread_cond_signal(&shm.cond);
        pthread_mutex_unlock(&shm.mutex);
    }
    return NULL;
}

void mutex_method() {
    pthread_mutex_init(&shm.mutex, NULL);
    pthread_cond_init(&shm.cond, NULL);
    shm.ready = 0;

    struct timeval start, end;
    gettimeofday(&start, NULL);

    pthread_t writer, reader;
    pthread_create(&writer, NULL, mutex_writer, NULL);
    pthread_create(&reader, NULL, mutex_reader, NULL);
    pthread_join(writer, NULL);
    pthread_join(reader, NULL);

    gettimeofday(&end, NULL);
    double elapsed = (end.tv_sec - start.tv_sec) + (end.tv_usec - start.tv_usec) / 1000000.0;
    printf("Mutex+Cond (threads): %.4f sec\n", elapsed);
}

struct {
    pthread_mutex_t mutex;
    pthread_cond_t cond_write;
    pthread_cond_t cond_read;
    int full;
    char data[32];
} msg_shared = {
    .mutex = PTHREAD_MUTEX_INITIALIZER,
    .cond_write = PTHREAD_COND_INITIALIZER,
    .cond_read = PTHREAD_COND_INITIALIZER,
    .full = 0
};

void *msg_writer(void *arg) {
    struct msgbuf msg;
    msg.mtype = 1;
    for (int i = 0; i < ITER; i++) {
        pthread_mutex_lock(&msg_shared.mutex);
        while (msg_shared.full)
            pthread_cond_wait(&msg_shared.cond_write, &msg_shared.mutex);
        sprintf(msg.mtext, "%d", i);
        strcpy(msg_shared.data, msg.mtext);
        msg_shared.full = 1;
        pthread_cond_signal(&msg_shared.cond_read);
        pthread_mutex_unlock(&msg_shared.mutex);
    }
    return NULL;
}

void *msg_reader(void *arg) {
    struct msgbuf msg;
    for (int i = 0; i < ITER; i++) {
        pthread_mutex_lock(&msg_shared.mutex);
        while (!msg_shared.full)
            pthread_cond_wait(&msg_shared.cond_read, &msg_shared.mutex);
        strcpy(msg.mtext, msg_shared.data);
        msg_shared.full = 0;
        pthread_cond_signal(&msg_shared.cond_write);
        pthread_mutex_unlock(&msg_shared.mutex);
    }
    return NULL;
}

void msg_method() {
    struct timeval start, end;
    gettimeofday(&start, NULL);

    pthread_t writer, reader;
    pthread_create(&writer, NULL, msg_writer, NULL);
    pthread_create(&reader, NULL, msg_reader, NULL);
    pthread_join(writer, NULL);
    pthread_join(reader, NULL);

    gettimeofday(&end, NULL);
    double elapsed = (end.tv_sec - start.tv_sec) + (end.tv_usec - start.tv_usec) / 1000000.0;
    printf("MsgQueue (threads): %.4f sec\n", elapsed);
}

int main() {
    sem_method();
    sleep(1);
    mutex_method();
    sleep(1);
    msg_method();
    return 0;
}

