#include <catch2/catch_test_macros.hpp>

#include <sstream>

#include "grid/Grid.h"
#include "render/AsciiRenderer.h"

TEST_CASE("ascii renderer maps palette correctly", "[render]") {
  ca::Grid g(2, ca::Boundary::FixedZero);
  g.fill_curr(0);
  g.set_curr(1, 0, 1);
  g.set_curr(0, 1, 2);

  ca::AsciiRenderer renderer({'.', '#', '@'});
  std::ostringstream oss;
  renderer.render(oss, g);

  REQUIRE(oss.str() == ".#\n@.\n");
}
