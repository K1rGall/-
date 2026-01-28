#include "InteractiveShell.h"

#include <fmt/core.h>

#include <iostream>
#include <sstream>

namespace ca {

InteractiveShell::InteractiveShell(Automaton& automaton, AsciiRenderer& renderer)
    : automaton_(automaton), renderer_(renderer) {}

void InteractiveShell::print_help() const {
  fmt::println("Commands:");
  fmt::println("  help                 - show this help");
  fmt::println("  show                 - render current grid");
  fmt::println("  step [n]             - perform n steps (default 1)");
  fmt::println("  set x y v            - set cell (x,y) to value v");
  fmt::println("  run n                - same as step n");
  fmt::println("  quit/exit            - leave");
}

void InteractiveShell::handle_command(const std::string& line, bool& quit) {
  std::istringstream iss(line);
  std::string cmd;
  if (!(iss >> cmd)) return;

  if (cmd == "help") {
    print_help();
  } else if (cmd == "quit" || cmd == "exit") {
    quit = true;
  } else if (cmd == "show") {
    renderer_.render(std::cout, automaton_.grid());
  } else if (cmd == "step" || cmd == "run") {
    int n = 1;
    iss >> n;
    if (n < 1) n = 1;
    for (int i = 0; i < n; ++i) {
      automaton_.step_sequential();
    }
    renderer_.render(std::cout, automaton_.grid());
  } else if (cmd == "set") {
    int x, y, v;
    if (iss >> x >> y >> v) {
      try {
        automaton_.grid().set_curr(x, y, static_cast<Cell>(v));
        fmt::println("Set ({}, {}) = {}", x, y, v);
      } catch (const std::exception& e) {
        fmt::println("Error: {}", e.what());
      }
    } else {
      fmt::println("Usage: set x y v");
    }
  } else {
    fmt::println("Unknown command: '{}'. Type 'help'.", cmd);
  }
}

int InteractiveShell::run() {
  print_help();
  std::string line;
  bool quit = false;
  while (!quit && std::getline(std::cin, line)) {
    handle_command(line, quit);
  }
  return 0;
}

}  // namespace ca
