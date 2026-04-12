#pragma once

#include "hlb/common/types.hpp"
#include "hlb/mc/option.hpp"

namespace hlb::mc {

// Plain Black–Scholes analytic price for European options (call/put).
[[nodiscard]] Real black_scholes_price(const Option& opt, const Market& mkt);

} // namespace hlb::mc

