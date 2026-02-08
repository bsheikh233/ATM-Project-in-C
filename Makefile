# ATM System Makefile
# Native compilation only

# Compiler settings
CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -g
LDFLAGS =

# Directories
SRC_DIR = src
BUILD_DIR = build

# Source files
SOURCES = $(SRC_DIR)/main.c \
          $(SRC_DIR)/account.c \
          $(SRC_DIR)/transaction.c \
          $(SRC_DIR)/menu.c \
          $(SRC_DIR)/admin.c

# Output names
TARGET = atm

# Default target: build native executable
all: native

# Native build (Windows/Linux/Mac)
native: $(BUILD_DIR)
	$(CC) $(CFLAGS) $(SOURCES) -o $(BUILD_DIR)/$(TARGET) $(LDFLAGS)
	@echo "Build complete: $(BUILD_DIR)/$(TARGET)"

# Windows specific
windows: $(BUILD_DIR)
	$(CC) $(CFLAGS) $(SOURCES) -o $(BUILD_DIR)/$(TARGET).exe $(LDFLAGS)
	@echo "Build complete: $(BUILD_DIR)/$(TARGET).exe"

# Create directories
$(BUILD_DIR):
	mkdir -p $(BUILD_DIR) 2> /dev/null || mkdir $(BUILD_DIR)

# Clean build artifacts
clean:
	rm -rf $(BUILD_DIR)
	@echo "Cleaned build directory."

# Run the program (native)
run: native
	./$(BUILD_DIR)/$(TARGET)

# Debug build
debug: CFLAGS += -DDEBUG
debug: native

# Help
help:
	@echo "ATM System - Build Options:"
	@echo "  make          - Build native executable"
	@echo "  make native   - Build native executable"
	@echo "  make windows  - Build Windows .exe"
	@echo "  make run      - Build and run native"
	@echo "  make clean    - Remove build artifacts"
	@echo "  make debug    - Build with debug symbols"

.PHONY: all native windows clean run debug help
