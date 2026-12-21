CC = cc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -Werror -O2
TARGET = benchmark_demo

all: $(TARGET)

$(TARGET): allocator_bench.c benchmark_demo.c allocator_bench.h
	$(CC) $(CFLAGS) allocator_bench.c benchmark_demo.c -o $(TARGET)

test: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)

.PHONY: all test clean
