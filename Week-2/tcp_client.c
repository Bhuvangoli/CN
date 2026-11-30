
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
    int sockfd, n;
    char buffer[80];
    struct sockaddr_in serv_addr;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd < 0) {
        perror("Socket error");
        exit(1);
    }

    bzero((char *)&serv_addr, sizeof(serv_addr));

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(8899);
    serv_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(sockfd, (struct sockaddr *)&serv_addr,
                sizeof(serv_addr)) < 0) {
        perror("Connection error");
        close(sockfd);
        exit(1);
    }

    printf("Connected to server.\n");

    for (int i = 0; i < 5; i++) {
        printf("Enter message: ");

        if (fgets(buffer, sizeof(buffer), stdin) == NULL)
            break;

        n = strlen(buffer);

        if (send(sockfd, buffer, n, 0) < 0) {
            perror("Send error");
            break;
        }

        n = recv(sockfd, buffer, sizeof(buffer) - 1, 0);

        if (n <= 0)
            break;

        buffer[n] = '\0';

        printf("Server Echo: %s", buffer);
    }

    close(sockfd);

    printf("\nDisconnected from server.\n");

    return 0;
}
