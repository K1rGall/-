#pragma once

#include <vector>

#include "grid/Boundary.h"
#include "util/Error.h"
#include "util/Types.h"

namespace ca {

// Square grid with double buffering: curr_ is readable, next_ is write-only
// during a step, then buffers are swapped.
class Grid {
 public:
  Grid(Index size, Boundary boundary);

  Index size() const noexcept { return size_; }
  Boundary boundary() const noexcept { return boundary_; }

  Cell get(Index x, Index y) const noexcept;
  Cell at_curr(Index x, Index y) const;      // bounds-checked
  void set_curr(Index x, Index y, Cell v);   // bounds-checked
  void set_next(Index x, Index y, Cell v);   // bounds-checked

  void fill_curr(Cell v) noexcept;
  void fill_next(Cell v) noexcept;
  void swap_buffers() noexcept;

 private:
  Index size_{};
  Boundary boundary_{Boundary::FixedZero};
  std::vector<Cell> curr_;
  std::vector<Cell> next_;

  bool in_bounds(Index x, Index y) const noexcept;
  Index wrap(Index v) const noexcept;
  Index idx(Index x, Index y) const noexcept { return y * size_ + x; }
};

}  // namespace ca
