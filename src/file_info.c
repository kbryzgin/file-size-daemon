#include <sys/stat.h>

#include "file_info.h"


int get_file_size(const char* path, off_t* size) {
    struct stat info;   

    if (stat(path, &info) != 0) return -1;
    
    *size = info.st_size;

    return 0;
}
