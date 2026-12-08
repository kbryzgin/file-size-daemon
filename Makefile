CC := gcc
CFLAGS := -Iinclude -Wall -Wextra -Wpedantic -std=c11 -g

TARGET := file-size-daemon
SRC := src/main.c src/server.c src/file_info.c
HEADERS := include/server.h include/file_info.h

.PHONY: all test clean

$(TARGET): $(SRC) $(HEADERS)
	$(CC) $(CFLAGS) $(SRC) -o $@

test_file_info: tests/test_file_info.c src/file_info.c include/file_info.h
	$(CC) $(CFLAGS) tests/test_file_info.c src/file_info.c -o $@

test: test_file_info
	./test_file_info

clean:
	rm -f $(TARGET) test_file_info
