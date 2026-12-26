#include <catch2/catch_test_macros.hpp>
#include "scanner.hpp"
#include <filesystem>
#include <fstream>

namespace fs = std::filesystem;

TEST_CASE("no duplicates in empty dir", "[scanner]") {
    fs::path tmp = fs::temp_directory_path() / "dupfinder_scan_empty";
    fs::create_directories(tmp);

    Scanner sc;
    sc.Traverse(tmp.string());  // should print "No duplicates found."

    fs::remove_all(tmp);
}

TEST_CASE("detects duplicate files", "[scanner]") {
    fs::path tmp = fs::temp_directory_path() / "dupfinder_scan_dups";
    fs::create_directories(tmp);

    // create two identical files
    {
        std::ofstream f1(tmp / "a.txt", std::ios::binary); f1 << "same content";
        std::ofstream f2(tmp / "b.txt", std::ios::binary); f2 << "same content";
    }

    Scanner sc;
    sc.Traverse(tmp.string());  // should print the duplicate pair

    fs::remove_all(tmp);
}   