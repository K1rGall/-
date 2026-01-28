#include <catch2/catch_test_macros.hpp>

#include "io/JsonLoader.h"
#include "util/Error.h"

TEST_CASE("config loader parses valid JSON", "[config]") {
  const std::string json = R"JSON(
{
  "grid": {"size": 4, "states": 3, "boundary": "wrap"},
  "neighborhood": {"type": "moore", "radius": 1},
  "rules": [
    { "when": [ {"dx":0,"dy":0,"op":"==","value":1} ], "then": 2 }
  ],
  "default": { "policy": "keep" },
  "init": { "type": "cells", "cells": [ {"x":1,"y":2,"v":1} ] }
}
)JSON";

  auto cfg = ca::JsonLoader::from_string(json);
  REQUIRE(cfg.grid.size == 4);
  REQUIRE(cfg.grid.states == 3);
  REQUIRE(cfg.grid.boundary == ca::Boundary::Wrap);
  REQUIRE(cfg.neighborhood.type == ca::NeighborhoodType::Moore);
  REQUIRE(cfg.neighborhood.radius == 1);
  REQUIRE(cfg.rules.size() == 1);
  REQUIRE(cfg.rules[0].when.size() == 1);
  REQUIRE(cfg.rules[0].then == 2);
  REQUIRE(cfg.default_rule.policy == ca::DefaultPolicy::Keep);
  REQUIRE(cfg.init.type == ca::InitType::Cells);
  REQUIRE(cfg.init.cells.cells.size() == 1);
}

TEST_CASE("config loader fails on missing grid", "[config][error]") {
  const std::string bad = R"({"rules":[]})";
  REQUIRE_THROWS_AS(ca::JsonLoader::from_string(bad), ca::CaError);
}
