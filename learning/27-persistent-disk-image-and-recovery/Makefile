CC = cc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -Werror -O2
TARGET = image_demo

all: $(TARGET)

$(TARGET): image_store.c image_demo.c image_store.h
	$(CC) $(CFLAGS) image_store.c image_demo.c -o $(TARGET)

test: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)

.PHONY: all test clean
