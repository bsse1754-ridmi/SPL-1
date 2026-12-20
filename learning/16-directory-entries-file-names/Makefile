CC = cc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -Werror -O2
.PHONY: all test clean
all: directory_demo
directory_demo: directory.c directory_demo.c directory.h
	$(CC) $(CFLAGS) directory.c directory_demo.c -o $@
test: all
	./directory_demo
clean:
	rm -f directory_demo learning16_directory.bin
