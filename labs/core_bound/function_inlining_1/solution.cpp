
#include "solution.h"
#include <algorithm>
#include <stdlib.h>

static int compare(const void *lhs, const void *rhs) {
  auto &a = *reinterpret_cast<const S *>(lhs);
  auto &b = *reinterpret_cast<const S *>(rhs);

  if (a.key1 < b.key1)
    return -1;

  if (a.key1 > b.key1)
    return 1;

  if (a.key2 < b.key2)
    return -1;

  if (a.key2 > b.key2)
    return 1;

  return 0;
}

// __attribute__((always_inline)) static bool cmp(const S &a, const S &b) {
//   return a.key1 < b.key1 || (a.key1 == b.key1 && a.key2 < b.key2);
// }

void solution(std::array<S, N> &arr) {
  std::sort(arr.begin(), arr.end(), [&] (auto a, auto b) __attribute__((always_inline)) {
    return (a.key1 < b.key1 || (a.key1 == b.key1 && a.key2 < b.key2));
  });
  // std::sort(arr.begin(), arr.end(), cmp);
  // qsort(arr.data(), arr.size(), sizeof(S), compare);
}

/*
Benchmark           Time             CPU   Iterations
-----------------------------------------------------
bench1            660 us          658 us         4239


-----------------------------------------------------
Benchmark           Time             CPU   Iterations
-----------------------------------------------------
bench1            331 us          359 us         7869
*/