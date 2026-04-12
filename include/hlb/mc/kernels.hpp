#pragma once

#include "hlb/common/types.hpp"
#include "hlb/common/stats.hpp"
#include "hlb/mc/option.hpp"

#include <cstddef>
#include <vector>

namespace hlb::mc {

enum class KernelId {
  AosScalar,
  SoaScalar,
};

struct PriceRequest {
  std::vector<Option> options; // for AoS kernel
  // SoA view (used if filled). If empty, can be derived from `options`.
  std::vector<Real> strikes;
  std::vector<Real> maturities;
  std::vector<unsigned char> is_call;

  Market market{};
  std::size_t paths{100'000};
  Seed seed{1};
  KernelId kernel{KernelId::AosScalar};
};

struct PriceResult {
  // One price per option.
  std::vector<Real> prices;
  // One stderr per option (estimated via sample variance).
  std::vector<Real> stderr;
};

[[nodiscard]] PriceResult price_european_mc(const PriceRequest& req);

} // namespace hlb::mc

