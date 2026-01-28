#pragma once

#include <ostream>
#include <vector>

#include "grid/Grid.h"
#include "util/Types.h"

namespace ca {

class AsciiRenderer {
 public:
  explicit AsciiRenderer(std::vector<char> palette = default_palette());

  // Writes the grid to stream as lines of symbols.
  void render(std::ostream& os, const Grid& grid) const;

  static std::vector<char> default_palette();

 private:
  std::vector<char> palette_;

  char symbol(Cell v) const noexcept;
};

}  // namespace ca
