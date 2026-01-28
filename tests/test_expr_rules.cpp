#include <catch2/catch_test_macros.hpp>

#include "core/Automaton.h"
#include "rules/RuleEngine.h"

TEST_CASE("expression rule computes neighbor-based value", "[rules][expr]") {
  ca::Grid g(2, ca::Boundary::FixedZero);
  g.fill_curr(0);
  g.set_curr(1, 0, 3);  // neighbor value

  ca::Rule rule{
      .when = {ca::Condition{0, 0, ca::Op::EQ, 0}},
      .then = 0,
      .expr = std::optional<std::string>("cell(1,0)"),
  };
  ca::RuleEngine engine({rule}, ca::DefaultPolicy::Keep, 0, 4);
  ca::Automaton automaton(std::move(g), ca::Neighborhood::moore(1), std::move(engine));
  automaton.step_sequential();

  REQUIRE(automaton.grid().at_curr(0, 0) == 3);
}
