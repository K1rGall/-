#pragma once

#include <vector>
#include <optional>
#include <memory>

#include "grid/Grid.h"
#include "rules/Rule.h"
#include "rules/Expression.h"
#include "util/Types.h"

namespace ca {

enum class DefaultPolicy {
  Keep,
  SetValue
};

class RuleEngine {
 public:
  RuleEngine() = default;
  RuleEngine(std::vector<Rule> rules, DefaultPolicy default_policy, Cell default_value,
             int states);

  Cell apply(const Grid& grid, Index x, Index y) const;

 private:
  std::vector<Rule> rules_;
  DefaultPolicy default_policy_{DefaultPolicy::Keep};
  Cell default_value_{0};
  int states_{1};

  Cell eval_expr(const std::string& expr, const Grid& grid, Index x, Index y) const;
};

}  // namespace ca
