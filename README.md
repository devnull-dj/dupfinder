# DupFinder

A lightweight command-line utility written in C++ to find duplicate files based on their content.

DupFinder recursively scans a directory, hashes files using SHA-256, identifies files with identical content, and displays duplicate groups directly in the terminal.

## Features

- Recursively scan directories.
- Identify duplicate files using SHA-256 hashing.
- Detect duplicates regardless of filename or extension.
- Display duplicate file groups in the terminal.
- Lightweight command-line interface.

## Tech Stack

- **Language:** C++17
- **Build System:** CMake
- **Hashing:** OpenSSL (SHA-256)
- **Filesystem:** C++17 `std::filesystem`

## Project Structure

```text
dupfinder/
├── include/
│   ├── scanner.hpp
│   ├── hasher.hpp
│   └── duplicate_finder.hpp
├── src/
│   ├── main.cpp
│   ├── scanner.cpp
│   ├── hasher.cpp
│   └── duplicate_finder.cpp
├── CMakeLists.txt
├── Makefile
├── README.md
└── .gitignore
```

## Prerequisites

Before building DupFinder, make sure you have:

- A C++17-compatible compiler (GCC or Clang).
- CMake 3.16 or later.
- OpenSSL development libraries.
- Git.

### Install dependencies

**macOS**

```bash
brew install cmake openssl@3
```

**Ubuntu / Debian**

```bash
sudo apt update
sudo apt install build-essential cmake git libssl-dev
```

**Fedora**

```bash
sudo dnf install gcc-c++ cmake git openssl-devel
```

## Build

Clone the repository:

```bash
git clone https://github.com/YOUR_USERNAME/dupfinder.git
cd dupfinder
```

### Using CMake

Configure the project:

```bash
cmake -S . -B build
```

On macOS, if CMake cannot locate Homebrew OpenSSL, specify its installation path:

```bash
cmake -S . -B build -DOPENSSL_ROOT_DIR="$(brew --prefix openssl@3)"
```

Build:

```bash
cmake --build build
```

## Usage

DupFinder supports two ways of running the program.

### Option 1: Run directly from the build directory

No installation is required.

Scan the current directory:

```bash
./build/dupfinder .
```

Scan a specific directory:

```bash
./build/dupfinder /path/to/directory
```

### Option 2: Install and run using `dedup`

If you want to use DupFinder from any directory without navigating to the project folder, install it locally.

Run:

```bash
make install
```

This copies the executable to:

```text
~/.local/bin/dedup
```

Make sure `~/.local/bin` is included in your system's `PATH`.

**macOS (Zsh)**

Add this line to `~/.zshrc`:

```bash
export PATH="$HOME/.local/bin:$PATH"
```

Reload your shell:

```bash
source ~/.zshrc
```

**Linux (Bash)**

Add this line to `~/.bashrc`:

```bash
export PATH="$HOME/.local/bin:$PATH"
```

Reload your shell:

```bash
source ~/.bashrc
```

You can now run DupFinder from any directory:

```bash
dedup .
```

Or specify a directory:

```bash
dedup /path/to/directory
```

> **Note:** `make install` installs the executable, but it does not automatically modify your shell configuration or PATH. You only need to configure PATH once.

## Features

- Recursively scan directories.
- Identify duplicate files using SHA-256 hashing.
- Detect duplicates regardless of filename or extension.
- Group and display duplicate files in a terminal table.
- Interactive deletion with user confirmation (`Y/N`).
- Retain one copy while removing the remaining duplicates.

Files with identical content can be identified even when their names or extensions differ.

**Note:** DupFinder asks for user confirmation before deleting duplicate files.

## How It Works

1. Recursively scan the specified directory.
2. Collect information about discovered files.
3. Calculate SHA-256 hashes.
4. Group files with identical content.
5. Display duplicate groups in the terminal.
6. Ask the user whether to delete duplicate copies.
7. If confirmed, retain one copy and delete the remaining duplicates.

## ⚠️ Important: File Deletion Warning

DupFinder can permanently delete duplicate files after receiving user confirmation (`Y/N`).

- Review the duplicate groups carefully before confirming deletion.
- Make sure you have backups of any important files.
- DupFinder retains one copy from each duplicate group and deletes the remaining copies when you confirm.

**Warning:** File deletion is permanent. Deleted files may not be recoverable. Use DupFinder carefully and always back up important data before running deletion.

## Current Status

**Version:** 0.1.0 — Initial Release

DupFinder currently supports recursive file scanning, SHA-256-based duplicate detection, terminal output, and interactive duplicate deletion with user confirmation.

This is the first version of the project. Further improvements and features are planned.

## Future Improvements

- Parallel file hashing.
- Exclude specific directories or file extensions.
- JSON output support.
- Cross-platform release binaries.

## Output

DupFinder displays duplicate files in a terminal table.

Results are grouped by file size, with each row showing:

    Size: Size of the duplicate files in bytes.

    Files: File paths of the files identified as duplicates.

Each row represents a group of files with identical content, even if their filenames or extensions differ.


The output includes:

Size         | Files
------------------------------------------------
372732483    | /path/to/file1.mp4, /path/to/file2.mp4
164379721    | /path/to/file3.mp4, /path/to/file4.mp4

## Current Status

**Version:** 0.1.0 — Initial Release Development

The current version can recursively scan directories, calculate SHA-256 hashes, identify duplicate files, and display the results in a terminal table containing file sizes and paths.

## Contributing

Contributions, suggestions, bug reports, and improvements are welcome.

Feel free to open an issue or submit a pull request.

## Demo

Here's DupFinder identifying duplicate files directly
from the terminal.

![DupFinder Demo](docs/images/output.png)
![DupFinder Demo](docs/images/build.png)
![DupFinder Demo](docs/images/build-with-tests.png)
![DupFinder Demo](docs/images/passed-tests.png)

## License

DupFinder is licensed under the MIT License.
See the [LICENSE](LICENSE) file for details.