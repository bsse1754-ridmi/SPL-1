CC = cc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -Werror -O2

.PHONY: all test clean
all: file_io_demo

file_io_demo: file_io.h file_io.c file_io_demo.c
	$(CC) $(CFLAGS) file_io.c file_io_demo.c -o $@

test: file_io_demo
	./file_io_demo

clean:
	rm -f file_io_demo
