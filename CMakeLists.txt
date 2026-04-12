cmake_minimum_required(VERSION 3.20)

project(hpc_latency_benchmarks VERSION 0.1.0 LANGUAGES CXX)

# --- Options
option(HLB_ENABLE_TESTS "Build tests" ON)
option(HLB_ENABLE_BENCHMARKS "Build benchmarks" ON)
option(HLB_ENABLE_LTO "Enable link-time optimization" OFF)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# --- Defaults
if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

# --- Warnings
add_library(hlb_warnings INTERFACE)
target_compile_options(hlb_warnings INTERFACE
  $<$<CXX_COMPILER_ID:Clang,AppleClang,GNU>:-Wall -Wextra -Wpedantic -Wconversion -Wsign-conversion>
)

# --- Core library
add_library(hlb_mc
  src/core/black_scholes.cpp
  src/core/mc_kernels.cpp
  src/core/stats.cpp
)

target_include_directories(hlb_mc PUBLIC include)
target_link_libraries(hlb_mc PUBLIC hlb_warnings)
target_compile_definitions(hlb_mc PUBLIC $<$<CONFIG:Release>:NDEBUG>)

if(HLB_ENABLE_LTO)
  include(CheckIPOSupported)
  check_ipo_supported(RESULT ipo_supported OUTPUT ipo_error)
  if(ipo_supported)
    set_property(TARGET hlb_mc PROPERTY INTERPROCEDURAL_OPTIMIZATION TRUE)
  endif()
endif()

# --- CLI app
add_executable(hlb_mc_cli app/mc_cli.cpp)
target_link_libraries(hlb_mc_cli PRIVATE hlb_mc)

# --- Dependencies via FetchContent
include(FetchContent)

if(HLB_ENABLE_TESTS)
  enable_testing()

  FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
  )
  set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
  FetchContent_MakeAvailable(googletest)

  add_executable(hlb_tests
    tests/test_black_scholes.cpp
    tests/test_kernels_equivalence.cpp
  )
  target_link_libraries(hlb_tests PRIVATE hlb_mc GTest::gtest_main)
  include(GoogleTest)
  gtest_discover_tests(hlb_tests)
endif()

if(HLB_ENABLE_BENCHMARKS)
  FetchContent_Declare(
    benchmark
    URL https://github.com/google/benchmark/archive/refs/tags/v1.8.4.zip
  )
  set(BENCHMARK_ENABLE_GTEST_TESTS OFF CACHE BOOL "" FORCE)
  set(BENCHMARK_ENABLE_TESTING OFF CACHE BOOL "" FORCE)
  FetchContent_MakeAvailable(benchmark)

  add_executable(hlb_bench
    benchmarks/main_bench.cpp
  )
  target_link_libraries(hlb_bench PRIVATE hlb_mc benchmark::benchmark)

  add_executable(hlb_latency
    benchmarks/latency_jitter.cpp
  )
  target_link_libraries(hlb_latency PRIVATE hlb_mc)
endif()
