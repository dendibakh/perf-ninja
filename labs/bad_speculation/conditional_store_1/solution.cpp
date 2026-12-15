
#include "solution.h"

// Select items which have S.first in range [lower..upper]
std::size_t select(std::array<S, N> &output, const std::array<S, N> &input,
                   const std::uint32_t lower, const std::uint32_t upper) {
  std::size_t count = 0;
  for (const auto item : input) {
    output[count] = item;
    count += (lower <= item.first) && (item.first <= upper);
  }
  return count;
}

/*
Benchmark                        Time             CPU   Iterations
------------------------------------------------------------------
bench1/iterations:10000        216 us          215 us        10000

Benchmark                        Time             CPU   Iterations
------------------------------------------------------------------
bench1/iterations:10000       25.5 us         25.0 us        10000
*/