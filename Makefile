CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -g -Iinclude
TARGET = bin/riscv-decoder

SRC_DIR = src
OBJ_DIR = build

SRCS = $(wildcard $(SRC_DIR)/*.c)
OBJS = $(SRCS:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)

.PHONY: all clean test valgrind

all: directories $(TARGET)

directories:
	@mkdir -p $(OBJ_DIR) bin

$(TARGET): $(OBJS)
	$(CC) $(OBJS) -o $(TARGET)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf $(OBJ_DIR) bin

test: all
	./$(TARGET) test/programs/mixed.hex

valgrind: all
	valgrind --leak-check=full --show-leak-kinds=all ./$(TARGET) test/programs/mixed.hex