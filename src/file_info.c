#include <sys/stat.h>
#include <stddef.h>
#include <errno.h>

#include "file_info.h"


int get_file_size(const char* path, off_t* size) {
    struct stat info;   
    
    if (path == NULL || size == NULL) {
        errno = EINVAL;
        return -1;
    }
    
    if (stat(path, &info) != 0) return -1;
    
    *size = info.st_size;

    return 0;
}
