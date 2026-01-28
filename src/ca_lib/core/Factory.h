#pragma once

#include "core/Automaton.h"
#include "io/Config.h"

namespace ca {

// Build an Automaton from validated Config and apply initialization.
Automaton build_automaton(const Config& cfg);

}  // namespace ca
