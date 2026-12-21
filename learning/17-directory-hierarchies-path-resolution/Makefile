CC = cc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -Werror -O2

.PHONY: all test clean
all: path_demo

path_demo: path_tree.h path_tree.c path_demo.c
	$(CC) $(CFLAGS) path_tree.c path_demo.c -o $@

test: path_demo
	./path_demo

clean:
	rm -f path_demo
