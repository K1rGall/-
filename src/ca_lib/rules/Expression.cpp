#include "rules/Expression.h"

#include <algorithm>
#include <cmath>
#include <cctype>
#include <stdexcept>
#include <string>
#include <string_view>

namespace ca {

int Expression::precedence(Op op) {
  switch (op) {
    case Op::Add:
    case Op::Sub:
      return 1;
    case Op::Mul:
    case Op::Div:
      return 2;
  }
  return 0;
}

bool Expression::is_alpha(char c) { return std::isalpha(static_cast<unsigned char>(c)) != 0; }
bool Expression::is_digit(char c) { return std::isdigit(static_cast<unsigned char>(c)) != 0; }

Expression::Expression(const std::string& expr) {
  std::vector<Token> output;
  std::vector<Token> ops;
  std::size_t i = 0;
  auto push_op = [&](Op op) {
    Token t{TokenType::Op};
    t.op = op;
    while (!ops.empty() && ops.back().type == TokenType::Op &&
           precedence(ops.back().op) >= precedence(op)) {
      output.push_back(ops.back());
      ops.pop_back();
    }
    ops.push_back(t);
  };

  while (i < expr.size()) {
    char c = expr[i];
    if (std::isspace(static_cast<unsigned char>(c))) {
      ++i;
      continue;
    }
    if (c == '+' || c == '-' || c == '*' || c == '/') {
      bool unary = (c == '-') &&
                   (output.empty() || output.back().type == TokenType::Op ||
                    output.back().type == TokenType::Func1 || output.back().type == TokenType::Func2 ||
                    output.back().type == TokenType::Neg || output.back().type == TokenType::Cell);
      if (unary) {
        Token t{TokenType::Neg};
        ops.push_back(t);
        ++i;
        continue;
      }
      if (c == '+') push_op(Op::Add);
      if (c == '-') push_op(Op::Sub);
      if (c == '*') push_op(Op::Mul);
      if (c == '/') push_op(Op::Div);
      ++i;
      continue;
    }
    if (c == '(') {
      Token t{TokenType::Paren};
      ops.push_back(t);
      ++i;
      continue;
    }
    if (c == ')') {
      while (!ops.empty() && ops.back().type != TokenType::Paren) {
        output.push_back(ops.back());
        ops.pop_back();
      }
      if (ops.empty()) throw std::runtime_error("mismatched parentheses");
      ops.pop_back();
      ++i;
      continue;
    }
    if (is_digit(c) || c == '.') {
      std::size_t pos = i;
      while (pos < expr.size() && (is_digit(expr[pos]) || expr[pos] == '.')) ++pos;
      double val = std::stod(expr.substr(i, pos - i));
      output.push_back(Token{TokenType::Number, val});
      i = pos;
      continue;
    }
    if (is_alpha(c)) {
      std::size_t pos = i;
      while (pos < expr.size() && (is_alpha(expr[pos]) || is_digit(expr[pos]) || expr[pos] == '_')) ++pos;
      std::string ident = expr.substr(i, pos - i);
      if (ident == "sin" || ident == "cos" || ident == "abs" || ident == "floor" || ident == "ceil") {
        Token t{TokenType::Func1};
        if (ident == "sin") t.func1 = Func1::Sin;
        if (ident == "cos") t.func1 = Func1::Cos;
        if (ident == "abs") t.func1 = Func1::Abs;
        if (ident == "floor") t.func1 = Func1::Floor;
        if (ident == "ceil") t.func1 = Func1::Ceil;
        ops.push_back(t);
        i = pos;
        if (i >= expr.size() || expr[i] != '(') throw std::runtime_error("expected '(' after func");
        continue;
      }
      if (ident == "min" || ident == "max") {
        Token t{TokenType::Func2};
        t.func2 = ident == "min" ? Func2::Min : Func2::Max;
        ops.push_back(t);
        i = pos;
        if (i >= expr.size() || expr[i] != '(') throw std::runtime_error("expected '(' after func");
        continue;
      }
      if (ident == "cell") {
        // Expect cell(dx,dy)
        i = pos;
        if (i >= expr.size() || expr[i] != '(') throw std::runtime_error("expected '(' after cell");
        ++i;  // skip '('
        // parse dx
        std::size_t start = i;
        while (i < expr.size() && (expr[i] == '-' || is_digit(expr[i]))) ++i;
        Index dx = static_cast<Index>(std::stoll(expr.substr(start, i - start)));
        if (i >= expr.size() || expr[i] != ',') throw std::runtime_error("expected ',' in cell");
        ++i;
        start = i;
        while (i < expr.size() && (expr[i] == '-' || is_digit(expr[i]))) ++i;
        Index dy = static_cast<Index>(std::stoll(expr.substr(start, i - start)));
        if (i >= expr.size() || expr[i] != ')') throw std::runtime_error("expected ')' after cell");
        ++i;
        Token t{TokenType::Cell};
        t.dx = dx;
        t.dy = dy;
        output.push_back(t);
        continue;
      }
      throw std::runtime_error("unknown identifier: " + ident);
    }
    throw std::runtime_error("unexpected char in expr");
  }

  while (!ops.empty()) {
    if (ops.back().type == TokenType::Paren) {
      throw std::runtime_error("mismatched parentheses");
    }
    output.push_back(ops.back());
    ops.pop_back();
  }
  rpn_ = std::move(output);
}

double Expression::eval(const Grid& grid, Index x, Index y) const {
  std::vector<double> st;
  st.reserve(rpn_.size());
  for (const auto& t : rpn_) {
    switch (t.type) {
      case TokenType::Number:
        st.push_back(t.number);
        break;
      case TokenType::Cell:
        st.push_back(static_cast<double>(grid.get(x + t.dx, y + t.dy)));
        break;
      case TokenType::Func1: {
        if (st.empty()) throw std::runtime_error("stack underflow func1");
        double v = st.back();
        st.pop_back();
        switch (t.func1) {
          case Func1::Sin:
            st.push_back(std::sin(v));
            break;
          case Func1::Cos:
            st.push_back(std::cos(v));
            break;
          case Func1::Abs:
            st.push_back(std::fabs(v));
            break;
          case Func1::Floor:
            st.push_back(std::floor(v));
            break;
          case Func1::Ceil:
            st.push_back(std::ceil(v));
            break;
        }
        break;
      }
      case TokenType::Func2: {
        if (st.size() < 2) throw std::runtime_error("stack underflow func2");
        double b = st.back();
        st.pop_back();
        double a = st.back();
        st.pop_back();
        switch (t.func2) {
          case Func2::Min:
            st.push_back(std::min(a, b));
            break;
          case Func2::Max:
            st.push_back(std::max(a, b));
            break;
        }
        break;
      }
      case TokenType::Op: {
        if (st.size() < 2) throw std::runtime_error("stack underflow op");
        double b = st.back();
        st.pop_back();
        double a = st.back();
        st.pop_back();
        switch (t.op) {
          case Op::Add:
            st.push_back(a + b);
            break;
          case Op::Sub:
            st.push_back(a - b);
            break;
          case Op::Mul:
            st.push_back(a * b);
            break;
          case Op::Div:
            st.push_back(b == 0.0 ? 0.0 : a / b);
            break;
        }
        break;
      }
      case TokenType::Neg: {
        if (st.empty()) throw std::runtime_error("stack underflow neg");
        double v = st.back();
        st.back() = -v;
        break;
      }
    }
  }
  if (st.empty()) throw std::runtime_error("empty expression");
  return st.back();
}

}  // namespace ca
