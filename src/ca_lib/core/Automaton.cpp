#include "core/Automaton.h"

#include <cmath>
#include <vector>

#include "parallel/ThreadPool.h"

namespace ca {

Automaton::Automaton(Grid grid, Neighborhood neighborhood, RuleEngine engine)
    : grid_(std::move(grid)),
      neighborhood_(std::move(neighborhood)),
      engine_(std::move(engine)) {}

void Automaton::step_sequential() {
  const auto size = grid_.size();
  for (Index y = 0; y < size; ++y) {
    for (Index x = 0; x < size; ++x) {
      auto next_value = engine_.apply(grid_, x, y);
      grid_.set_next(x, y, next_value);
    }
  }
  grid_.swap_buffers();
}

void Automaton::step_parallel(std::size_t threads) {
  if (threads <= 1) {
    step_sequential();
    return;
  }
  ThreadPool pool(threads);
  const auto size = grid_.size();
  Index block = static_cast<Index>(std::ceil(static_cast<double>(size) / static_cast<double>(threads)));
  for (std::size_t t = 0; t < threads; ++t) {
    Index y0 = static_cast<Index>(t * block);
    if (y0 >= size) break;
    Index y1 = std::min<Index>(y0 + block, size);
    pool.enqueue([this, y0, y1]() {
      for (Index y = y0; y < y1; ++y) {
        for (Index x = 0; x < grid_.size(); ++x) {
          auto next_value = engine_.apply(grid_, x, y);
          grid_.set_next(x, y, next_value);
        }
      }
    });
  }
  pool.wait_all();
  grid_.swap_buffers();
}

}  // namespace ca
