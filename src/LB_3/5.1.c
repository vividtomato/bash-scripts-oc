//Программа с разделением памяти и синхронизацией между независимыми процессами на запись-чтение чеоез семафоры

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/sem.h>

int main() {
    key_t key = ftok(".", 'S');
    int shmid = shmget(key, 1024, IPC_CREAT | 0666);
    int semid = semget(key, 2, IPC_CREAT | 0666);
    semctl(semid, 0, SETVAL, 1);
    semctl(semid, 1, SETVAL, 0);

    if (fork() == 0) {
        char *shm = shmat(shmid, NULL, 0);
        struct sembuf p = {0, -1, 0};
        struct sembuf v = {1, 1, 0};
        for (int i = 0; i < 5; i++) {
            semop(semid, &p, 1);
            sprintf(shm, "Msg %d", i);
            printf("Writer: %s\n", shm);
            semop(semid, &v, 1);
            sleep(1);
        }
        shmdt(shm);
    } else {
        char *shm = shmat(shmid, NULL, 0);
        struct sembuf p = {1, -1, 0}; 
        struct sembuf v = {0, 1, 0};
        for (int i = 0; i < 5; i++) {
            semop(semid, &p, 1);
            printf("Reader: %s\n", shm);
            semop(semid, &v, 1);
        }
        shmdt(shm);
        shmctl(shmid, IPC_RMID, NULL);
        semctl(semid, 0, IPC_RMID);
        semctl(semid, 1, IPC_RMID);
    }
    return 0;
}
