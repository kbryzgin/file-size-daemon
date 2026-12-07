#ifndef FILE_INFO_H
#define FILE_INFO_H

#include <sys/types.h>

int get_file_size(const char* path, off_t* size);

#endif
