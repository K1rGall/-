#include "core/Factory.h"

#include <random>

namespace ca {

namespace {

Neighborhood make_neighborhood(const NeighborhoodConfig& cfg) {
  switch (cfg.type) {
    case NeighborhoodType::Moore:
      return Neighborhood::moore(cfg.radius);
    case NeighborhoodType::VonNeumann:
      return Neighborhood::von_neumann(cfg.radius);
    case NeighborhoodType::Custom:
      return Neighborhood(cfg.custom_offsets, NeighborhoodKind::Custom);
  }
  return Neighborhood::moore(1);
}

void apply_init(Grid& grid, const Config& cfg) {
  grid.fill_curr(0);
  switch (cfg.init.type) {
    case InitType::None:
      return;
    case InitType::Cells: {
      for (const auto& c : cfg.init.cells.cells) {
        grid.set_curr(c.x, c.y, c.v);
      }
      return;
    }
    case InitType::Random: {
      std::vector<double> weights = cfg.init.random.probabilities;
      if (weights.empty()) {
        weights.assign(static_cast<std::size_t>(cfg.grid.states), 1.0);
      }
      std::mt19937 rng(cfg.init.random.seed);
      std::discrete_distribution<int> dist(weights.begin(), weights.end());
      for (Index y = 0; y < grid.size(); ++y) {
        for (Index x = 0; x < grid.size(); ++x) {
          grid.set_curr(x, y, static_cast<Cell>(dist(rng)));
        }
      }
      return;
    }
  }
}

}  // namespace

Automaton build_automaton(const Config& cfg) {
  Grid grid(cfg.grid.size, cfg.grid.boundary);
  auto nb = make_neighborhood(cfg.neighborhood);
  RuleEngine engine(cfg.rules, cfg.default_rule.policy, cfg.default_rule.value, cfg.grid.states);

  apply_init(grid, cfg);

  return Automaton(std::move(grid), std::move(nb), std::move(engine));
}

}  // namespace ca
