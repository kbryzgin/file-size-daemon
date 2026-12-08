#include "server.h"

int main(void) {
    if (server_run("/tmp/file-size.sock", "tests/runtime_file.txt") != 0) return 1;
    
    return 0;
}
