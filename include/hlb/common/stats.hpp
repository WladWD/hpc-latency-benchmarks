#pragma once

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <limits>
#include <vector>

namespace hlb {

struct RunningStats {
  std::size_t n{0};
  double mean{0.0};
  double m2{0.0};

  void push(double x) {
    ++n;
    const double delta = x - mean;
    mean += delta / static_cast<double>(n);
    const double delta2 = x - mean;
    m2 += delta * delta2;
  }

  [[nodiscard]] double variance() const {
    return (n > 1) ? (m2 / static_cast<double>(n - 1)) : 0.0;
  }

  [[nodiscard]] double stdev() const { return std::sqrt(variance()); }
};

struct Percentiles {
  double p50{0};
  double p90{0};
  double p99{0};
  double min{0};
  double max{0};
  double mean{0};
  double stdev{0};
};

// Percentiles over samples in nanoseconds.
[[nodiscard]] Percentiles summarize_ns(std::vector<double> samples_ns);

} // namespace hlb

