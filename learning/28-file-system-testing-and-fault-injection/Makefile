CC = cc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -Werror -O2
TARGET = fault_demo

all: $(TARGET)

$(TARGET): fault_fs.c fault_demo.c fault_fs.h
	$(CC) $(CFLAGS) fault_fs.c fault_demo.c -o $(TARGET)

test: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)

.PHONY: all test clean
