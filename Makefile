# micro-db Makefile
#
# If you've used Python's setup.py or pip, this is the C equivalent.
# It tells the compiler how to build your project.
#
# Usage:
#   make          — build the project
#   make clean    — remove compiled files
#   make run      — build and run

# Compiler settings
CC = gcc
CFLAGS = -Wall -Wextra -g -Iinclude
# -Wall -Wextra: enable warnings (catches bugs early)
# -g: include debug info (for debugging with lldb/gdb)
# -Iinclude: look for header files in the include/ directory

# File lists
SRC = src/hashtable.c src/repl.c
OBJ = $(SRC:.c=.o)
TARGET = micro-db

# Default target: build the executable
all: $(TARGET)

# Link all object files into the final executable
$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $^

# Compile .c files into .o files
%.o: %.c include/microdb.h
	$(CC) $(CFLAGS) -c $< -o $@

# Build and run
run: $(TARGET)
	./$(TARGET)

# Remove all built files
clean:
	rm -f $(OBJ) $(TARGET)

.PHONY: all clean run
