CC = cc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -Werror -O2
TARGET = integrated_demo

all: $(TARGET)

$(TARGET): integrated_fs.c integrated_demo.c integrated_fs.h
	$(CC) $(CFLAGS) integrated_fs.c integrated_demo.c -o $(TARGET)

test: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)

.PHONY: all test clean
