#include <stdio.h>
#include <getopt.h>

#include "server.h"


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
    
    if (server_run(socket_path, file_path) != 0) return 1;
    
    return 0;
}
