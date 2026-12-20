CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -Werror -O2

all: inode_demo inode_persist

inode_demo: inode_demo.c inode_bitmap.c inode_bitmap.h
	$(CC) $(CFLAGS) inode_demo.c inode_bitmap.c -o $@

inode_persist: inode_persist.c inode_bitmap.c inode_bitmap.h
	$(CC) $(CFLAGS) inode_persist.c inode_bitmap.c -o $@

test: all
	./inode_demo
	./inode_persist init
	./inode_persist allocate
	./inode_persist show
	./inode_persist test
	./inode_persist release
	./inode_persist show

clean:
	rm -f inode_demo inode_persist learning12_inodes.bin

.PHONY: all test clean
