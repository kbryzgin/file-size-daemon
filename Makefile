CC := gcc
CFLAGS := -Iinclude -Wall -Wextra -Wpedantic -std=c11 -g

.PHONY: test clean

test_file_info: tests/test_file_info.c src/file_info.c include/file_info.h
	$(CC) $(CFLAGS) tests/test_file_info.c src/file_info.c -o $@

test: test_file_info
	./test_file_info

clean:
	rm -f test_file_info test_file.txt
