#define _POSIX_C_SOURCE 200809L

#include <sys/socket.h>
#include <unistd.h>
#include <sys/un.h>
#include <stdio.h>
#include <string.h>
#include <inttypes.h>
#include <errno.h>
#include <signal.h>

#include "file_info.h"
#include "server.h"


static volatile sig_atomic_t running = 1;

static void signal_handler(int signum) {
    (void)signum;
    running = 0;
}

int server_run(const char* socket_path, const char* file_path) {
    if (socket_path == NULL || file_path == NULL) {
        errno = EINVAL;
        return -1;
    }

    struct sigaction sa = {0};
    
    sa.sa_handler = signal_handler;
    sigemptyset(&sa.sa_mask);

    if (sigaction(SIGINT, &sa, NULL) == -1 ||
        sigaction(SIGTERM, &sa, NULL) == -1) {
        perror("Sigaction error");
        return -1;
    }
    
    /* Server init */
    struct sockaddr_un addr;
    if (strlen(socket_path) >= sizeof(addr.sun_path)) {
        errno = ENAMETOOLONG;
        return -1;
    }

    int server_fd = socket(AF_UNIX, SOCK_STREAM, 0);
    if (server_fd == -1) {
        perror("Socket error");
        return -1;
    }

    printf("File descriptor: %d\n", server_fd);
    
    unlink(socket_path);

    memset(&addr, 0, sizeof(addr));
    addr.sun_family = AF_UNIX;
    strncpy(addr.sun_path, socket_path, sizeof(addr.sun_path) - 1);

    if (bind(server_fd, (struct sockaddr*)&addr, sizeof(addr)) == -1) {
        perror("Bind error");
        close(server_fd);
        return -1;
    }

    printf("Socket successfully bound\n");

    if (listen(server_fd, 5) == -1) {
        perror("Listen error");
        close(server_fd);
        unlink(socket_path);
        return -1;
    }

    printf("Server is listening...\n");

    int exit_status = 0;

    /* Server loop */
    while (running) {
        int client_fd = accept(server_fd, NULL, NULL);
        if (client_fd == - 1) {
            if (errno == EINTR) continue;
            perror("Accept error");
            exit_status = -1;
            break;
        }

        printf("Client file descriptor: %d\n", client_fd);

        off_t size = 0;
        char message[128];
        int length;

        if (get_file_size(file_path, &size) != 0) {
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

    /* Server stop */
    close(server_fd);
    unlink(socket_path);

    return exit_status;
}
