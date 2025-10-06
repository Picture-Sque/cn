#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#define PORT 12345

int main() {
    int sock_fd, new_sock;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_size;
    char buffer[1024];

    sock_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (sock_fd < 0) {
        printf("Socket creation failed\n");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(sock_fd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        printf("Binding Failed\n");
        exit(1);
    }

    if (listen(sock_fd, 1) < 0) {
        printf("Listen failed\n");
        exit(1);
    }
    printf("Server is listening...\n");

    addr_size = sizeof(client_addr);
    new_sock = accept(sock_fd, (struct sockaddr*)&client_addr, &addr_size);
    if (new_sock < 0) {
        printf("Accept Failed\n");
        exit(1);
    }
    printf("Client connected\n");

    recv(new_sock, buffer, sizeof(buffer), 0);
    printf("Client: %s\n", buffer);

    strcpy(buffer, "Hello from server");
    send(new_sock, buffer, strlen(buffer) + 1, 0);

    close(new_sock);
    close(sock_fd);

    return 0;
}
