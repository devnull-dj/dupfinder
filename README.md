# DupFinder

**DupFinder** is a lightweight command-line utility written in C++ that scans directories and identifies duplicate files based on their content using SHA-256 hashing.

It recursively traverses directories, calculates file hashes, identifies files with identical content, and displays duplicate groups directly in the terminal.

The goal is to build a simple and efficient filesystem utility without unnecessary complexity or a graphical interface.

## Features

- Recursive directory traversal.
- File content hashing using SHA-256.
- Duplicate file identification based on hash comparison.
- Detects duplicates even when filenames or extensions differ.
- Displays duplicate groups directly in the terminal.
- Built with C++17 and CMake.

## Tech Stack

- **Language:** C++17
- **Build System:** CMake
- **Hashing:** OpenSSL (SHA-256)
- **Compiler:** GCC / Clang

## Project Structure

```text
dupfinder/
├── include/
│   ├── scanner.hpp
│   ├── hasher.hpp
│   └── duplicate_finder.hpp
│
├── src/
│   ├── main.cpp
│   ├── scanner.cpp
│   ├── hasher.cpp
│   └── duplicate_finder.cpp
│
├── CMakeLists.txt
├── README.md
└── .gitignore
```

## Prerequisites

Before building DupFinder, make sure you have:

- C++17 compatible compiler.
- CMake 3.16 or newer.
- OpenSSL development libraries.
- Git.

## Installation and Setup

### Prerequisites

- C++17 compatible compiler
- CMake 3.16 or newer
- OpenSSL development libraries
- GNU Make
- Git

### macOS

Install dependencies using Homebrew:

```bash
brew install cmake openssl@3
```

Clone the repository:

```bash
git clone https://github.com/YOUR_USERNAME/dupfinder.git
cd dupfinder
```

Build and install:

```bash
make
make install
```

Add the installation directory to your PATH if it isn't already configured:

```bash
echo 'export PATH="$HOME/.local/bin:$PATH"' >> ~/.zshrc
source ~/.zshrc
```

### Linux (Ubuntu / Debian / Linux Mint)

Install dependencies:

```bash
sudo apt update
sudo apt install build-essential cmake make git libssl-dev
```

Clone the repository:

```bash
git clone https://github.com/YOUR_USERNAME/dupfinder.git
cd dupfinder
```

Build and install:

```bash
make
make install
```

Add the installation directory to your PATH if necessary:

```bash
echo 'export PATH="$HOME/.local/bin:$PATH"' >> ~/.bashrc
source ~/.bashrc
```

### Fedora / RHEL

Install dependencies:

```bash
sudo dnf install gcc-c++ cmake make git openssl-devel
```

Then:

```bash
git clone https://github.com/YOUR_USERNAME/dupfinder.git
cd dupfinder

make
make install
```

## Usage

After installation, you can run DupFinder from any directory:

Scan the current directory:

```bash
dedup .
```

Scan a specific directory:

```bash
dedup /path/to/directory
```

## Alternative: Build using CMake

If you prefer not to use Make:

```bash
cmake -S . -B build
cmake --build build
```

Run directly:

```bash
./build/dupfinder .
```
