#include "hlb/mc/black_scholes.hpp"
#include "hlb/mc/kernels.hpp"

#include <cstdlib>
#include <iomanip>
#include <iostream>

using hlb::mc::KernelId;

static KernelId parse_kernel(const std::string& s) {
  if (s == "aos") return KernelId::AosScalar;
  if (s == "soa") return KernelId::SoaScalar;
  return KernelId::AosScalar;
}

int main(int argc, char** argv) {
  std::size_t paths = 200'000;
  std::string kernel = "aos";
  if (argc >= 2) paths = static_cast<std::size_t>(std::strtoull(argv[1], nullptr, 10));
  if (argc >= 3) kernel = argv[2];

  hlb::mc::PriceRequest req;
  req.paths = paths;
  req.seed = 123;
  req.kernel = parse_kernel(kernel);
  req.market = hlb::mc::Market{.spot = 100.0, .rate = 0.02, .vol = 0.2, .div_yield = 0.0};

  req.options = {hlb::mc::Option{.strike = 100.0, .maturity_years = 1.0, .is_call = true}};

  const auto mc_res = hlb::mc::price_european_mc(req);
  const auto bs = hlb::mc::black_scholes_price(req.options[0], req.market);

  const double price = mc_res.prices[0];
  const double se = mc_res.stderr[0];
  const double ci95 = 1.96 * se;

  std::cout << std::fixed << std::setprecision(6);
  std::cout << "Kernel: " << kernel << "\n";
  std::cout << "Paths:  " << paths << "\n";
  std::cout << "MC:     " << price << "  (stderr=" << se << ", 95% CI +/- " << ci95 << ")\n";
  std::cout << "BS:     " << bs << "\n";
  std::cout << "Abs err:" << std::abs(price - bs) << "\n";

  return 0;
}

