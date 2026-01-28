#pragma once

#include <stdexcept>
#include <string>

namespace ca {

class CaError : public std::runtime_error {
 public:
  explicit CaError(const std::string& msg) : std::runtime_error(msg) {}
  explicit CaError(const char* msg) : std::runtime_error(msg) {}
};

}  // namespace ca
