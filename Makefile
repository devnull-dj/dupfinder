clang++ -std=c++20 -Wall -Wextra -Wpedantic -Iinclude src/main.cpp src/scanner.cpp src/hasher.cpp src/duplicate_finder.cpp 
-o dupfinder


# for running first time
cmake -S . -B build

#after modifying code also at staring
cmake --build build

#run
./build/dupfinder .
