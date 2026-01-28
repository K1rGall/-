#include <catch2/catch_test_macros.hpp>

#include "grid/Grid.h"
#include "rules/RuleEngine.h"

TEST_CASE("rule matches conditions and returns then value", "[rules]") {
  ca::Grid g(3, ca::Boundary::FixedZero);
  g.fill_curr(0);
  g.set_curr(1, 1, 1);
  g.set_curr(2, 1, 1);

  ca::Rule rule{
      .when = {
          ca::Condition{0, 0, ca::Op::EQ, 1},
          ca::Condition{1, 0, ca::Op::EQ, 1},
      },
      .then = 2,
  };
  ca::RuleEngine engine({rule}, ca::DefaultPolicy::SetValue, 0, 3);

  REQUIRE(engine.apply(g, 1, 1) == 2);
}

TEST_CASE("default keep returns current cell if no rule matches", "[rules]") {
  ca::Grid g(2, ca::Boundary::FixedZero);
  g.fill_curr(0);
  g.set_curr(0, 0, 5);

  ca::RuleEngine engine({}, ca::DefaultPolicy::Keep, 0, 6);

  REQUIRE(engine.apply(g, 0, 0) == 5);
}

TEST_CASE("default set value applies when nothing matches", "[rules]") {
  ca::Grid g(2, ca::Boundary::FixedZero);
  g.fill_curr(0);

  ca::Rule rule{
      .when = {ca::Condition{0, 0, ca::Op::EQ, 1}},
      .then = 9,
  };
  ca::RuleEngine engine({rule}, ca::DefaultPolicy::SetValue, 3, 6);

  REQUIRE(engine.apply(g, 0, 0) == 3);
}
