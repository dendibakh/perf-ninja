#include "solution.hpp"
#include <algorithm>

bool solution(MatrixOfDoubles &in, MatrixOfDoubles &out) {
  constexpr int B = 16;
  int size = in.size();
  for (int r0 = 0; r0 < size; r0 += B) {
    for (int c0 = 0; c0 < size; c0 += B) {
      for (int r = r0; r < std::min(r0 + B, size); r++) {
        for (int c = c0; c < std::min(c0 + B, size); c++) {
          out[r][c] = in[c][r];
        }
      }
    }
  }
  return out[0][size - 1];
}

/*
original
-----------------------------------------------------
Benchmark           Time             CPU   Iterations
-----------------------------------------------------
bench1           4.97 ms         4.78 ms          613

B = 16
-----------------------------------------------------
Benchmark           Time             CPU   Iterations
-----------------------------------------------------
bench1           3.27 ms         3.16 ms          907
*/