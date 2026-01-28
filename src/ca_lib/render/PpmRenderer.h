#pragma once

#include <cstdint>
#include <string>
#include <vector>

#include "grid/Grid.h"
#include "util/Types.h"

namespace ca {

struct Color {
  std::uint8_t r;
  std::uint8_t g;
  std::uint8_t b;
};

class PpmRenderer {
 public:
  explicit PpmRenderer(std::vector<Color> palette = default_palette());

  // Write binary PPM (P6) frame for the current grid buffer.
  void write_frame(const Grid& grid, const std::string& path) const;

  static std::vector<Color> default_palette();

 private:
  std::vector<Color> palette_;

  Color color(Cell v) const noexcept;
};

}  // namespace ca
