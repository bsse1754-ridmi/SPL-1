CC = cc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -Werror -O2
TARGET = journal_demo

all: $(TARGET)

$(TARGET): journal_demo.c journal.c
	$(CC) $(CFLAGS) -o $@ journal_demo.c journal.c

test: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)

.PHONY: all test clean
