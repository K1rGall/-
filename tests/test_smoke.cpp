#include <catch2/catch_test_macros.hpp>

#include "core/Version.h"

TEST_CASE("version string is not empty", "[core][smoke]") {
  REQUIRE_FALSE(ca::version().empty());
}
