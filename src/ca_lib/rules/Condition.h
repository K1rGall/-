#pragma once

#include "grid/Grid.h"
#include "util/Types.h"

namespace ca {

enum class Op { EQ, NE, LT, GT, LE, GE };

struct Condition {
  Index dx{};
  Index dy{};
  Op op{Op::EQ};
  Cell value{};

  bool eval(const Grid& grid, Index x, Index y) const noexcept;
};

}  // namespace ca
