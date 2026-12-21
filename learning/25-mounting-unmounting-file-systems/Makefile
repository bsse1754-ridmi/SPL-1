CC = cc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -Werror -O2
TARGET = mount_demo

all: $(TARGET)

$(TARGET): mount.c mount_demo.c mount.h
	$(CC) $(CFLAGS) mount.c mount_demo.c -o $(TARGET)

test: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)

.PHONY: all test clean
