#include "solution.hpp"
#include <algorithm>

constexpr int TILE_SIZE = 32;

bool solution(MatrixOfDoubles &in, MatrixOfDoubles &out) {
  for (int i = 0; i < in.size(); i += TILE_SIZE) {
    for (int j = 0; j < in.size(); j += TILE_SIZE) {
      for (int ii = i;
           ii < std::min(i + TILE_SIZE, static_cast<int>(in.size())); ++ii) {
        for (int jj = j;
             jj < std::min(j + TILE_SIZE, static_cast<int>(in.size())); ++jj) {
          out[ii][jj] = in[jj][ii];
        }
      }
    }
  }
  return out[0][in.size() - 1];
}
