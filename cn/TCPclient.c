#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#define PORT 12345

int main() {
    int sock_fd;
    struct sockaddr_in server_addr;
    char buffer[1024];

    sock_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (sock_fd < 0) {
        printf("Socket creation failed\n");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(sock_fd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        printf("Connection failed\n");
        exit(1);
    }
    printf("Connected to server\n");

    strcpy(buffer, "Hello from client");
    send(sock_fd, buffer, strlen(buffer) + 1, 0);

    recv(sock_fd, buffer, sizeof(buffer), 0);
    printf("Server: %s\n", buffer);

    close(sock_fd);

    return 0;
}
