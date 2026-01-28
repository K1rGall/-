#include <catch2/catch_test_macros.hpp>

#include <unordered_set>

#include "neighborhood/Neighborhood.h"

static std::size_t unique_count(const std::vector<ca::Coord>& offsets) {
  struct Hash {
    std::size_t operator()(const ca::Coord& c) const noexcept {
      return static_cast<std::size_t>((c.x << 32) ^ static_cast<unsigned>(c.y));
    }
  };
  std::unordered_set<ca::Coord, Hash> set;
  for (auto c : offsets) set.insert(c);
  return set.size();
}

TEST_CASE("Moore neighborhood radius 1 has 8 unique offsets without center", "[neighborhood]") {
  auto nb = ca::Neighborhood::moore(1);
  REQUIRE(nb.offsets().size() == 8);
  REQUIRE(unique_count(nb.offsets()) == 8);
  for (auto c : nb.offsets()) {
    REQUIRE(!(c.x == 0 && c.y == 0));
  }
}

TEST_CASE("Von Neumann neighborhood radius 1 has 4 unique offsets", "[neighborhood]") {
  auto nb = ca::Neighborhood::von_neumann(1);
  REQUIRE(nb.offsets().size() == 4);
  REQUIRE(unique_count(nb.offsets()) == 4);
}
