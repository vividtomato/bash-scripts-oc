//Программа с передачей информации в сетевом режиме (посредством сокетов TCP/IP и UDP)

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/wait.h>
#include <sys/time.h>

#define PORT_TCP 9090
#define PORT_UDP 9091
#define BUF_SIZE 1024
#define NUM_CLIENTS 1000

int main() {
    int sockfd, connfd;
    struct sockaddr_in servaddr;
    char buffer[BUF_SIZE];
    struct timeval start, end;
    double tcp_time, udp_time;

    printf("TCP Experiment with %d clients\n", NUM_CLIENTS);
    gettimeofday(&start, NULL);
    if (fork() == 0) {
        // TCP server
        sockfd = socket(AF_INET, SOCK_STREAM, 0);
        
        int opt = 1;
        setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

        servaddr.sin_family = AF_INET;
        servaddr.sin_addr.s_addr = INADDR_ANY; 
        servaddr.sin_port = htons(PORT_TCP);

        bind(sockfd, (struct sockaddr*)&servaddr, sizeof(servaddr));
        listen(sockfd, NUM_CLIENTS);

        for (int i = 0; i < NUM_CLIENTS; i++) {
            connfd = accept(sockfd, NULL, NULL);
            read(connfd, buffer, BUF_SIZE);
            printf("TCP Server received message %d: %s\n", i + 1, buffer);
            close(connfd);
        }

        close(sockfd);
        exit(0);
    } 
    else {
        sleep(1);
        for (int i = 1; i <= NUM_CLIENTS; i++) {
            sockfd = socket(AF_INET, SOCK_STREAM, 0);

            servaddr.sin_family = AF_INET;
            servaddr.sin_port = htons(PORT_TCP);
            inet_pton(AF_INET, "127.0.0.1", &servaddr.sin_addr);

            connect(sockfd, (struct sockaddr*)&servaddr, sizeof(servaddr));

            sprintf(buffer, "TCP Message %d", i);
            write(sockfd, buffer, strlen(buffer) + 1);
            printf("TCP Client %d sent: %s\n", i, buffer);

            close(sockfd);
            sleep(0);
        }
        wait(NULL);
    }
    gettimeofday(&end, NULL);
    tcp_time = (end.tv_sec - start.tv_sec) + (end.tv_usec - start.tv_usec) / 1000000.0;
    printf("TCP Experiment took %.3f seconds\n", tcp_time);

    sleep(1);

    printf("\nUDP Experiment with %d clients\n", NUM_CLIENTS);
    gettimeofday(&start, NULL);
    if (fork() == 0) {
        // UDP server
        sockfd = socket(AF_INET, SOCK_DGRAM, 0);
        
        int opt = 1;
        setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

        servaddr.sin_family = AF_INET;
        servaddr.sin_addr.s_addr = INADDR_ANY; 
        servaddr.sin_port = htons(PORT_UDP);

        bind(sockfd, (struct sockaddr*)&servaddr, sizeof(servaddr));

        for (int i = 0; i < NUM_CLIENTS; i++) {
            recvfrom(sockfd, buffer, BUF_SIZE, 0, NULL, NULL);
            printf("UDP Server received message %d: %s\n", i + 1, buffer);
        }

        close(sockfd);
        exit(0);
    } 
    else {
        sleep(1);
        for (int i = 1; i <= NUM_CLIENTS; i++) {
            sockfd = socket(AF_INET, SOCK_DGRAM, 0);

            servaddr.sin_family = AF_INET;
            servaddr.sin_port = htons(PORT_UDP);
            inet_pton(AF_INET, "127.0.0.1", &servaddr.sin_addr);

            sprintf(buffer, "UDP Message %d", i);
            sendto(sockfd, buffer, strlen(buffer) + 1, 0, (struct sockaddr*)&servaddr, sizeof(servaddr));
            printf("UDP Client %d sent: %s\n", i, buffer);

            close(sockfd);
            sleep(0);
        }
        wait(NULL);
    }
    gettimeofday(&end, NULL);
    udp_time = (end.tv_sec - start.tv_sec) + (end.tv_usec - start.tv_usec) / 1000000.0;
    printf("UDP Experiment took %.3f seconds\n", udp_time);

    printf("\nTime difference (TCP - UDP): %.3f seconds\n", tcp_time - udp_time);

    return 0;
}

