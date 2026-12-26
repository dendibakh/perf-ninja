#include "solution.hpp"
#include <algorithm>

bool solution(MatrixOfDoubles &in, MatrixOfDoubles &out) {
  int size = in.size();
  for (int ii = 0; ii < size; ii += BLOCK_SIZE) {
    for (int jj = 0; jj < size; jj += BLOCK_SIZE) {
      
      for (int i = ii;i < std::min(size, ii + BLOCK_SIZE);i ++) {
        for (int j = jj;j < std::min(size, jj + BLOCK_SIZE);j ++) {
          out[i][j] = in[j][i];
        }
      }
    }
  }
  return out[0][size - 1];
}
