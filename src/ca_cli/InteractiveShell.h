#pragma once

#include <string>

#include "core/Automaton.h"
#include "render/AsciiRenderer.h"

namespace ca {

class InteractiveShell {
 public:
  InteractiveShell(Automaton& automaton, AsciiRenderer& renderer);
  int run();

 private:
  Automaton& automaton_;
  AsciiRenderer& renderer_;

  void print_help() const;
  void handle_command(const std::string& line, bool& quit);
};

}  // namespace ca
