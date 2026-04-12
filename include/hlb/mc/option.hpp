#pragma once

#include "hlb/common/types.hpp"

namespace hlb::mc {

struct Option {
  Real strike{100.0};
  Real maturity_years{1.0};
  bool is_call{true};
};

struct Market {
  Real spot{100.0};
  Real rate{0.01};      // continuously compounded risk-free rate
  Real vol{0.2};        // volatility
  Real div_yield{0.0};  // continuous dividend yield
};

} // namespace hlb::mc

