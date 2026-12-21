CC = cc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -Werror -O2
TARGET = fd_demo

all: $(TARGET)

$(TARGET): fd_demo.c fd_table.c
	$(CC) $(CFLAGS) -o $@ fd_demo.c fd_table.c

test: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)

.PHONY: all test clean
