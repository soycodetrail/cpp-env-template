#include <catch2/catch_test_macros.hpp>
#include "hello.h"

TEST_CASE("greet returns Hello, world!", "[hello]") {
    REQUIRE(greet() == "Hello, world!");
}
