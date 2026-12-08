#include <stdio.h>
#include <assert.h>
#include <errno.h>

#include "file_info.h"


void test_get_file_size_success(void) {
    off_t size = 0;

    int file_size_status = get_file_size("tests/test_file.txt", &size);
    assert(file_size_status == 0);
    assert(size == 6);
}

void test_get_file_size_not_found(void) {
    off_t size = -1;

    int file_size_status = get_file_size("no_exist_file.txt", &size);
    assert(file_size_status == -1);
    assert(errno == ENOENT);
    assert(size == -1);
}

void test_get_file_size_null_path(void) {
    off_t size = -1;

    int file_size_status = get_file_size(NULL, &size);
    assert(file_size_status == -1);
    assert(errno == EINVAL);
    assert(size == -1);
}

void test_get_file_size_null_size(void) {
    int file_size_status = get_file_size("tests/test_file.txt", NULL);
    assert(file_size_status == -1);
    assert(errno == EINVAL);
}

int main(void) {
    printf("Tests for get_file_size run...\n");
    test_get_file_size_success();
    printf("Exist file test complete\n");    

    test_get_file_size_not_found();
    printf("No exist file test complete\n");    
    
    test_get_file_size_null_path();
    printf("NULL path test complete\n");    
    
    test_get_file_size_null_size();
    printf("NULL size test complete\n");    
    
    printf("All tests passed\n");

    return 0;
}
