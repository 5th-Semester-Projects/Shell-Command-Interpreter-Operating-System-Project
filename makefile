all:
	# ============================================================================
# Makefile for CASH-X Shell
# ============================================================================
# Custom Advanced Shell - eXtended
# Authors: Muhammad Maauz Mansoor, Muhammad Zain Riaz, Zahid Zafar
# ============================================================================

# Compiler and flags
CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -Iinclude -D_GNU_SOURCE
LDFLAGS = -pthread -lm

# Directories
SRC_DIR = src
BUILD_DIR = build
INCLUDE_DIR = include

# Target executable
TARGET = cashx

# Source files
SOURCES = $(SRC_DIR)/main.c \
          $(SRC_DIR)/core/interpreter.c \
          $(SRC_DIR)/core/executor.c \
          $(SRC_DIR)/core/tokenizer.c \
          $(SRC_DIR)/core/allocator.c \
          $(SRC_DIR)/builtins/cmd_cd.c \
          $(SRC_DIR)/builtins/cmd_pwd.c \
          $(SRC_DIR)/builtins/cmd_echo.c \
          $(SRC_DIR)/builtins/cmd_calc.c \
          $(SRC_DIR)/builtins/cmd_search.c \
          $(SRC_DIR)/builtins/cmd_count.c \
          $(SRC_DIR)/builtins/cmd_shell.c \
          $(SRC_DIR)/system/pipes.c \
          $(SRC_DIR)/system/redirection.c \
          $(SRC_DIR)/system/processes.c \
          $(SRC_DIR)/system/jobs.c \
          $(SRC_DIR)/system/supervisor.c \
          $(SRC_DIR)/memory/shared.c \
          $(SRC_DIR)/memory/env.c \
          $(SRC_DIR)/memory/history.c \
          $(SRC_DIR)/threads/logger_thread.c \
          $(SRC_DIR)/threads/monitor_thread.c

# Object files
OBJECTS = $(SOURCES:$(SRC_DIR)/%.c=$(BUILD_DIR)/%.o)

# Default target
all: $(TARGET)

# Create build directories
$(BUILD_DIR):
	@mkdir -p $(BUILD_DIR)
	@mkdir -p $(BUILD_DIR)/core
	@mkdir -p $(BUILD_DIR)/builtins
	@mkdir -p $(BUILD_DIR)/system
	@mkdir -p $(BUILD_DIR)/memory
	@mkdir -p $(BUILD_DIR)/threads

# Link object files to create executable
$(TARGET): $(BUILD_DIR) $(OBJECTS)
	$(CC) $(OBJECTS) -o $(TARGET) $(LDFLAGS)
	@echo "Build complete: $(TARGET)"

# Compile source files to object files
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
	$(CC) $(CFLAGS) -c $< -o $@

# Debug build
debug: CFLAGS += -g -DDEBUG -O0
debug: clean all

# Release build with optimizations
release: CFLAGS += -O3 -DNDEBUG
release: clean all

# Clean build artifacts
clean:
	rm -rf $(BUILD_DIR) $(TARGET)
	@echo "Clean complete"

# Install (copy to /usr/local/bin)
install: $(TARGET)
	@echo "Installing $(TARGET) to /usr/local/bin..."
	sudo cp $(TARGET) /usr/local/bin/
	@echo "Installation complete"

# Uninstall
uninstall:
	@echo "Uninstalling $(TARGET)..."
	sudo rm -f /usr/local/bin/$(TARGET)
	@echo "Uninstall complete"

# Run the shell
run: $(TARGET)
	./$(TARGET)

# Check for memory leaks with valgrind
valgrind: debug
	valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./$(TARGET)

# Help
help:
	@echo "CASH-X Shell Makefile"
	@echo ""
	@echo "Available targets:"
	@echo "  all       - Build the project (default)"
	@echo "  debug     - Build with debug symbols"
	@echo "  release   - Build with optimizations"
	@echo "  clean     - Remove build artifacts"
	@echo "  install   - Install to /usr/local/bin"
	@echo "  uninstall - Remove from /usr/local/bin"
	@echo "  run       - Build and run the shell"
	@echo "  valgrind  - Run with valgrind for memory checking"
	@echo "  help      - Show this help message"

.PHONY: all debug release clean install uninstall run valgrind help
