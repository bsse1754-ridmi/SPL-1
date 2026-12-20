CC = cc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -Werror -O2
.PHONY: all test clean
all: inode_table_demo
inode_table_demo: inode_table.c inode_table_demo.c inode_table.h
	$(CC) $(CFLAGS) inode_table.c inode_table_demo.c -o $@
test: all
	./inode_table_demo
clean:
	rm -f inode_table_demo learning15_inodes.bin
