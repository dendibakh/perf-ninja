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
  constexpr int blockSize = 4;
  auto step = [hash_map, &result](const int val){
    // auto bucketPtr = hash_map->getBucketAddress(val);
    int temp = getSumOfDigits(val);
    if (hash_map->find(val))
      result += temp;
  };
  for (int i = 0; i < lookups.size();i += blockSize) {
    if (i < lookups.size() - 4) {
      __builtin_prefetch(hash_map->getBucketAddress(lookups[i+4]));
      __builtin_prefetch(hash_map->getBucketAddress(lookups[i+5]));
      __builtin_prefetch(hash_map->getBucketAddress(lookups[i+6]));
      __builtin_prefetch(hash_map->getBucketAddress(lookups[i+7]));
    }

    step(lookups[i]);
    if (i+1 < lookups.size()) step(lookups[i+1]);
    if (i+2 < lookups.size()) step(lookups[i+2]);
    if (i+3 < lookups.size()) step(lookups[i+3]);
  }

  return result;
}
