
#include "solution.h"
#include <memory>
#include <arm_neon.h>

void imageSmoothing(const InputVector &input, uint8_t radius,
                    OutputVector &output) {
  int pos = 0;
  int currentSum = 0;
  int size = static_cast<int>(input.size());

  // 1. left border - time spend in this loop can be ignored, no need to
  // optimize it
  for (int i = 0; i < std::min<int>(size, radius); ++i) {
    currentSum += input[i];
  }

  int limit = std::min(radius + 1, size - radius);
  for (pos = 0; pos < limit; ++pos) {
    currentSum += input[pos + radius];
    output[pos] = currentSum;
  }

  // 2. main loop.
  limit = size - radius;
  uint16x8_t zero = vdupq_n_s16(0);
  int16x8_t carry = vdupq_n_s16(currentSum);
  for (; pos + 8 < limit; pos += 8) {
    uint8x8_t add = vld1_u8(&input[pos + radius]);
    uint8x8_t sub = vld1_u8(&input[pos - radius - 1]);
    int16x8_t delta = vreinterpretq_s16_u16(vsubl_u8(add, sub));
    int16x8_t shift0 = vaddq_s16(delta, vextq_s16(zero, delta, 7));
    int16x8_t shift1 = vaddq_s16(shift0, vextq_s16(zero, shift0, 6));
    int16x8_t shift2 = vaddq_s16(shift1, vextq_s16(zero, shift1, 4));
    int16x8_t result = vaddq_s16(shift2, carry);
    vst1q_u16(&output[pos], vreinterpretq_u16_s16(result));
    carry = vdupq_laneq_s16(result, 7); 
  }
  currentSum = vgetq_lane_s16(carry, 0);
  for (; pos < limit; ++pos) {
    currentSum -= input[pos - radius - 1];
    currentSum += input[pos + radius];
    output[pos] = currentSum;
  }

  // 3. special case, executed only if size <= 2*radius + 1
  limit = std::min(radius + 1, size);
  for (; pos < limit; pos++) {
    output[pos] = currentSum;
  }

  // 4. right border - time spend in this loop can be ignored, no need to
  // optimize it
  for (; pos < size; ++pos) {
    currentSum -= input[pos - radius - 1];
    output[pos] = currentSum;
  }
}

/*
Benchmark                  Time             CPU   Iterations
------------------------------------------------------------
bench_partial_sum       22.5 us         24.4 us       114954

(the previous one)
------------------------------------------------------------
Benchmark                  Time             CPU   Iterations
------------------------------------------------------------
bench_partial_sum       7.92 us         8.75 us       323924

------------------------------------------------------------
Benchmark                  Time             CPU   Iterations
------------------------------------------------------------
bench_partial_sum       24.8 us         27.3 us       103994
*/