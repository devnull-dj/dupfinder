
.PHONY: all configure build run clean rebuild install

CMAKE := cmake
BUILD_DIR := build
BINARY := $(BUILD_DIR)/dupfinder
INSTALL_DIR := $(HOME)/.local/bin

# Detect Homebrew OpenSSL on macOS
OPENSSL_PREFIX := $(shell brew --prefix openssl@3 2>/dev/null)

# Configure CMake
configure:
ifeq ($(OPENSSL_PREFIX),)
	$(CMAKE) -S . -B $(BUILD_DIR)
else
	$(CMAKE) -S . -B $(BUILD_DIR) -DOPENSSL_ROOT_DIR=$(OPENSSL_PREFIX)
endif

# Build project
build:
	$(CMAKE) --build $(BUILD_DIR)

# Default target
all: configure build

# Run utility
run: build
	./$(BINARY) $(or $(DIR),.)

# Clean build files
clean:
	rm -rf $(BUILD_DIR)

# Rebuild project
rebuild: clean all

# Install executable
install: build
	mkdir -p $(INSTALL_DIR)
	cp $(BINARY) $(INSTALL_DIR)/dedup
	@echo "DupFinder installed to $(INSTALL_DIR)/dedup"
	@echo "Make sure $(INSTALL_DIR) is in your PATH."
