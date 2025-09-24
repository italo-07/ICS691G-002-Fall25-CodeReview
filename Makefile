# Makefile for testing the subtract function
CC=gcc
CFLAGS=-Wall -Wextra -std=c99 -g

# Target to compile the test
test_subtract: test_subtract.c F2_1.c
	$(CC) $(CFLAGS) -o test_subtract test_subtract.c F2_1.c

# Target to run the test
test: test_subtract
	./test_subtract

# Clean up compiled files
clean:
	rm -f test_subtract

.PHONY: test clean