#include "hlb/common/stats.hpp"

namespace hlb {

static double percentile_sorted(const std::vector<double>& v, double p) {
  if (v.empty()) return 0.0;
  if (v.size() == 1) return v.front();

  const double pos = (p / 100.0) * static_cast<double>(v.size() - 1);
  const auto idx = static_cast<std::size_t>(pos);
  const double frac = pos - static_cast<double>(idx);
  const double a = v[idx];
  const double b = v[std::min(idx + 1, v.size() - 1)];
  return a + frac * (b - a);
}

Percentiles summarize_ns(std::vector<double> samples_ns) {
  Percentiles out{};
  if (samples_ns.empty()) return out;

  std::sort(samples_ns.begin(), samples_ns.end());

  out.min = samples_ns.front();
  out.max = samples_ns.back();
  out.p50 = percentile_sorted(samples_ns, 50.0);
  out.p90 = percentile_sorted(samples_ns, 90.0);
  out.p99 = percentile_sorted(samples_ns, 99.0);

  RunningStats rs;
  for (double x : samples_ns) rs.push(x);
  out.mean = rs.mean;
  out.stdev = rs.stdev();
  return out;
}

} // namespace hlb

