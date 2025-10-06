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
    int expected = 0;

    sock_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (sock_fd < 0) exit(1);

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(sock_fd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) exit(1);
    if (listen(sock_fd, 1) < 0) exit(1);

    addr_size = sizeof(client_addr);
    new_sock = accept(sock_fd, (struct sockaddr*)&client_addr, &addr_size);
    if (new_sock < 0) exit(1);

    while (1) {
        if (recv(new_sock, buffer, sizeof(buffer), 0) <= 0) break;
        int frame_no = atoi(buffer);
        if (frame_no == expected) {
            printf("Frame %d received\n", frame_no);
            sprintf(buffer, "ACK %d", frame_no);
            send(new_sock, buffer, strlen(buffer) + 1, 0);
            expected++;
        } else {
            sprintf(buffer, "ACK %d", expected - 1);
            send(new_sock, buffer, strlen(buffer) + 1, 0);
        }
    }

    close(new_sock);
    close(sock_fd);
    return 0;
}
