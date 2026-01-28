#include "rules/RuleEngine.h"

#include <algorithm>
#include <cmath>

#include "rules/Condition.h"

namespace ca {

RuleEngine::RuleEngine(std::vector<Rule> rules, DefaultPolicy default_policy, Cell default_value,
                       int states)
    : rules_(std::move(rules)),
      default_policy_(default_policy),
      default_value_(default_value),
      states_(states) {}

Cell RuleEngine::apply(const Grid& grid, Index x, Index y) const {
  for (const auto& rule : rules_) {
    bool match = true;
    for (const auto& cond : rule.when) {
      if (!cond.eval(grid, x, y)) {
        match = false;
        break;
      }
    }
    if (match) {
      if (rule.expr.has_value()) {
        return eval_expr(*rule.expr, grid, x, y);
      }
      return rule.then;
    }
  }

  if (default_policy_ == DefaultPolicy::Keep) {
    return grid.at_curr(x, y);
  }
  return default_value_;
}

Cell RuleEngine::eval_expr(const std::string& expr, const Grid& grid, Index x, Index y) const {
  Expression evaluator(expr);
  double value = evaluator.eval(grid, x, y);
  int iv = static_cast<int>(std::round(value));
  if (iv < 0) iv = 0;
  if (iv >= states_) iv = states_ - 1;
  return static_cast<Cell>(iv);
}

}  // namespace ca
