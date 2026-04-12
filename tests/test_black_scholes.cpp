#include "hlb/mc/black_scholes.hpp"

#include <gtest/gtest.h>

TEST(BlackScholes, CallPutParitySanity) {
  hlb::mc::Market mkt{.spot = 100.0, .rate = 0.03, .vol = 0.2, .div_yield = 0.0};
  hlb::mc::Option call{.strike = 100.0, .maturity_years = 1.0, .is_call = true};
  hlb::mc::Option put{.strike = 100.0, .maturity_years = 1.0, .is_call = false};

  const double c = hlb::mc::black_scholes_price(call, mkt);
  const double p = hlb::mc::black_scholes_price(put, mkt);

  const double lhs = c - p;
  const double rhs = mkt.spot - call.strike * std::exp(-mkt.rate * call.maturity_years);

  EXPECT_NEAR(lhs, rhs, 1e-10);
}

