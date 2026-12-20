CC = cc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -Werror -O2

.PHONY: all test clean
all: block_map_demo
block_map_demo: block_map.c block_map_demo.c block_map.h
	$(CC) $(CFLAGS) block_map.c block_map_demo.c -o $@
test: all
	./block_map_demo
clean:
	rm -f block_map_demo
