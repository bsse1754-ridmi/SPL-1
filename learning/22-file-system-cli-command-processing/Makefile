CC = cc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -Werror -O2
TARGET = cli_demo

all: $(TARGET)

$(TARGET): cli_demo.c cli.c
	$(CC) $(CFLAGS) -o $@ cli_demo.c cli.c

test: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)

.PHONY: all test clean
