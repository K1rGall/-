#include "render/AsciiRenderer.h"

#include <algorithm>
#include <ostream>

namespace ca {

AsciiRenderer::AsciiRenderer(std::vector<char> palette)
    : palette_(std::move(palette)) {
  if (palette_.empty()) {
    palette_ = default_palette();
  }
}

std::vector<char> AsciiRenderer::default_palette() {
  return {'.', ':', '-', '=', '+', '*', '#', '%', '@'};
}

char AsciiRenderer::symbol(Cell v) const noexcept {
  if (v < 0) return '?';
  auto idx = static_cast<std::size_t>(v);
  if (idx >= palette_.size()) {
    return palette_.back();
  }
  return palette_[idx];
}

void AsciiRenderer::render(std::ostream& os, const Grid& grid) const {
  const auto n = grid.size();
  for (Index y = 0; y < n; ++y) {
    for (Index x = 0; x < n; ++x) {
      os << symbol(grid.at_curr(x, y));
    }
    os << '\n';
  }
}

}  // namespace ca
