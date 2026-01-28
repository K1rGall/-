#include "rules/Condition.h"

namespace ca {

namespace {
bool compare(Cell lhs, Cell rhs, Op op) noexcept {
  switch (op) {
    case Op::EQ:
      return lhs == rhs;
    case Op::NE:
      return lhs != rhs;
    case Op::LT:
      return lhs < rhs;
    case Op::GT:
      return lhs > rhs;
    case Op::LE:
      return lhs <= rhs;
    case Op::GE:
      return lhs >= rhs;
  }
  return false;
}
}  // namespace

bool Condition::eval(const Grid& grid, Index x, Index y) const noexcept {
  auto cell = grid.get(x + dx, y + dy);
  return compare(cell, value, op);
}

}  // namespace ca
