#include "hlb/mc/kernels.hpp"
#include "hlb/mc/black_scholes.hpp"

#include <gtest/gtest.h>

TEST(Kernels, AosVsSoaSameInputs) {
  hlb::mc::PriceRequest req;
  req.paths = 50'000;
  req.seed = 777;
  req.market = hlb::mc::Market{.spot = 100.0, .rate = 0.02, .vol = 0.25, .div_yield = 0.0};

  req.options = {
    hlb::mc::Option{.strike = 90.0, .maturity_years = 0.5, .is_call = true},
    hlb::mc::Option{.strike = 110.0, .maturity_years = 1.0, .is_call = false},
    hlb::mc::Option{.strike = 100.0, .maturity_years = 2.0, .is_call = true},
  };

  auto req_aos = req;
  req_aos.kernel = hlb::mc::KernelId::AosScalar;
  auto res_aos = hlb::mc::price_european_mc(req_aos);

  auto req_soa = req;
  req_soa.kernel = hlb::mc::KernelId::SoaScalar;
  auto res_soa = hlb::mc::price_european_mc(req_soa);

  ASSERT_EQ(res_aos.prices.size(), res_soa.prices.size());
  for (std::size_t i = 0; i < res_aos.prices.size(); ++i) {
    // Same RNG stream order, same algorithm, should match exactly.
    EXPECT_DOUBLE_EQ(res_aos.prices[i], res_soa.prices[i]);
    EXPECT_DOUBLE_EQ(res_aos.stderr[i], res_soa.stderr[i]);

    const auto bs = hlb::mc::black_scholes_price(req.options[i], req.market);
    EXPECT_NEAR(res_aos.prices[i], bs, 0.75); // loose: stochastic estimator
  }
}

