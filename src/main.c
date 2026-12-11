#define _POSIX_C_SOURCE 200809L

#include <sys/file.h>
#include <inttypes.h>
#include <stdio.h>
#include <getopt.h>
#include <unistd.h>
#include <sys/types.h>
#include <fcntl.h>

#include "server.h"

#define PID_FILE_PATH "/tmp/file-size-daemon.pid"

static int pid_file_create(const char* path) {
    int fd = open(path, O_WRONLY | O_CREAT | O_NOFOLLOW, 0644);
    
    if (fd == -1) {
        perror("PID file open error");
        return -1;
    }

    if (flock(fd, LOCK_EX | LOCK_NB) == -1) {
        perror("PID file lock error");
        goto cleanup;
    }

    if (ftruncate(fd, 0) == -1) {
        perror("PID file truncate error");
        goto cleanup;
    }

    pid_t pid = getpid();
    if (dprintf(fd, "%jd\n", (intmax_t)pid) < 0) {
        perror("PID file write error");
        goto cleanup;
    }

    return fd;

    cleanup:
        close(fd);
        return -1;
}

static void pid_file_remove(const char* path, int fd) {
    if (unlink(path) == -1) {
        perror("PID file unlink error");
    }

    if (close(fd) == -1) {
        perror("PID file close error");
    }
}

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
    int pid_fd = -1;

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

    if (daemon_mode) {
        if (daemonize() != 0) return 1;
        
        pid_fd = pid_file_create(PID_FILE_PATH);
        if (pid_fd == -1) return 1;
    }
    
    int result = server_run(socket_path, file_path);
    if (pid_fd != -1) pid_file_remove(PID_FILE_PATH, pid_fd);
    if (result != 0) return 1;    
 
    return 0;
}
