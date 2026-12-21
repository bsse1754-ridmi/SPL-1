CC = cc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -Werror -O2

.PHONY: all test clean
all: fs_check_demo

fs_check_demo: fs_check.h fs_check.c fs_check_demo.c
	$(CC) $(CFLAGS) fs_check.c fs_check_demo.c -o $@

test: fs_check_demo
	./fs_check_demo

clean:
	rm -f fs_check_demo
