#include <stdio.h>
#include <assert.h>

#include "file_info.h"


void test_get_file_size_success(void) {
    FILE* test_file = fopen("test_file.txt", "w");
    assert(test_file != NULL);

    int written = fprintf(test_file, "Hello\n");
    assert(written == 6);
    
    int close_status = fclose(test_file);
    assert(close_status == 0);

    off_t size = 0;

    int file_size_status = get_file_size("test_file.txt", &size);
    assert(file_size_status == 0);
    assert(size == 6);
    
    int remove_status = remove("test_file.txt");
    assert(remove_status == 0);
}

int main(void) {
    test_get_file_size_success();
    
    printf("All tests passed\n");

    return 0;
}
