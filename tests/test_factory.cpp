#include <catch2/catch_test_macros.hpp>

#include "core/Factory.h"
#include "io/JsonLoader.h"

TEST_CASE("build automaton applies cells init", "[factory]") {
  const std::string json = R"JSON(
{
  "grid": {"size": 3, "states": 3, "boundary": "fixed0"},
  "neighborhood": {"type": "moore", "radius": 1},
  "rules": [{ "when": [], "then": 1 }],
  "default": { "policy": "keep" },
  "init": { "type": "cells", "cells": [ {"x":1,"y":1,"v":2} ] }
}
)JSON";
  auto cfg = ca::JsonLoader::from_string(json);
  auto automaton = ca::build_automaton(cfg);
  REQUIRE(automaton.grid().at_curr(1, 1) == 2);
  REQUIRE(automaton.grid().at_curr(0, 0) == 0);
}

TEST_CASE("build automaton applies random init with deterministic probabilities", "[factory]") {
  // Probabilities pick state 1 always.
  const std::string json = R"JSON(
{
  "grid": {"size": 2, "states": 2, "boundary": "wrap"},
  "neighborhood": {"type": "moore", "radius": 1},
  "rules": [{ "when": [], "then": 0 }],
  "default": { "policy": "keep" },
  "init": { "type": "random", "seed": 42, "p": [0.0, 1.0] }
}
)JSON";
  auto cfg = ca::JsonLoader::from_string(json);
  auto automaton = ca::build_automaton(cfg);
  REQUIRE(automaton.grid().at_curr(0, 0) == 1);
  REQUIRE(automaton.grid().at_curr(1, 0) == 1);
  REQUIRE(automaton.grid().at_curr(0, 1) == 1);
  REQUIRE(automaton.grid().at_curr(1, 1) == 1);
}
