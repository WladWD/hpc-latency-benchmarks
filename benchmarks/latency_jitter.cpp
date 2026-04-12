#include "hlb/common/stats.hpp"
#include "hlb/mc/kernels.hpp"

#include <chrono>
#include <cstddef>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <string>

static hlb::mc::KernelId parse_kernel(const std::string& s) {
  if (s == "aos") return hlb::mc::KernelId::AosScalar;
  if (s == "soa") return hlb::mc::KernelId::SoaScalar;
  return hlb::mc::KernelId::AosScalar;
}

int main(int argc, char** argv) {
  std::size_t samples = 2000;
  std::size_t paths = 10'000;
  std::string kernel = "aos";
  std::string out_json = "latency.json";

  if (argc >= 2) samples = static_cast<std::size_t>(std::strtoull(argv[1], nullptr, 10));
  if (argc >= 3) paths = static_cast<std::size_t>(std::strtoull(argv[2], nullptr, 10));
  if (argc >= 4) kernel = argv[3];
  if (argc >= 5) out_json = argv[4];

  hlb::mc::PriceRequest req;
  req.paths = paths;
  req.seed = 42;
  req.kernel = parse_kernel(kernel);
  req.market = hlb::mc::Market{.spot = 100.0, .rate = 0.02, .vol = 0.2, .div_yield = 0.0};
  req.options = {hlb::mc::Option{.strike = 100.0, .maturity_years = 1.0, .is_call = true}};

  // Warmup: avoid first-iteration effects.
  for (int i = 0; i < 50; ++i) {
    auto res = hlb::mc::price_european_mc(req);
    (void)res;
  }

  std::vector<double> ns;
  ns.reserve(samples);

  for (std::size_t i = 0; i < samples; ++i) {
    const auto t0 = std::chrono::steady_clock::now();
    auto res = hlb::mc::price_european_mc(req);
    const auto t1 = std::chrono::steady_clock::now();
    (void)res;

    const double dt = static_cast<double>(std::chrono::duration_cast<std::chrono::nanoseconds>(t1 - t0).count());
    ns.push_back(dt);
  }

  const auto s = hlb::summarize_ns(ns);

  std::cout << "kernel=" << kernel << " paths=" << paths << " samples=" << samples << "\n";
  std::cout << "p50(ns)=" << s.p50 << " p90(ns)=" << s.p90 << " p99(ns)=" << s.p99
            << " mean(ns)=" << s.mean << " stdev(ns)=" << s.stdev << "\n";

  std::ofstream f(out_json);
  f << "{\n";
  f << "  \"kernel\": \"" << kernel << "\",\n";
  f << "  \"paths\": " << paths << ",\n";
  f << "  \"samples\": " << samples << ",\n";
  f << "  \"p50_ns\": " << s.p50 << ",\n";
  f << "  \"p90_ns\": " << s.p90 << ",\n";
  f << "  \"p99_ns\": " << s.p99 << ",\n";
  f << "  \"mean_ns\": " << s.mean << ",\n";
  f << "  \"stdev_ns\": " << s.stdev << "\n";
  f << "}\n";

  return 0;
}

