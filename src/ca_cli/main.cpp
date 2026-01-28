#include <CLI/CLI.hpp>
#include <fmt/core.h>
#include <fmt/ranges.h>

#include <filesystem>
#include <fstream>
#include <iostream>
#include <numeric>
#include <sstream>
#include <string>
#include <vector>

#include "InteractiveShell.h"
#include "core/Factory.h"
#include "core/Version.h"
#include "io/JsonLoader.h"
#include "render/AsciiRenderer.h"
#include "render/PpmRenderer.h"
#include "util/Timer.h"

int main(int argc, char** argv) {
  CLI::App app{"CA Engine CLI (stub)"};
  std::string config_path;
  bool print_version = false;
  std::size_t steps = 1;
  std::string render_mode = "ascii";
  std::size_t threads = 1;
  bool stats = false;
  std::string output_dir = "frames";
  bool interactive = false;

  app.add_option("-c,--config", config_path, "Path to config JSON");
  app.add_flag("-v,--version", print_version, "Print engine version");
  app.add_option("-s,--steps", steps, "Number of steps to run")->check(CLI::PositiveNumber);
  app.add_option("-r,--render", render_mode, "Render mode: ascii|ppm|none")
      ->check(CLI::IsMember({"ascii", "ppm", "none"}));
  app.add_option("-t,--threads", threads, "Threads for parallel step (>=1)")
      ->check(CLI::PositiveNumber);
  app.add_flag("--stats", stats, "Print timing statistics");
  app.add_option("-o,--output", output_dir, "Output directory for PPM frames (if render=ppm)");
  app.add_flag("-i,--interactive", interactive, "Interactive mode (manual control)");

  try {
    app.parse(argc, argv);
  } catch (const CLI::ParseError& e) {
    return app.exit(e);
  }

  if (print_version) {
    fmt::println("CA Engine version {}", ca::version());
    return 0;
  }

  if (config_path.empty()) {
    fmt::println(stderr, "No config provided. Use --config <file.json> or --version.");
    return 1;
  }

  try {
    auto cfg = ca::JsonLoader::from_file(config_path);
    auto automaton = ca::build_automaton(cfg);

    ca::AsciiRenderer renderer;
    ca::PpmRenderer ppm_renderer;
    bool do_render_ascii = render_mode == "ascii";
    bool do_render_ppm = render_mode == "ppm";
    std::filesystem::path out_dir(output_dir);
    if (do_render_ppm) {
      std::filesystem::create_directories(out_dir);
    }

    if (interactive) {
      ca::InteractiveShell shell(automaton, renderer);
      return shell.run();
    }

    fmt::println("Loaded config '{}' (size={} states={})", config_path, cfg.grid.size, cfg.grid.states);

    ca::Timer total_timer;
    std::vector<double> per_step;
    if (stats) per_step.reserve(steps);

    for (std::size_t i = 0; i < steps; ++i) {
      ca::Timer t;
      if (threads > 1) {
        automaton.step_parallel(threads);
      } else {
        automaton.step_sequential();
      }
      if (stats) per_step.push_back(t.elapsed_ms());
      if (do_render_ascii) {
        fmt::println("Step {}/{}", i + 1, steps);
        renderer.render(std::cout, automaton.grid());
      } else if (do_render_ppm) {
        auto filename = out_dir / fmt::format("frame_{:06d}.ppm", static_cast<int>(i + 1));
        ppm_renderer.write_frame(automaton.grid(), filename.string());
      }
    }

    if (stats) {
      double total = total_timer.elapsed_ms();
      double avg = per_step.empty() ? 0.0
                                    : std::accumulate(per_step.begin(), per_step.end(), 0.0) /
                                          static_cast<double>(per_step.size());
      fmt::println("Stats: total {:.3f} ms, avg per step {:.3f} ms, threads {}", total, avg, threads);
    }
  } catch (const ca::CaError& e) {
    fmt::println(stderr, "Config error: {}", e.what());
    return 1;
  } catch (const std::exception& e) {
    fmt::println(stderr, "Error: {}", e.what());
    return 1;
  }

  return 0;
}
