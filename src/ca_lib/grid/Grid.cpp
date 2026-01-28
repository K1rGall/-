#include "grid/Grid.h"

#include <algorithm>

namespace ca {

Grid::Grid(Index size, Boundary boundary)
    : size_(size), boundary_(boundary), curr_(size * size, 0), next_(size * size, 0) {
  if (size <= 0) {
    throw CaError("Grid size must be positive");
  }
}

bool Grid::in_bounds(Index x, Index y) const noexcept {
  return x >= 0 && y >= 0 && x < size_ && y < size_;
}

Index Grid::wrap(Index v) const noexcept {
  Index m = v % size_;
  return m < 0 ? m + size_ : m;
}

Cell Grid::get(Index x, Index y) const noexcept {
  if (in_bounds(x, y)) {
    return curr_[idx(x, y)];
  }
  if (boundary_ == Boundary::Wrap) {
    return curr_[idx(wrap(x), wrap(y))];
  }
  return 0;
}

Cell Grid::at_curr(Index x, Index y) const {
  if (!in_bounds(x, y)) {
    throw CaError("at_curr: index out of bounds");
  }
  return curr_[idx(x, y)];
}

void Grid::set_curr(Index x, Index y, Cell v) {
  if (!in_bounds(x, y)) {
    throw CaError("set_curr: index out of bounds");
  }
  curr_[idx(x, y)] = v;
}

void Grid::set_next(Index x, Index y, Cell v) {
  if (!in_bounds(x, y)) {
    throw CaError("set_next: index out of bounds");
  }
  next_[idx(x, y)] = v;
}

void Grid::fill_curr(Cell v) noexcept {
  std::fill(curr_.begin(), curr_.end(), v);
}

void Grid::fill_next(Cell v) noexcept {
  std::fill(next_.begin(), next_.end(), v);
}

void Grid::swap_buffers() noexcept {
  std::swap(curr_, next_);
}

}  // namespace ca
