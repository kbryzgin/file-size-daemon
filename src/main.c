#include <sys/socket.h>
#include <unistd.h>
#include <stdio.h>


#define SOCKET_PATH "/tmp/file-size.sock"


int main(void) {
    int server_fd = socket(AF_UNIX, SOCK_STREAM, 0);
    if (server_fd == -1) {
        perror("Socket error");
        return 1;
    }

    printf("File descriptor: %d\n", server_fd);

    close(server_fd);

    return 0;
}
