#pragma once

#include <cstddef>
#include <cstdint>

namespace ca {

using Cell = std::uint8_t;
using Index = std::ptrdiff_t;

struct Coord {
  Index x{};
  Index y{};

  bool operator==(const Coord& other) const noexcept {
    return x == other.x && y == other.y;
  }
};

}  // namespace ca
