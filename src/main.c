#include <sys/socket.h>
#include <unistd.h>
#include <sys/un.h>
#include <stdio.h>
#include <string.h>


#define SOCKET_PATH "/tmp/file-size.sock"


int main(void) {
    struct sockaddr_un addr;

    int server_fd = socket(AF_UNIX, SOCK_STREAM, 0);
    if (server_fd == -1) {
        perror("Socket error");
        return 1;
    }

    printf("File descriptor: %d\n", server_fd);
    
    unlink(SOCKET_PATH);

    memset(&addr, 0, sizeof(addr));
    addr.sun_family = AF_UNIX;
    strncpy(addr.sun_path, SOCKET_PATH, sizeof(addr.sun_path) - 1);

    if (bind(server_fd, (struct sockaddr*)&addr, sizeof(addr)) == -1) {
        perror("Bind error");
        close(server_fd);
        return 1;
    }

    printf("Socket successfully bound\n");

    if (listen(server_fd, 5) == -1) {
        perror("Listen error");
        close(server_fd);
        unlink(SOCKET_PATH);
        return 1;
    }

    printf("Server is listening...\n");

    int client_fd = accept(server_fd, NULL, NULL);
    if (client_fd == - 1) {
        perror("Accept error");
        close(server_fd);
        unlink(SOCKET_PATH);
        return 1;
    }

    printf("Client file descriptor: %d\n", client_fd);

    const char* message = "Test message from server\n";

    ssize_t sent = send(client_fd, message, strlen(message), MSG_NOSIGNAL);
    
    if (sent == -1) {
        perror("Send error");
        close(server_fd);
        close(client_fd);
        unlink(SOCKET_PATH);
        return 1;
    }

    printf("Bytes sent: %zd\n", sent);
    
    close(client_fd);

    close(server_fd);
    unlink(SOCKET_PATH);

    return 0;
}
