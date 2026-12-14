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
  const int window = 50;
  const int size = lookups.size();
  const int bucket = hash_map->N_Buckets;
  std::vector<int> vector_index(lookups.size());
  for (int i = 0; i < size; i++) {
    vector_index[i] = lookups[i] % bucket;
  }
  for (int i = 0; i < size - window; i++) {
    __builtin_prefetch(&hash_map->m_vector[vector_index[i + window]]);
    if (hash_map->m_vector[vector_index[i]] != hash_map->UNUSED) {
      result += getSumOfDigits(lookups[i]);
    }
  }
  for (int i = std::max(0, size - window); i < size; i++) {
    if (hash_map->m_vector[vector_index[i]] != hash_map->UNUSED) {
      result += getSumOfDigits(lookups[i]);
    }
  }

  return result;
}

/*
-----------------------------------------------------
Benchmark           Time             CPU   Iterations
-----------------------------------------------------
bench1           34.7 ms         33.4 ms           85

window = 5
-----------------------------------------------------
Benchmark           Time             CPU   Iterations
-----------------------------------------------------
bench1           21.4 ms         20.5 ms          137

window = 10
-----------------------------------------------------
Benchmark           Time             CPU   Iterations
-----------------------------------------------------
bench1           17.0 ms         16.3 ms          173

window = 15
-----------------------------------------------------
Benchmark           Time             CPU   Iterations
-----------------------------------------------------
bench1           15.0 ms         14.3 ms          196
*/