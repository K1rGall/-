#pragma once

#include <string>
#include <vector>

#include "grid/Grid.h"
#include "util/Types.h"

namespace ca {

// Simple arithmetic expression evaluator supporting:
// - operators: +, -, *, /
// - functions: sin, cos, abs, floor, ceil, min, max
// - cell(dx,dy): fetch neighbor value
// Expression result is double; caller clamps to state range.
class Expression {
 public:
  explicit Expression(const std::string& expr);

  double eval(const Grid& grid, Index x, Index y) const;

 private:
  enum class TokenType { Number, Cell, Func1, Func2, Op, Neg, Paren };
  enum class Func1 { Sin, Cos, Abs, Floor, Ceil };
  enum class Func2 { Min, Max };
  enum class Op { Add, Sub, Mul, Div };

  struct Token {
    TokenType type;
    double number{};
    Index dx{};
    Index dy{};
    Func1 func1{};
    Func2 func2{};
    Op op{};
  };

  std::vector<Token> rpn_;

  static bool is_alpha(char c);
  static bool is_digit(char c);
  static int precedence(Op op);
};

}  // namespace ca
