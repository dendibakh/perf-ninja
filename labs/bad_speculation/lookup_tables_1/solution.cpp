#include "solution.hpp"
#include <algorithm>

bool fill = false;
std::vector<int> lookUpTable(101, 0);

static std::size_t mapToBucket(std::size_t v)
{
  //   size of a bucket
  return lookUpTable[std::min(v, static_cast<size_t> (100))];
  // if      (v < 13)  return 0; //   13
  // else if (v < 29)  return 1; //   16
  // else if (v < 41)  return 2; //   12
  // else if (v < 53)  return 3; //   12
  // else if (v < 71)  return 4; //   18
  // else if (v < 83)  return 5; //   12
  // else if (v < 100) return 6; //   17
  // return DEFAULT_BUCKET;
}

std::array<std::size_t, NUM_BUCKETS> histogram(const std::vector<int> &values)
{
  if (!fill)
  {
    fill = true;
    for (int i = 13; i < 29; i++)
    {
      lookUpTable[i] = 1;
    }
    for (int i = 29; i < 41; i++)
    {
      lookUpTable[i] = 2;
    }
    for (int i = 41; i < 53; i++)
    {
      lookUpTable[i] = 3;
    }
    for (int i = 53; i < 71; i++)
    {
      lookUpTable[i] = 4;
    }
    for (int i = 71; i < 83; i++)
    {
      lookUpTable[i] = 5;
    }
    for (int i = 83; i < 100; i++)
    {
      lookUpTable[i] = 6;
    }
    lookUpTable[100] = DEFAULT_BUCKET;
  }
  std::array<std::size_t, NUM_BUCKETS> retBuckets1{0};
  std::array<std::size_t, NUM_BUCKETS> retBuckets2{0};
  std::array<std::size_t, NUM_BUCKETS> retBuckets3{0};
  int pos = 0;
  for (; pos + 3 <= values.size(); pos += 3) {
    retBuckets1[mapToBucket(values[pos])]++;
    retBuckets2[mapToBucket(values[pos + 1])]++;
    retBuckets3[mapToBucket(values[pos + 2])]++;
  }
  for (; pos < values.size(); pos++) {
    retBuckets1[mapToBucket(values[pos])]++;
  }
  
  for (int i = 0; i < NUM_BUCKETS; i++) {
    retBuckets1[i] += retBuckets2[i] + retBuckets3[i];
  }
  return retBuckets1;
}

/*
Benchmark           Time             CPU   Iterations
-----------------------------------------------------
bench1           4529 us         4545 us          621

-----------------------------------------------------
Benchmark           Time             CPU   Iterations
-----------------------------------------------------
bench1           1071 us         1071 us         2611
*/