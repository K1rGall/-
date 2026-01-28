#include <chrono>
#include <fmt/core.h>
#include <thread>
#include <vector>

#include "core/Factory.h"
#include "io/JsonLoader.h"

static double run_steps(ca::Automaton& automaton, std::size_t steps, std::size_t threads) {
  auto start = std::chrono::steady_clock::now();
  for (std::size_t i = 0; i < steps; ++i) {
    if (threads > 1) {
      automaton.step_parallel(threads);
    } else {
      automaton.step_sequential();
    }
  }
  auto end = std::chrono::steady_clock::now();
  return std::chrono::duration<double, std::milli>(end - start).count();
}

int main(int argc, char** argv) {
  const char* path = argc > 1 ? argv[1] : "configs/spiral_wave.json";
  std::size_t steps = 200;
  std::size_t threads = std::thread::hardware_concurrency();
  if (threads == 0) threads = 4;

  auto cfg = ca::JsonLoader::from_file(path);

  fmt::println("Benchmark config='{}' size={} steps={}", path, cfg.grid.size, steps);
  std::vector<std::size_t> thread_options;
  thread_options.push_back(1);
  if (threads > 1) thread_options.push_back(std::max<std::size_t>(1, threads / 2));
  thread_options.push_back(threads);

  for (std::size_t t : thread_options) {
    if (t == 0) continue;
    auto automaton = ca::build_automaton(cfg);
    double ms = run_steps(automaton, steps, t);
    double ms_per_step = ms / static_cast<double>(steps);
    fmt::println("threads {:2d}: total {:8.3f} ms | {:6.3f} ms/step", t, ms, ms_per_step);
  }
  return 0;
}
