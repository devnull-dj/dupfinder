
.PHONY: all configure build run install clean rebuild

CMAKE := cmake
BUILD_DIR := build
BINARY := $(BUILD_DIR)/dupfinder

PREFIX ?= $(HOME)/.local
BINDIR ?= $(PREFIX)/bin

# Detect Homebrew OpenSSL on macOS
OPENSSL_PREFIX := $(shell brew --prefix openssl@3 2>/dev/null)

# Default target
all: build

# Configure CMake
configure:
ifeq ($(OPENSSL_PREFIX),)
	$(CMAKE) -S . -B $(BUILD_DIR)
else
	$(CMAKE) -S . -B $(BUILD_DIR) -DOPENSSL_ROOT_DIR=$(OPENSSL_PREFIX)
endif

# Build DupFinder
build: configure
	$(CMAKE) --build $(BUILD_DIR)

# Run DupFinder
# Usage: make run DIR=/path/to/directory
run: build
	./$(BINARY) $(or $(DIR),.)

# Install executable as 'dedup'
install: build
	mkdir -p $(BINDIR)
	install -m 755 $(BINARY) $(BINDIR)/dedup
	@echo "DupFinder installed to $(BINDIR)/dedup"
	@echo "Ensure $(BINDIR) is in your PATH."

# Clean build files
clean:
	rm -rf $(BUILD_DIR)

# Clean and rebuild
rebuild: clean
	$(MAKE) build
