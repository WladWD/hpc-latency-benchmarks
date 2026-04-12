#include "hlb/mc/black_scholes.hpp"

#include <algorithm>
#include <cmath>

namespace hlb::mc {

static inline Real norm_cdf(Real x) {
  // Abramowitz-Stegun approximation via erf
  return Real{0.5} * (Real{1.0} + std::erf(x / std::sqrt(Real{2.0})));
}

Real black_scholes_price(const Option& opt, const Market& mkt) {
  const Real S = mkt.spot;
  const Real K = opt.strike;
  const Real T = opt.maturity_years;
  const Real r = mkt.rate;
  const Real q = mkt.div_yield;
  const Real sigma = mkt.vol;

  if (T <= Real{0}) {
    const Real intrinsic = opt.is_call ? std::max(S - K, Real{0}) : std::max(K - S, Real{0});
    return intrinsic;
  }

  if (sigma <= Real{0}) {
    // Degenerate: deterministic forward.
    const Real fwd = S * std::exp((r - q) * T);
    const Real disc = std::exp(-r * T);
    const Real intrinsic = opt.is_call ? std::max(fwd - K, Real{0}) : std::max(K - fwd, Real{0});
    return disc * intrinsic;
  }

  const Real sqrtT = std::sqrt(T);
  const Real d1 = (std::log(S / K) + (r - q + Real{0.5} * sigma * sigma) * T) / (sigma * sqrtT);
  const Real d2 = d1 - sigma * sqrtT;

  const Real disc_r = std::exp(-r * T);
  const Real disc_q = std::exp(-q * T);

  if (opt.is_call) {
    return S * disc_q * norm_cdf(d1) - K * disc_r * norm_cdf(d2);
  }
  // put
  return K * disc_r * norm_cdf(-d2) - S * disc_q * norm_cdf(-d1);
}

} // namespace hlb::mc

