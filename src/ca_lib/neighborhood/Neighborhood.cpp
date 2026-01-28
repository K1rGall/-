#include "neighborhood/Neighborhood.h"

#include <unordered_set>

namespace ca {

namespace {
std::vector<Coord> build_moore(Index radius) {
  std::vector<Coord> result;
  result.reserve(static_cast<std::size_t>((2 * radius + 1) * (2 * radius + 1) - 1));
  for (Index dy = -radius; dy <= radius; ++dy) {
    for (Index dx = -radius; dx <= radius; ++dx) {
      if (dx == 0 && dy == 0) continue;
      result.push_back({dx, dy});
    }
  }
  return result;
}

std::vector<Coord> build_von_neumann(Index radius) {
  std::vector<Coord> result;
  result.reserve(static_cast<std::size_t>(radius * 4));
  for (Index r = 1; r <= radius; ++r) {
    result.push_back({r, 0});
    result.push_back({-r, 0});
    result.push_back({0, r});
    result.push_back({0, -r});
  }
  return result;
}
}  // namespace

Neighborhood::Neighborhood(std::vector<Coord> offsets, NeighborhoodKind kind)
    : offsets_(std::move(offsets)), kind_(kind) {}

Neighborhood Neighborhood::moore(Index radius) {
  return Neighborhood(build_moore(radius), NeighborhoodKind::Moore);
}

Neighborhood Neighborhood::von_neumann(Index radius) {
  return Neighborhood(build_von_neumann(radius), NeighborhoodKind::VonNeumann);
}

}  // namespace ca
