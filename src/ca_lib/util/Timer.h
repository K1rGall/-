#pragma once

#include <chrono>

namespace ca {

class Timer {
 public:
  using clock = std::chrono::steady_clock;

  Timer() : start_(clock::now()) {}

  void reset() { start_ = clock::now(); }

  double elapsed_ms() const {
    auto now = clock::now();
    return std::chrono::duration<double, std::milli>(now - start_).count();
  }

 private:
  clock::time_point start_;
};

}  // namespace ca
