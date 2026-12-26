#include "solution.hpp"
#include <atomic>
#include <cstring>
#include <omp.h>
#include <vector>

std::size_t solution(const std::vector<uint32_t> &data, int thread_count) {
  // Using std::atomic counters to disallow compiler to promote `target`
  // memory location into a register. This way we ensure that the store
  // to `target` stays inside the loop.
  struct Accumulator {
    // std::atomic<uint32_t> value = 0;
    uint32_t value = 0;
  };
  alignas(64) std::vector<Accumulator> accumulators(thread_count);
  alignas(64) std::vector<uint32_t> aligned(data.begin(), data.end());

#pragma omp parallel num_threads(thread_count) default(none)                   \
    shared(accumulators, aligned)
  {
    int target_index = omp_get_thread_num();
    auto &target = accumulators[target_index];

#pragma omp for
    for (int i = 0; i < aligned.size(); i++) {
      // Perform computation on each input
      auto item = aligned[i];
      item += 1000;
      item ^= 0xADEDAE;
      item |= (item >> 24);

      // Write result to accumulator
      target.value += item % 13;
    }
  }

  std::size_t result = 0;
  for (const auto &accumulator : accumulators) {
    result += accumulator.value;
  }
  return result;
}
