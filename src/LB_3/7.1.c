//Программа с передачей информации локально (между процессами) посредством сокетов по TCP/IP 

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/wait.h>

#define PORT 9090
#define BUF_SIZE 1024

int main() {
    int sockfd, connfd;
    struct sockaddr_in servaddr;
    char buffer[BUF_SIZE];

    if (fork() == 0) { 
        sockfd = socket(AF_INET, SOCK_STREAM, 0);
        
        servaddr.sin_family = AF_INET;
        servaddr.sin_addr.s_addr = INADDR_ANY;
        servaddr.sin_port = htons(PORT);

        bind(sockfd, (struct sockaddr*)&servaddr, sizeof(servaddr));
        listen(sockfd, 1);
        connfd = accept(sockfd, NULL, NULL);

        for (int i = 0; i < 3; i++) {
            read(connfd, buffer, BUF_SIZE);
            printf("Server received: %s\n", buffer);
        }

        close(connfd);
        close(sockfd);
        exit(0);
    } 
    else {
        sleep(1);
        sockfd = socket(AF_INET, SOCK_STREAM, 0);

        servaddr.sin_family = AF_INET;
        servaddr.sin_port = htons(PORT);
        inet_pton(AF_INET, "127.0.0.1", &servaddr.sin_addr);

        connect(sockfd, (struct sockaddr*)&servaddr, sizeof(servaddr));

        const char *messages[] = {"Message 1", "Message 2", "Message 3"};
        for (int i = 0; i < 3; i++) {
            write(sockfd, messages[i], strlen(messages[i]) + 1);
            printf("Client sent: %s\n", messages[i]);
            sleep(1);
        }

        close(sockfd);
        wait(NULL);
    }

    return 0;
}
