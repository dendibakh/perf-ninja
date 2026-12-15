#include "solution.hpp"
#include <algorithm>
#include <arm_neon.h>

Position<std::uint32_t> solution(std::vector<Position<std::uint32_t>> const &input) {
  std::uint64_t x = 0;
  std::uint64_t y = 0;
  std::uint64_t z = 0;

  uint64x2_t accX0 = vdupq_n_u64(0), accX1 = vdupq_n_u64(0), accX2 = vdupq_n_u64(0);
  uint64x2_t accY0 = vdupq_n_u64(0), accY1 = vdupq_n_u64(0), accY2 = vdupq_n_u64(0);
  uint64x2_t accZ0 = vdupq_n_u64(0), accZ1 = vdupq_n_u64(0), accZ2 = vdupq_n_u64(0);

  std::size_t pos = 0;
  for (; pos + 12 <= input.size(); pos += 12) {
    uint32x4x3_t a = vld3q_u32(&(input[pos].x));       // positions pos..pos+3
    uint32x4x3_t b = vld3q_u32(&(input[pos + 4].x));   // positions pos+4..pos+7
    uint32x4x3_t c = vld3q_u32(&(input[pos + 8].x));   // positions pos+4..pos+7

    accX0 = vpadalq_u32(accX0, a.val[0]);
    accX1 = vpadalq_u32(accX1, b.val[0]);
    accX2 = vpadalq_u32(accX2, c.val[0]);
    accY0 = vpadalq_u32(accY0, a.val[1]);
    accY1 = vpadalq_u32(accY1, b.val[1]);
    accY2 = vpadalq_u32(accY2, c.val[1]);
    accZ0 = vpadalq_u32(accZ0, a.val[2]);
    accZ1 = vpadalq_u32(accZ1, b.val[2]);
    accZ2 = vpadalq_u32(accZ2, c.val[2]);
  }

  // combine the two sets in the vector domain, then cross to scalar once per field
  x = vaddvq_u64(vaddq_u64(vaddq_u64(accX0, accX1), accX2));
  y = vaddvq_u64(vaddq_u64(vaddq_u64(accY0, accY1), accY2));
  z = vaddvq_u64(vaddq_u64(vaddq_u64(accZ0, accZ1), accZ2));
  for (; pos < input.size(); pos++) {
    x += input[pos].x;
    y += input[pos].y;
    z += input[pos].z;
  }

  return {
          static_cast<std::uint32_t>(x / std::max<std::uint64_t>(1, input.size())),
          static_cast<std::uint32_t>(y / std::max<std::uint64_t>(1, input.size())),
          static_cast<std::uint32_t>(z / std::max<std::uint64_t>(1, input.size())),
  };
}

/*
Benchmark           Time             CPU   Iterations
-----------------------------------------------------
bench1           2.57 us         2.78 us       996686

Benchmark           Time             CPU   Iterations
-----------------------------------------------------
bench1           3.71 us         3.68 us       760345
Benchmark           Time             CPU   Iterations
-----------------------------------------------------
bench1           3.70 us         3.67 us       764718 (latest)
Benchmark           Time             CPU   Iterations
-----------------------------------------------------
bench1           2.47 us         2.46 us      1143836
*/