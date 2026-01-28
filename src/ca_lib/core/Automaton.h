#pragma once

#include "grid/Grid.h"
#include "neighborhood/Neighborhood.h"
#include "rules/RuleEngine.h"

namespace ca {

class Automaton {
 public:
  Automaton(Grid grid, Neighborhood neighborhood, RuleEngine engine);

  const Grid& grid() const noexcept { return grid_; }
  Grid& grid() noexcept { return grid_; }
  const Neighborhood& neighborhood() const noexcept { return neighborhood_; }

  void step_sequential();
  void step_parallel(std::size_t threads);

 private:
  Grid grid_;
  Neighborhood neighborhood_;
  RuleEngine engine_;
};

}  // namespace ca
