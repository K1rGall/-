#include <catch2/catch_test_macros.hpp>

#include "core/Automaton.h"

TEST_CASE("automaton sequential step applies rule engine", "[automaton]") {
  // Rule: if self == 1 then set 2 else keep
  ca::Rule rule{
      .when = {ca::Condition{0, 0, ca::Op::EQ, 1}},
      .then = 2,
  };
  ca::RuleEngine engine({rule}, ca::DefaultPolicy::Keep, 0, 3);
  ca::Grid grid(3, ca::Boundary::FixedZero);
  grid.fill_curr(0);
  grid.set_curr(1, 1, 1);

  ca::Automaton automaton(std::move(grid), ca::Neighborhood::moore(1), std::move(engine));
  automaton.step_sequential();

  REQUIRE(automaton.grid().at_curr(1, 1) == 2);
  REQUIRE(automaton.grid().at_curr(0, 0) == 0);
}
