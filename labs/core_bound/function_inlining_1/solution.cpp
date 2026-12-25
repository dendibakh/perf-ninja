
#include "solution.h"
#include <algorithm>
#include <stdlib.h>

static inline int compare(const void* lhs, const void* rhs) {
  auto &a = *reinterpret_cast<const S *>(lhs);
  auto &b = *reinterpret_cast<const S *>(rhs);
  int firstLess = a.key1 < b.key1 ? -1 : 1;
  int secondLess = a.key2 < b.key2 ? -1 : a.key2 > b.key2 ? 1 : 0;

  return a.key1 != b.key1 ? firstLess : secondLess;
}

void solution(std::array<S, N> &arr) {
  std::sort(arr.begin(), arr.end(), [](const auto a, const auto b) {
    int firstLess = a.key1 < b.key1 ? 1 : 0;
    int secondLess = a.key2 < b.key2 ? 1 : 0;
    return a.key1 != b.key1 ? firstLess : secondLess;
  });
}
