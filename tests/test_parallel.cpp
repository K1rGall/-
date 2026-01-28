#include <catch2/catch_test_macros.hpp>

#include "core/Automaton.h"
#include "core/Factory.h"
#include "io/JsonLoader.h"

TEST_CASE("parallel and sequential produce same result", "[parallel]") {
  const std::string json = R"JSON(
{
  "grid": {"size": 4, "states": 2, "boundary": "wrap"},
  "neighborhood": {"type": "moore", "radius": 1},
  "rules": [
    { "when": [ {"dx":0,"dy":0,"op":"==","value":1} ], "then": 0 },
    { "when": [], "then": 1 }
  ],
  "default": { "policy": "keep" },
  "init": { "type": "random", "seed": 123, "p": [0.5, 0.5] }
}
)JSON";

  auto cfg = ca::JsonLoader::from_string(json);

  auto a_seq = ca::build_automaton(cfg);
  auto a_par = ca::build_automaton(cfg);

  constexpr int steps = 5;
  for (int i = 0; i < steps; ++i) {
    a_seq.step_sequential();
    a_par.step_parallel(4);
  }

  for (ca::Index y = 0; y < cfg.grid.size; ++y) {
    for (ca::Index x = 0; x < cfg.grid.size; ++x) {
      REQUIRE(a_seq.grid().at_curr(x, y) == a_par.grid().at_curr(x, y));
    }
  }
}
