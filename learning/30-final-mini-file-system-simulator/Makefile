CC = cc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -Werror -O2
TARGET = mini_demo

all: $(TARGET)

$(TARGET): mini_fs.c mini_demo.c mini_fs.h
	$(CC) $(CFLAGS) mini_fs.c mini_demo.c -o $(TARGET)

test: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)

.PHONY: all test clean
