#pragma once

#include <vector>
#include <optional>
#include <string>

#include "rules/Condition.h"
#include "util/Types.h"

namespace ca {

struct Rule {
  std::vector<Condition> when;
  Cell then{};
  std::optional<std::string> expr;  // optional analytic expression
};

}  // namespace ca
