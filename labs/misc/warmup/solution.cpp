
#include "solution.h"

int solution(int *arr, int N) {
  return (N & 1) ? N * ((N + 1) / 2) : (N / 2) * (N + 1);
}
