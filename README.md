# hpc-latency-benchmarks

A benchmark-driven C++20 playground for **latency + throughput** optimization of compute kernels relevant to:
- **HFT / low-latency**: tail latency (p99) and jitter matters, not just averages
- **NVIDIA / GPU**: kernel launch overhead vs throughput scaling
- **HPC**: memory layout (AoS vs SoA), SIMD/SIMT progression, roofline thinking

## Problem
We price **European options** using **Monte Carlo simulation** under Black–Scholes dynamics:

\[ S_T = S_0 \exp\left((r-q-\tfrac{1}{2}\sigma^2)T + \sigma\sqrt{T}Z\right) \]

and estimate:

\[ \text{Price} = e^{-rT} \mathbb{E}[\max(\pm(S_T-K),0)] \]

This is compute-heavy (random paths) and sensitive to memory layout + vectorization.

## What’s implemented (so far)
Kernels are deliberately staged:
- **Kernel 1 — AoS scalar (`aos`)**: `std::vector<Option>` baseline.
- **Kernel 2 — SoA scalar (`soa`)**: same math, but SoA input layout to enable better cache behavior + SIMD later.

Next planned:
- **Kernel 3 — explicit SIMD** (AVX2/AVX-512 on x86, NEON on Apple Silicon)
- **Kernel 4/5 — CUDA naive + optimized** (optional build flag)

## Repo layout
- `include/hlb/` public headers
- `src/` core implementations
- `app/` small CLI (`hlb_mc_cli`)
- `benchmarks/` throughput benchmarks + latency/jitter harness
- `tests/` correctness (GTest)
- `scripts/` plotting/report helpers

## Build
This project uses CMake (3.20+) and FetchContent to pull GTest + Google Benchmark.

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
```

## Quick smoke run (CLI)
```sh
./build/hlb_mc_cli 200000 aos
./build/hlb_mc_cli 200000 soa
```

## Correctness
```sh
ctest --test-dir build --output-on-failure
```

## Throughput benchmarks
```sh
./build/hlb_bench --benchmark_min_time=0.2
# Optional JSON export:
./build/hlb_bench --benchmark_format=json --benchmark_out=bench.json
```

## Latency / jitter (p99)
This measures **per-invocation** latency (single option price) repeatedly and reports p50/p99.

```sh
./build/hlb_latency 2000 10000 aos latency_aos.json
./build/hlb_latency 2000 10000 soa latency_soa.json
python3 scripts/plot_results.py latency_aos.json latency_soa.json
```

## Notes on methodology (starter)
- Always run Release builds.
- Expect first-run effects (page faults, branch predictor warmup). The harness does a short warmup.
- For serious tail-latency work, pin to a core and disable frequency scaling (documented later).

## Roadmap (kernel evolution)
1. SoA layout + no branching payoff (branchless max)
2. Vectorized RNG + explicit SIMD payoff/exp (platform-specific)
3. Multi-option batching + reduction strategies
4. CUDA port (global memory baseline)
5. CUDA optimization (coalescing, warp reductions, shared memory where appropriate)
6. Add docs: roofline plots, cache-miss attribution, perf/Nsight recipes
