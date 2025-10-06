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
    int i, frames, ack_expected = 0;

    sock_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (sock_fd < 0) exit(1);

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(sock_fd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) exit(1);

    printf("Enter number of frames: ");
    scanf("%d", &frames);

    i = 0;
    while (i < frames) {
        for (int j = 0; j < WINDOW && i + j < frames; j++) {
            sprintf(buffer, "%d", i + j);
            send(sock_fd, buffer, strlen(buffer) + 1, 0);
            printf("Frame %d sent\n", i + j);
        }
        recv(sock_fd, buffer, sizeof(buffer), 0);
        int ack_no;
        sscanf(buffer, "ACK %d", &ack_no);
        printf("%s received\n", buffer);
        if (ack_no >= i + WINDOW - 1) i += WINDOW;
        else i = ack_no + 1;
    }

    close(sock_fd);
    return 0;
}
  