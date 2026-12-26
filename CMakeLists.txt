cmake_minimum_required(VERSION 3.16)
project(dupfinder VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(OPENSSL_PREFIX "/opt/homebrew/opt/openssl@3")

# --- Core library ---
add_library(dupfinder_core STATIC
    src/scanner.cpp
    src/hasher.cpp
)
target_include_directories(dupfinder_core PUBLIC
    ${PROJECT_SOURCE_DIR}/include
    ${OPENSSL_PREFIX}/include
)
target_link_libraries(dupfinder_core PUBLIC
    ${OPENSSL_PREFIX}/lib/libcrypto.dylib
)

# --- Main executable ---
add_executable(dupfinder src/main.cpp)
target_link_libraries(dupfinder PRIVATE dupfinder_core)
target_compile_options(dupfinder PRIVATE -Wall -Wextra -Wpedantic)

# --- Tests ---
option(BUILD_TESTS "Build tests" ON)
if(BUILD_TESTS)
    include(FetchContent)
    FetchContent_Declare(Catch2
        GIT_REPOSITORY https://github.com/catchorg/Catch2.git
        GIT_TAG v3.7.0
    )
    FetchContent_MakeAvailable(Catch2)

    add_executable(tests
        tests/hasher_test.cpp
        tests/scanner_test.cpp
    )
    target_link_libraries(tests PRIVATE
        dupfinder_core
        Catch2::Catch2WithMain
    )

    include(CTest)
    add_test(NAME tests COMMAND tests)
endif()