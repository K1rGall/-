#pragma once

#include <vector>

#include "util/Types.h"

namespace ca {

enum class NeighborhoodKind {
  Custom,
  Moore,
  VonNeumann
};

class Neighborhood {
 public:
  Neighborhood() = default;
  explicit Neighborhood(std::vector<Coord> offsets, NeighborhoodKind kind = NeighborhoodKind::Custom);

  static Neighborhood moore(Index radius = 1);
  static Neighborhood von_neumann(Index radius = 1);

  const std::vector<Coord>& offsets() const noexcept { return offsets_; }
  NeighborhoodKind kind() const noexcept { return kind_; }

 private:
  std::vector<Coord> offsets_;
  NeighborhoodKind kind_{NeighborhoodKind::Custom};
};

}  // namespace ca
