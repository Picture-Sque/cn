#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#define PORT 12345
#define WINDOW 4

int main() {
    int sock_fd;
    struct sockaddr_in server_addr;
    char buffer[1024];
    int i, frames, ack_no;

    sock_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (sock_fd < 0) exit(1);

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(sock_fd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) exit(1);

    printf("Enter number of frames: ");
    scanf("%d", &frames);

    for (i = 0; i < frames; i++) {
        sprintf(buffer, "%d", i);
        send(sock_fd, buffer, strlen(buffer) + 1, 0);
        recv(sock_fd, buffer, sizeof(buffer), 0);
        sscanf(buffer, "ACK %d", &ack_no);
        printf("%s received\n", buffer);
    }

    close(sock_fd);
    return 0;
}
