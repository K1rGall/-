#include "io/JsonLoader.h"

#include <fstream>
#include <stdexcept>
#include <string_view>

#include <nlohmann/json.hpp>

#include "util/Error.h"

namespace ca {

namespace {

Op parse_op(std::string_view s) {
  if (s == "==") return Op::EQ;
  if (s == "!=") return Op::NE;
  if (s == "<") return Op::LT;
  if (s == ">") return Op::GT;
  if (s == "<=") return Op::LE;
  if (s == ">=") return Op::GE;
  throw CaError("invalid op: " + std::string(s));
}

Boundary parse_boundary(std::string_view s) {
  if (s == "wrap") return Boundary::Wrap;
  if (s == "fixed0" || s == "fixed_zero" || s == "fixed") return Boundary::FixedZero;
  throw CaError("invalid boundary: " + std::string(s));
}

NeighborhoodType parse_neighborhood_type(std::string_view s) {
  if (s == "moore") return NeighborhoodType::Moore;
  if (s == "vonneumann" || s == "von_neumann") return NeighborhoodType::VonNeumann;
  if (s == "custom") return NeighborhoodType::Custom;
  throw CaError("invalid neighborhood type: " + std::string(s));
}

DefaultPolicy parse_default_policy(std::string_view s) {
  if (s == "keep") return DefaultPolicy::Keep;
  if (s == "value") return DefaultPolicy::SetValue;
  throw CaError("invalid default policy: " + std::string(s));
}

InitType parse_init_type(std::string_view s) {
  if (s == "random") return InitType::Random;
  if (s == "cells") return InitType::Cells;
  if (s == "none") return InitType::None;
  throw CaError("invalid init type: " + std::string(s));
}

void validate_states(const Config& cfg) {
  if (cfg.grid.states < 1) {
    throw CaError("grid.states must be >= 1");
  }
}

void validate_probabilities(const RandomInitConfig& rnd, int states) {
  if (!rnd.probabilities.empty() && static_cast<int>(rnd.probabilities.size()) != states) {
    throw CaError("probabilities size must equal states");
  }
  double sum = 0.0;
  for (double p : rnd.probabilities) {
    if (p < 0.0) throw CaError("probabilities must be non-negative");
    sum += p;
  }
  if (!rnd.probabilities.empty() && sum <= 0.0) {
    throw CaError("probabilities sum must be > 0");
  }
}

void validate_cells(const CellsInitConfig& cells, const GridConfig& grid) {
  for (const auto& c : cells.cells) {
    if (c.x < 0 || c.y < 0 || c.x >= grid.size || c.y >= grid.size) {
      throw CaError("cell seed is out of grid bounds");
    }
    if (c.v < 0 || c.v >= grid.states) {
      throw CaError("cell seed value out of range");
    }
  }
}

void validate_rules(const std::vector<Rule>& rules, int states) {
  for (std::size_t ri = 0; ri < rules.size(); ++ri) {
    const auto& rule = rules[ri];
    if (!rule.expr.has_value()) {
      if (rule.then < 0 || rule.then >= states) {
        throw CaError("rules[" + std::to_string(ri) + "].then out of range");
      }
    }
    for (std::size_t ci = 0; ci < rule.when.size(); ++ci) {
      const auto& cond = rule.when[ci];
      if (cond.value < 0 || cond.value >= states) {
        throw CaError("rules[" + std::to_string(ri) + "].when[" + std::to_string(ci) +
                      "].value out of range");
      }
    }
  }
}

}  // namespace

Config JsonLoader::from_file(const std::string& path) {
  std::ifstream in(path);
  if (!in.is_open()) {
    throw CaError("cannot open config file: " + path);
  }
  nlohmann::json doc;
  in >> doc;
  return from_json(doc);
}

Config JsonLoader::from_string(const std::string& json_text) {
  nlohmann::json doc = nlohmann::json::parse(json_text);
  return from_json(doc);
}

Config JsonLoader::from_json(const nlohmann::json& doc) {
  Config cfg;

  if (!doc.contains("grid")) throw CaError("missing grid");
  auto jgrid = doc.at("grid");
  cfg.grid.size = jgrid.at("size").get<Index>();
  cfg.grid.states = jgrid.at("states").get<int>();
  cfg.grid.boundary = parse_boundary(jgrid.value("boundary", "fixed0"));

  if (cfg.grid.size <= 0) throw CaError("grid.size must be positive");
  validate_states(cfg);

  if (!doc.contains("neighborhood")) throw CaError("missing neighborhood");
  auto jnb = doc.at("neighborhood");
  cfg.neighborhood.type = parse_neighborhood_type(jnb.at("type").get<std::string>());
  cfg.neighborhood.radius = jnb.value("radius", 1);
  if (cfg.neighborhood.radius <= 0) throw CaError("neighborhood.radius must be positive");
  if (cfg.neighborhood.type == NeighborhoodType::Custom) {
    auto arr = jnb.at("offsets");
    for (const auto& off : arr) {
      cfg.neighborhood.custom_offsets.push_back({off.at("dx").get<Index>(), off.at("dy").get<Index>()});
    }
    if (cfg.neighborhood.custom_offsets.empty()) {
      throw CaError("custom neighborhood requires offsets");
    }
  }

  if (!doc.contains("rules")) throw CaError("missing rules");
  for (const auto& jr : doc.at("rules")) {
    Rule rule;
    for (const auto& jc : jr.at("when")) {
      Condition cond;
      cond.dx = jc.at("dx").get<Index>();
      cond.dy = jc.at("dy").get<Index>();
      cond.op = parse_op(jc.at("op").get<std::string>());
      cond.value = jc.at("value").get<Cell>();
      rule.when.push_back(cond);
    }
    if (jr.contains("expr")) {
      rule.expr = jr.at("expr").get<std::string>();
    } else {
      rule.then = jr.at("then").get<Cell>();
    }
    cfg.rules.push_back(rule);
  }

  if (doc.contains("default")) {
    auto jdef = doc.at("default");
    cfg.default_rule.policy = parse_default_policy(jdef.value("policy", "keep"));
    cfg.default_rule.value = jdef.value("value", 0);
    if (cfg.default_rule.value < 0 || cfg.default_rule.value >= cfg.grid.states) {
      throw CaError("default value out of range");
    }
  }

  if (doc.contains("init")) {
    auto jint = doc.at("init");
    cfg.init.type = parse_init_type(jint.value("type", "none"));
    if (cfg.init.type == InitType::Random) {
      cfg.init.random.seed = jint.value("seed", 0);
      cfg.init.random.probabilities = jint.value("p", std::vector<double>{});
      validate_probabilities(cfg.init.random, cfg.grid.states);
    } else if (cfg.init.type == InitType::Cells) {
      if (jint.contains("cells")) {
        for (const auto& jc : jint.at("cells")) {
          cfg.init.cells.cells.push_back(
              {jc.at("x").get<Index>(), jc.at("y").get<Index>(), jc.at("v").get<Cell>()});
        }
        validate_cells(cfg.init.cells, cfg.grid);
      }
    }
  }

  validate_rules(cfg.rules, cfg.grid.states);
  if (cfg.default_rule.policy == DefaultPolicy::SetValue) {
    if (cfg.default_rule.value < 0 || cfg.default_rule.value >= cfg.grid.states) {
      throw CaError("default value out of range");
    }
  }

  return cfg;
}

}  // namespace ca
