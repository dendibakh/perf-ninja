#include "solution.hpp"
#include <vector>
#include <bitset>
#include <iostream>

uint16_t checksum(const Blob &blob) {
  unsigned sum = 0;
  for (auto value : blob) {
    sum += value;
  }
  uint16_t x = sum >> 16, y = sum % (1 << 16);
  y += x;
  y += y < x;
  return y;
}

/*
-----------------------------------------------------
Benchmark           Time             CPU   Iterations
-----------------------------------------------------
bench1           53.1 us         58.8 us        47355

-----------------------------------------------------
Benchmark           Time             CPU   Iterations
-----------------------------------------------------
bench1           2.23 us         2.47 us      1146838
*/