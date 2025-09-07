//Программа с разделением памяти и синхронизацией между независимыми процессами на запись-чтение семафоры, мьютексы и очереди (100000 итераций для сравнения затрат по времени)

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/msg.h>
#include <sys/sem.h>
#include <pthread.h>
#include <string.h>
#include <sys/time.h>

#define ITER 100000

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

void sem_method() {
    key_t key = ftok(".", 'S');
    int shmid = shmget(key, 1024, IPC_CREAT | 0666);
    int semid = semget(key, 2, IPC_CREAT | 0666);
    semctl(semid, 0, SETVAL, 1);
    semctl(semid, 1, SETVAL, 0);

    char *shm = shmat(shmid, NULL, 0);
    struct sembuf writer_p = {0, -1, 0};
    struct sembuf writer_v = {1, 1, 0};
    struct sembuf reader_p = {1, -1, 0};
    struct sembuf reader_v = {0, 1, 0};
    struct timeval start, end;
    gettimeofday(&start, NULL);

    if (fork() == 0) {
        for (int i = 0; i < ITER; i++) {
            semop(semid, &writer_p, 1);
            sprintf(shm, "%d", i);
            semop(semid, &writer_v, 1);
        }
        shmdt(shm);
        exit(0);
    } else {
        for (int i = 0; i < ITER; i++) {
            semop(semid, &reader_p, 1);
            atoi(shm);
            semop(semid, &reader_v, 1);
        }
        gettimeofday(&end, NULL);
        double elapsed = (end.tv_sec - start.tv_sec) + (end.tv_usec - start.tv_usec) / 1000000.0;
        printf("Semaphores: %.4f sec\n", elapsed);
        shmdt(shm);
        shmctl(shmid, IPC_RMID, NULL);
        semctl(semid, 0, IPC_RMID);
        semctl(semid, 1, IPC_RMID);
    }
}

void mutex_method() {
    key_t key = ftok(".", 'M');
    int shmid = shmget(key, sizeof(shared_mem_mutex), IPC_CREAT | 0666);
    shared_mem_mutex *sh = shmat(shmid, NULL, 0);

    pthread_mutexattr_t mattr;
    pthread_condattr_t cattr;
    pthread_mutexattr_init(&mattr);
    pthread_condattr_init(&cattr);
    pthread_mutexattr_setpshared(&mattr, PTHREAD_PROCESS_SHARED);
    pthread_condattr_setpshared(&cattr, PTHREAD_PROCESS_SHARED);
    pthread_mutex_init(&sh->mutex, &mattr);
    pthread_cond_init(&sh->cond, &cattr);
    sh->ready = 0;

    struct timeval start, end;
    gettimeofday(&start, NULL);

    if (fork() == 0) {
        for (int i = 0; i < ITER; i++) {
            pthread_mutex_lock(&sh->mutex);
            while (sh->ready)
                pthread_cond_wait(&sh->cond, &sh->mutex);
            sprintf(sh->data, "%d", i);
            sh->ready = 1;
            pthread_cond_signal(&sh->cond);
            pthread_mutex_unlock(&sh->mutex);
        }
        shmdt(sh);
        exit(0);
    } else {
        for (int i = 0; i < ITER; i++) {
            pthread_mutex_lock(&sh->mutex);
            while (!sh->ready)
                pthread_cond_wait(&sh->cond, &sh->mutex);
            atoi(sh->data);
            sh->ready = 0;
            pthread_cond_signal(&sh->cond);
            pthread_mutex_unlock(&sh->mutex);
        }
        gettimeofday(&end, NULL);
        double elapsed = (end.tv_sec - start.tv_sec) + (end.tv_usec - start.tv_usec) / 1000000.0;
        printf("Mutex+Cond: %.4f sec\n", elapsed);
        shmdt(sh);
        shmctl(shmid, IPC_RMID, NULL);
    }
}

void msg_method() {
    key_t key = ftok(".", 'Q');
    int msgid = msgget(key, IPC_CREAT | 0666);
    struct msgbuf msg = {1};
    struct timeval start, end;
    gettimeofday(&start, NULL);

    if (fork() == 0) {
        for (int i = 0; i < ITER; i++) {
            sprintf(msg.mtext, "%d", i);
            msgsnd(msgid, &msg, sizeof(msg.mtext), 0);
        }
        exit(0);
    } else {
        for (int i = 0; i < ITER; i++) {
            msgrcv(msgid, &msg, sizeof(msg.mtext), 0, 0);
        }
        gettimeofday(&end, NULL);
        double elapsed = (end.tv_sec - start.tv_sec) + (end.tv_usec - start.tv_usec) / 1000000.0;
        printf("MsgQueue: %.4f sec\n", elapsed);
        msgctl(msgid, IPC_RMID, NULL);
    }
}

int main() {
    sem_method();
    mutex_method();
    msg_method();
    return 0;
}
