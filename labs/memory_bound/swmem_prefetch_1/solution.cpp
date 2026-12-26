#include "solution.hpp"

static int getSumOfDigits(int n) {
  int sum = 0;
  while (n != 0) {
    sum = sum + n % 10;
    n = n / 10;
  }
  return sum;
}

int solution(const hash_map_t *hash_map, const std::vector<int> &lookups) {
  int result = 0;
  auto step = [hash_map, &result](const int val){
    if (hash_map->find(val))
      result += getSumOfDigits(val);
  };
  constexpr std::size_t distance = 16;
  const std::size_t n = lookups.size();

  for (std::size_t i = 0; i < n; i++) {
    if (i + distance < n)
      __builtin_prefetch(hash_map->getBucketAddress(lookups[i + distance]));
    step(lookups[i]);
  }


  return result;
}
