#include <catch2/catch_test_macros.hpp>

#include "grid/Grid.h"

TEST_CASE("grid swap buffers keeps data flow", "[grid]") {
  ca::Grid g(2, ca::Boundary::FixedZero);
  g.set_curr(0, 0, 1);
  g.set_curr(1, 1, 2);

  g.set_next(0, 0, 7);
  g.set_next(1, 0, 8);
  g.swap_buffers();

  REQUIRE(g.at_curr(0, 0) == 7);
  REQUIRE(g.at_curr(1, 0) == 8);
  // Old curr should now reside in next buffer; reading via get should show new curr.
  REQUIRE(g.get(0, 1) == 0);  // untouched cell remains zero
}

TEST_CASE("fixed zero boundary returns 0 outside", "[grid][boundary]") {
  ca::Grid g(3, ca::Boundary::FixedZero);
  g.fill_curr(1);

  REQUIRE(g.get(-1, 0) == 0);
  REQUIRE(g.get(0, -1) == 0);
  REQUIRE(g.get(3, 2) == 0);
  REQUIRE(g.get(2, 3) == 0);
}

TEST_CASE("wrap boundary wraps coordinates", "[grid][boundary]") {
  ca::Grid g(3, ca::Boundary::Wrap);
  g.fill_curr(0);
  g.set_curr(2, 0, 4);
  g.set_curr(0, 1, 7);
  g.set_curr(0, 0, 3);

  REQUIRE(g.get(-1, 0) == 4);  // wraps to (2,0)
  REQUIRE(g.get(3, 1) == 7);   // wraps to (0,1)
  REQUIRE(g.get(0, 3) == 3);   // wraps to (0,0)
}
