#include <catch2/catch_test_macros.hpp>
#include "hasher.hpp"
#include <fstream>
#include <filesystem>

using namespace std;
namespace fs = filesystem;

TEST_CASE("sha256 of empty file", "[hasher]") {
    // create a temp empty file
    fs::path tmp = fs::temp_directory_path() / "dupfinder_test_empty.bin";
    { std::ofstream f(tmp); }

    std::string h = sha256(tmp.string());
    // SHA-256 of empty string is well-known
    REQUIRE(h == "e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855");

    fs::remove(tmp);
}

TEST_CASE("sha256 of known content", "[hasher]") {
    fs::path tmp = fs::temp_directory_path() / "dupfinder_test_hello.bin";
    {
        std::ofstream f(tmp, std::ios::binary);
        f << "hello";
    }

    std::string h = sha256(tmp.string());
    REQUIRE(h == "2cf24dba5fb0a30e26e83b2ac5b9e29e1b161e5c1fa7425e73043362938b9824");

    fs::remove(tmp);
}

TEST_CASE("identical files produce same hash", "[hasher]") {
    fs::path a = fs::temp_directory_path() / "dupfinder_test_a.bin";
    fs::path b = fs::temp_directory_path() / "dupfinder_test_b.bin";
    {
        std::ofstream fa(a, std::ios::binary); fa << "duplicate";
        std::ofstream fb(b, std::ios::binary); fb << "duplicate";
    }

    REQUIRE(sha256(a.string()) == sha256(b.string()));

    fs::remove(a);
    fs::remove(b);
}   