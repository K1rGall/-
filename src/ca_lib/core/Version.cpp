#include "Version.h"

#include <fmt/core.h>

namespace ca {

std::string version() {
  return fmt::format("{}.{}.{}", 0, 1, 0);
}

}  // namespace ca
