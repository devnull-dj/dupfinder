
cmake_minimum_required(VERSION 3.16)

project(dupfinder VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(dupfinder
    src/main.cpp
    src/scanner.cpp
    src/hasher.cpp
    src/duplicate_finder.cpp
)

target_include_directories(dupfinder PRIVATE
    ${PROJECT_SOURCE_DIR}/include
)

target_compile_options(dupfinder PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)
