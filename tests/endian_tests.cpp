#include <catch2/catch_test_macros.hpp>
#include "endian.hpp"


TEST_CASE("be16 decodes big-endian") {
    const unsigned char buf[] = { 0x01, 0x02 };
    REQUIRE(be16(buf) == 0x0102);
}

TEST_CASE("be32 decodes big-endian") {

    SECTION("Normal test with 4 bytes") {
        const unsigned char buf[] = { 0x01, 0x02, 0x03, 0x04 };
        REQUIRE(be32(buf) == 0x01020304);
    }

    SECTION("High bit case") {
        const unsigned char buf[] = { 0xFF, 0xFF, 0xFF, 0xFF }; 
        REQUIRE(be32(buf) == 0xFFFFFFFF); 
    }

    SECTION("Reading at offset") { 
        const unsigned char buf[] = { 0xAA, 0x01, 0x02, 0x03, 0x04, 0xBB };
        REQUIRE(be32(buf + 1) == 0x01020304); 
    }
}

TEST_CASE("be48 decodes big-endian") {

    SECTION("Normal test with 6 bytes") {
        const unsigned char buf[] = { 0x01, 0x02, 0x03, 0x04, 0x05, 0x06 };
        REQUIRE(be48(buf) == 0x010203040506);
    }

    SECTION("High bit case") {
        const unsigned char buf[] = { 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF };
        REQUIRE(be48(buf) == 0xFFFFFFFFFFFF);
    }

    SECTION("Reading at offset") {
        const unsigned char buf[] = { 0xAA, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0xBB };
        REQUIRE(be48(buf + 1) == 0x010203040506);
    }
}

TEST_CASE("be64 decodes big-endian") {

    SECTION("Normal test with 8 bytes") {
        const unsigned char buf[] = { 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08 };
        REQUIRE(be64(buf) == 0x0102030405060708);
    }

    SECTION("High bit case") {
        const unsigned char buf[] = { 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF };
        REQUIRE(be64(buf) == 0xFFFFFFFFFFFFFFFF);
    }

    SECTION("Reading at offset") {
        const unsigned char buf[] = { 0xAA, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0xBB };
        REQUIRE(be64(buf + 1) == 0x0102030405060708);
    }
}