#include "hlb/mc/kernels.hpp"

#include <benchmark/benchmark.h>

static hlb::mc::PriceRequest make_req(std::size_t options, std::size_t paths, hlb::mc::KernelId k) {
  hlb::mc::PriceRequest req;
  req.paths = paths;
  req.seed = 123;
  req.kernel = k;
  req.market = hlb::mc::Market{.spot = 100.0, .rate = 0.02, .vol = 0.2, .div_yield = 0.0};
  req.options.resize(options);
  for (std::size_t i = 0; i < options; ++i) {
    req.options[i] = hlb::mc::Option{.strike = 80.0 + static_cast<double>(i % 50),
                                    .maturity_years = 0.25 + 0.01 * static_cast<double>(i % 100),
                                    .is_call = (i % 2) == 0};
  }
  return req;
}

static void bench_kernel(benchmark::State& state, hlb::mc::KernelId k) {
  const std::size_t opts = static_cast<std::size_t>(state.range(0));
  const std::size_t paths = static_cast<std::size_t>(state.range(1));
  auto req = make_req(opts, paths, k);

  for (auto _ : state) {
    auto res = hlb::mc::price_european_mc(req);
    benchmark::DoNotOptimize(res.prices.data());
  }

  state.SetItemsProcessed(static_cast<int64_t>(opts) * static_cast<int64_t>(paths) * state.iterations());
}

BENCHMARK_CAPTURE(bench_kernel, aos, hlb::mc::KernelId::AosScalar)
  ->Args({1, 10000})
  ->Args({1, 100000})
  ->Args({64, 10000})
  ->Args({64, 100000});

BENCHMARK_CAPTURE(bench_kernel, soa, hlb::mc::KernelId::SoaScalar)
  ->Args({1, 10000})
  ->Args({1, 100000})
  ->Args({64, 10000})
  ->Args({64, 100000});

BENCHMARK_MAIN();

