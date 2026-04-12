#include "hlb/mc/kernels.hpp"

#include <algorithm>
#include <cmath>
#include <random>

namespace hlb::mc {

static inline Real payoff(Real st, Real k, bool is_call) {
  return is_call ? std::max(st - k, Real{0}) : std::max(k - st, Real{0});
}

static void ensure_soa(const PriceRequest& req,
                       std::vector<Real>& strikes,
                       std::vector<Real>& maturities,
                       std::vector<unsigned char>& is_call) {
  if (!req.strikes.empty() && !req.maturities.empty() && !req.is_call.empty()) {
    strikes = req.strikes;
    maturities = req.maturities;
    is_call = req.is_call;
    return;
  }
  strikes.resize(req.options.size());
  maturities.resize(req.options.size());
  is_call.resize(req.options.size());
  for (std::size_t i = 0; i < req.options.size(); ++i) {
    strikes[i] = req.options[i].strike;
    maturities[i] = req.options[i].maturity_years;
    is_call[i] = static_cast<unsigned char>(req.options[i].is_call ? 1 : 0);
  }
}

static PriceResult price_aos_scalar(const PriceRequest& req) {
  PriceResult out;
  out.prices.resize(req.options.size());
  out.stderr.resize(req.options.size());

  std::mt19937_64 gen(req.seed);
  std::normal_distribution<Real> nd(0.0, 1.0);

  for (std::size_t i = 0; i < req.options.size(); ++i) {
    const Option& opt = req.options[i];
    const Real T = opt.maturity_years;
    const Real K = opt.strike;

    const Real drift = (req.market.rate - req.market.div_yield - Real{0.5} * req.market.vol * req.market.vol) * T;
    const Real volT = req.market.vol * std::sqrt(T);
    const Real disc = std::exp(-req.market.rate * T);

    RunningStats stats;
    for (std::size_t p = 0; p < req.paths; ++p) {
      const Real z = nd(gen);
      const Real st = req.market.spot * std::exp(drift + volT * z);
      const Real x = disc * payoff(st, K, opt.is_call);
      stats.push(x);
    }

    out.prices[i] = static_cast<Real>(stats.mean);
    out.stderr[i] = static_cast<Real>(stats.stdev() / std::sqrt(static_cast<double>(stats.n)));
  }

  return out;
}

static PriceResult price_soa_scalar(const PriceRequest& req) {
  std::vector<Real> strikes;
  std::vector<Real> maturities;
  std::vector<unsigned char> is_call;
  ensure_soa(req, strikes, maturities, is_call);

  PriceResult out;
  out.prices.resize(strikes.size());
  out.stderr.resize(strikes.size());

  std::mt19937_64 gen(req.seed);
  std::normal_distribution<Real> nd(0.0, 1.0);

  for (std::size_t i = 0; i < strikes.size(); ++i) {
    const Real T = maturities[i];
    const Real K = strikes[i];
    const bool call = is_call[i] != 0;

    const Real drift = (req.market.rate - req.market.div_yield - Real{0.5} * req.market.vol * req.market.vol) * T;
    const Real volT = req.market.vol * std::sqrt(T);
    const Real disc = std::exp(-req.market.rate * T);

    RunningStats stats;
    for (std::size_t p = 0; p < req.paths; ++p) {
      const Real z = nd(gen);
      const Real st = req.market.spot * std::exp(drift + volT * z);
      const Real x = disc * payoff(st, K, call);
      stats.push(x);
    }

    out.prices[i] = static_cast<Real>(stats.mean);
    out.stderr[i] = static_cast<Real>(stats.stdev() / std::sqrt(static_cast<double>(stats.n)));
  }

  return out;
}

PriceResult price_european_mc(const PriceRequest& req) {
  switch (req.kernel) {
    case KernelId::AosScalar:
      return price_aos_scalar(req);
    case KernelId::SoaScalar:
      return price_soa_scalar(req);
  }
  return price_aos_scalar(req);
}

} // namespace hlb::mc

