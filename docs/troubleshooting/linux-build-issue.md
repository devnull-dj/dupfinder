# Linux Build Issue: OpenSSL Library Path

## Overview

While Building DupFinder on Linux may fail because the CMake configuration uses a hardcoded macOS-specific OpenSSL path.


## Error Message

```text
No rule to make target '/opt/homebrew/opt/openssl@3/lib/libcrypto.dylib',
needed by 'dupfinder'. Stop.
```

## Root Cause

The current CMake configuration references a Homebrew installation
path and a macOS-specific dynamic library (.dylib).

Linux typically uses shared libraries with the .so extension.
As a result, the build fails even when the OpenSSL development libraries are installed.



## Temporary Workaround
 Modify 'CMakeLists.txt' locally.

#### Open CMake configuration file to edit


Open the CMake configuration file using Nano:
```bash
nano CMakeLists.txt
```

Use the arrow keys to navigate through the file.
Press `Ctrl + W` to search for the relevant configuration lines.



#### 1. Locate OpenSSL automatically

Replace:
```cmake
set(OPENSSL_PREFIX "/opt/homebrew/opt/openssl@3")
```

With:
```cmake
find_package(OpenSSL REQUIRED)
```


#### 2. Remove the hardcoded include path
Remove the following line from `target_include_directories`:
```cmake
${OPENSSL_PREFIX}/include
```

#### 3. Update library linking
Replace:
```cmake
${OPENSSL_PREFIX}/lib/libcrypto.dylib
```

With:
```cmake
OpenSSL::Crypto
```

#### 4. Save and exit
After making the changes:

- Press `Ctrl + O` to save the file.
- Press `Enter` to confirm the filename.
- Press `Ctrl + X` to exit Nano.


#### 5. Reconfigure and rebuild
```bash
cmake -S . -B build
cmake --build build
```





