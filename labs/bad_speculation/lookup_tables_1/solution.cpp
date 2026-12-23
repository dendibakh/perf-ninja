#include "solution.hpp"

constexpr std::array<std::size_t, 151> prepare() {
  std::array<std::size_t, 151> values{};
  for (std::size_t i = 0; i <= 150;i ++) {
      values[i] =  DEFAULT_BUCKET;
      if      (i < 13)  values[i] =  0; //   13
      else if (i < 29)  values[i] =  1; //   16
      else if (i < 41)  values[i] =  2; //   12
      else if (i < 53)  values[i] =  3; //   12
      else if (i < 71)  values[i] =  4; //   18
      else if (i < 83)  values[i] =  5; //   12
      else if (i < 100) values[i] =  6; //   17
  }
  return values;
}

static constexpr std::array<std::size_t, 151> items = prepare();

static std::size_t mapToBucket(std::size_t v) {                              //   size of a bucket
  if      (v < 13)  return 0; //   13
  else if (v < 29)  return 1; //   16
  else if (v < 41)  return 2; //   12
  else if (v < 53)  return 3; //   12
  else if (v < 71)  return 4; //   18
  else if (v < 83)  return 5; //   12
  else if (v < 100) return 6; //   17
  return DEFAULT_BUCKET;
}

std::array<std::size_t, NUM_BUCKETS> histogram(const std::vector<int> &values) {
  prepare();
  std::array<std::size_t, NUM_BUCKETS> retBuckets{0};
  for (auto v : values) {
    retBuckets[items.at(v)]++;
  }
  return retBuckets;
}
