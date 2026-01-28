#pragma once

#include <cstdint>
#include <optional>
#include <string>
#include <vector>

#include "grid/Boundary.h"
#include "neighborhood/Neighborhood.h"
#include "rules/Condition.h"
#include "rules/Rule.h"
#include "rules/RuleEngine.h"
#include "util/Types.h"

namespace ca {

enum class NeighborhoodType { Moore, VonNeumann, Custom };

struct GridConfig {
  Index size{};
  int states{};
  Boundary boundary{Boundary::FixedZero};
};

struct NeighborhoodConfig {
  NeighborhoodType type{NeighborhoodType::Moore};
  Index radius{1};
  std::vector<Coord> custom_offsets;
};

struct DefaultRuleConfig {
  DefaultPolicy policy{DefaultPolicy::Keep};
  Cell value{0};
};

enum class InitType { None, Random, Cells };

struct RandomInitConfig {
  std::uint32_t seed{0};
  std::vector<double> probabilities;  // size == states
};

struct CellSeed {
  Index x{};
  Index y{};
  Cell v{};
};

struct CellsInitConfig {
  std::vector<CellSeed> cells;
};

struct InitConfig {
  InitType type{InitType::None};
  RandomInitConfig random{};
  CellsInitConfig cells{};
};

struct Config {
  GridConfig grid;
  NeighborhoodConfig neighborhood;
  std::vector<Rule> rules;
  DefaultRuleConfig default_rule;
  InitConfig init;
};

}  // namespace ca
