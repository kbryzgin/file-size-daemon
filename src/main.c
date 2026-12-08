#include <sys/socket.h>
#include <unistd.h>
#include <sys/un.h>
#include <stdio.h>
#include <string.h>
#include <inttypes.h>

#include "file_info.h"


#define SOCKET_PATH "/tmp/file-size.sock"
#define FILE_PATH "tests/runtime_file.txt"


int main(void) {
    // Server init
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

    int exit_status = 0;

    // Server loop
    while (1) {
        int client_fd = accept(server_fd, NULL, NULL);
        if (client_fd == - 1) {
            perror("Accept errore");
            exit_status = 1;
            break;
        }

        printf("Client file descriptor: %d\n", client_fd);

        off_t size = 0;
        char message[128];
        int length;

        if (get_file_size(FILE_PATH, &size) != 0) {
            perror("File size error");
            length = snprintf(message, sizeof(message), "ERROR\n");
        } else {
            length = snprintf(message, sizeof(message), "%jd\n", (intmax_t)size);
        }   

        if (length < 0 || (size_t)length >= sizeof(message)) {
            fprintf(stderr, "Message formatting error\n");
            close(client_fd);
            continue;
        }
    
        ssize_t sent = send(client_fd, message, (size_t)length, MSG_NOSIGNAL);
        if (sent == -1) {
            perror("Send error");
            close(client_fd);
            continue;
        }
    
        printf("Bytes sent: %zd\n", sent);
        close(client_fd);
    }

    // Server stop
    close(server_fd);
    unlink(SOCKET_PATH);

    return exit_status;
}
