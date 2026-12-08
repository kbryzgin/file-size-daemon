#include <stdio.h>
#include <getopt.h>
#include <unistd.h>
#include <sys/types.h>
#include <fcntl.h>

#include "server.h"


static int daemonize(void) {
    pid_t pid = fork();
    if (pid == -1) {
        perror("Fork error");
        return -1;
    }

    if (pid > 0) {
        _exit(0);
    }

    if (setsid() == -1) {
        perror("Setsid error");
        return -1;
    }
    
    int fd = open("/dev/null", O_RDWR);
    if (fd == -1) {
        perror("Open error");
        return -1;
    }

    if (dup2(fd, STDIN_FILENO) == -1 ||
        dup2(fd, STDOUT_FILENO) == -1 ||
        dup2(fd, STDERR_FILENO) == -1) {
        perror("Dup2 error");
        
        if (fd > STDERR_FILENO) close(fd);
        
        return -1;
     }
    
    if (fd > STDERR_FILENO) close(fd);

    return 0;
}

int main(int argc, char* argv[]) {
    const char* socket_path = NULL;
    const char* file_path = NULL;
    int daemon_mode = 0;
    int opt;

    while((opt = getopt(argc, argv, "s:f:dh")) != -1) {
        switch (opt) {
            case 's':
                socket_path = optarg;
                break;
            
            case 'f':
                file_path = optarg;
                break;
            
            case 'd':
                daemon_mode = 1;
                break;

            case 'h':
                printf("Usage: %s -s <socket_path> -f <file_path> [-d]\n", argv[0]);
                return 0;

            default:
                return 1;
        }
    }

    if (socket_path == NULL || file_path == NULL) {
        fprintf(stderr, "Error: -s and -f a required\n");
        return 1;
    }
    
    if (optind < argc) {
        fprintf(stderr, "Error: unexpected arguments\n");
        return 1;
    }

    printf("Daemon mode: %d\n", daemon_mode);

    if (daemon_mode) {
        if (daemonize() != 0) return 1;
    }
    
    if (server_run(socket_path, file_path) != 0) return 1;
    
    return 0;
}
