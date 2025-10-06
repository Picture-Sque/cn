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
    socklen_t addr_size;
    char buffer[1024];

    sock_fd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sock_fd < 0) {
        printf("Socket creation failed\n");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    addr_size = sizeof(server_addr);
    strcpy(buffer, "Hello from client");
    sendto(sock_fd, buffer, strlen(buffer) + 1, 0, (struct sockaddr*)&server_addr, addr_size);

    recvfrom(sock_fd, buffer, sizeof(buffer), 0, (struct sockaddr*)&server_addr, &addr_size);
    printf("Server: %s\n", buffer);

    close(sock_fd);
    return 0;
}
