CC = cc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -Werror -O2

.PHONY: all test clean
all: inode_demo
inode_demo: inode.c inode_demo.c inode.h
	$(CC) $(CFLAGS) inode.c inode_demo.c -o $@
test: all
	./inode_demo
clean:
	rm -f inode_demo
