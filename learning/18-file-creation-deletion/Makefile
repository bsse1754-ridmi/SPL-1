CC = cc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -Werror -O2

.PHONY: all test clean
all: lifecycle_demo

lifecycle_demo: file_lifecycle.h file_lifecycle.c lifecycle_demo.c
	$(CC) $(CFLAGS) file_lifecycle.c lifecycle_demo.c -o $@

test: lifecycle_demo
	./lifecycle_demo

clean:
	rm -f lifecycle_demo
