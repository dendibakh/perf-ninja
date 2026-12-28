#include "solution.hpp"
#include <atomic>
#include <cstring>
#include <omp.h>
#include <vector>
#include <new>

std::size_t solution(const std::vector<uint32_t> &data, int thread_count) {
  // Using std::atomic counters to disallow compiler to promote `target`
  // memory location into a register. This way we ensure that the store
  // to `target` stays inside the loop.

#if defined(__cpp_lib_hardware_interference_size)
  constexpr std::size_t CACHE_LINE_SIZE =
      std::hardware_destructive_interference_size;
#elif defined(__APPLE__) && defined(__aarch64__)
  constexpr std::size_t CACHE_LINE_SIZE = 128;
#else
  constexpr std::size_t CACHE_LINE_SIZE = 64;
#endif

  struct alignas(CACHE_LINE_SIZE) Accumulator {
    std::atomic<uint32_t> value = 0;
  };
  std::vector<Accumulator> accumulators(thread_count);

#pragma omp parallel num_threads(thread_count) default(none)                   \
    shared(accumulators, data)
  {
    int target_index = omp_get_thread_num();
    auto &target = accumulators[target_index];

#pragma omp for
    for (int i = 0; i < data.size(); i++) {
      // Perform computation on each input
      auto item = data[i];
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
