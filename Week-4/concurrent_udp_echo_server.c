
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <sys/wait.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <signal.h>

int main() {
    int sockfd, n;
    char buffer[1024];
    struct sockaddr_in serv_addr, cli_addr;
    socklen_t cli_len;

    sockfd = socket(AF_INET, SOCK_DGRAM, 0);

    if (sockfd < 0) {
        perror("Socket error");
        exit(1);
    }

    bzero((char *)&serv_addr, sizeof(serv_addr));

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(8899);
    serv_addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(sockfd, (struct sockaddr *)&serv_addr,
             sizeof(serv_addr)) < 0) {
        perror("Bind error");
        close(sockfd);
        exit(1);
    }

    printf("Concurrent UDP Echo Server is running...\n");

    signal(SIGCHLD, SIG_IGN);

    while (1) {
        cli_len = sizeof(cli_addr);

        n = recvfrom(sockfd, buffer, sizeof(buffer) - 1, 0,
                     (struct sockaddr *)&cli_addr, &cli_len);

        if (n < 0) {
            perror("Receive error");
            continue;
        }

        buffer[n] = '\0';

        if (fork() == 0) {
            printf("Client %s:%d: %s\n",
                   inet_ntoa(cli_addr.sin_addr),
                   ntohs(cli_addr.sin_port), buffer);

            sendto(sockfd, buffer, n, 0,
                   (struct sockaddr *)&cli_addr, cli_len);

            close(sockfd);
            exit(0);
        }
    }

    close(sockfd);
    return 0;
}
