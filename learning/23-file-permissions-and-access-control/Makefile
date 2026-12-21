CC = cc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -Werror -O2
TARGET = permissions_demo

all: $(TARGET)

$(TARGET): permissions_demo.c permissions.c
	$(CC) $(CFLAGS) -o $@ permissions_demo.c permissions.c

test: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)

.PHONY: all test clean
