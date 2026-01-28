#include "render/PpmRenderer.h"

#include <fstream>
#include <string>

namespace ca {

PpmRenderer::PpmRenderer(std::vector<Color> palette) : palette_(std::move(palette)) {
  if (palette_.empty()) {
    palette_ = default_palette();
  }
}

std::vector<Color> PpmRenderer::default_palette() {
  return {
      {0, 0, 0},         // 0 black
      {255, 255, 255},   // 1 white
      {255, 0, 0},       // 2 red
      {0, 255, 0},       // 3 green
      {0, 0, 255},       // 4 blue
      {255, 255, 0},     // 5 yellow
      {255, 0, 255},     // 6 magenta
      {0, 255, 255},     // 7 cyan
  };
}

Color PpmRenderer::color(Cell v) const noexcept {
  auto idx = static_cast<std::size_t>(v);
  if (idx >= palette_.size()) idx = palette_.size() - 1;
  return palette_[idx];
}

void PpmRenderer::write_frame(const Grid& grid, const std::string& path) const {
  std::ofstream out(path, std::ios::binary);
  if (!out.is_open()) {
    throw std::runtime_error("Failed to open file for PPM: " + path);
  }
  const auto n = grid.size();
  out << "P6\n" << n << " " << n << "\n255\n";
  for (Index y = 0; y < n; ++y) {
    for (Index x = 0; x < n; ++x) {
      auto c = color(grid.at_curr(x, y));
      out.put(static_cast<char>(c.r));
      out.put(static_cast<char>(c.g));
      out.put(static_cast<char>(c.b));
    }
  }
}

}  // namespace ca
