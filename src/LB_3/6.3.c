//Программа с использованием очереди сообщений

#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <sys/wait.h>
#include <string.h>
#include <unistd.h>

#define BUF 100

struct msg_buffer {
    long msg_type;
    char msg_text[BUF];
};

int main() {
    key_t key = ftok("/tmp", 65);
    if (key == -1) {
        perror("ftok failed");
        return 1;
    }

    int msgid = msgget(key, 0666 | IPC_CREAT);
    if (msgid == -1) {
        perror("msgget failed");
        return 1;
    }

    pid_t pid = fork();
    if (pid < 0) {
        perror("fork failed");
        return 1;
    }

    if (pid == 0) {
        struct msg_buffer message;
        if (msgrcv(msgid, &message, sizeof(message), 1, 0) == -1) {
            perror("msgrcv failed");
            return 1;
        }
        printf("Child got: %s", message.msg_text);
    } else {
        struct msg_buffer message;
        message.msg_type = 1;
        strcpy(message.msg_text, "Write message\n");
        if (msgsnd(msgid, &message, sizeof(message), 0) == -1) {
            perror("msgsnd failed");
            return 1;
        }

        wait(NULL);

        if (msgctl(msgid, IPC_RMID, NULL) == -1) {
            perror("msgctl failed");
            return 1;
        }
    }

    return 0;
}

