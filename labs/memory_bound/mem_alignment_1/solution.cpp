
#include "solution.h"
#include <random>

// ******************************************
// Change this function
// ******************************************
// This function allows you to change the number of columns in a matrix. 
// In other words, it defines how many elements are in each row.
// hint: you need to allocate dummy columns to achieve proper data alignment.
int n_columns(int N) {
  if (N <= 64) return 64;
  if (N <= 65) return 80;
  if (N <= 129) return 144;
  if (N <= 513) return 528;
  return 1040;
}
// ******************************************

// DO NOT change any of the functions below.
// The following applies to all functions below:
// You will notice the functions have `K` argument in addition to `N`.
// This is because these functions are prepared for matrices with aligned rows.
// I.e. a matrix has N x N elements, but its actual dimensions are N x K since
// it has padding. However, only N x N elements are used.
void initRandom(Matrix &matrix, int N, int K) {
  std::default_random_engine generator;
  std::uniform_real_distribution<float> distribution(-0.95f, 0.95f);
  for (int i = 0; i < N; i++)
    for (int j = 0; j < N; j++)
      matrix[i * K + j] = distribution(generator);
}

void initZero(Matrix &matrix, int N, int K) {
  for (int i = 0; i < N; i++)
    for (int j = 0; j < N; j++)
      matrix[i * K + j] = 0.0f;
}

void copyFromMatrix(const Matrix &from, Matrix &to, int N, int K) {
  for (int i = 0; i < N; i++)
    for (int j = 0; j < N; j++)
      to[i * K + j] = from[i * N + j];
}

// A simple GEMM. Use only for small matrices (up to 100 x 100)
void interchanged_matmul(float* RESTRICT A, 
                         float* RESTRICT B,
                         float* RESTRICT C, int N, int K) {
  for (int i = 0; i < N; ++i)
    for (int k = 0; k < N; ++k)
      for (int j = 0; j < N; ++j)
        C[i * K + j] += A[i * K + k] * B[k * K + j];
}

// Here is a blocked version for larger matrix sizes (e.g. 512 x 512 and beyond).
void blocked_matmul(float* RESTRICT A, 
                    float* RESTRICT B,
                    float* RESTRICT C, int N, int K) {
  constexpr int blockSize = 64;
  for (int ii = 0; ii < N; ii += blockSize)
    for (int kk = 0; kk < N; kk += blockSize)
      for (int jj = 0; jj < N; jj += blockSize)
        for (int i = ii; i < std::min(ii + blockSize, N); ++i)
          for (int k = kk; k < std::min(kk + blockSize, N); ++k)
            for (int j = jj; j < std::min(jj + blockSize, N); ++j)                        
              C[i * K + j] += A[i * K + k] * B[k * K + j];
}

/*
bench1/_63         15.3 us         16.6 us       168722
bench1/_64         12.4 us         13.5 us       207553
bench1/_65         16.2 us         17.6 us       159315
bench1/_128         106 us          116 us        24232
bench1/_256         918 us          999 us         2806
bench1/_511       10316 us        11215 us          251
bench1/_512       10428 us        11338 us          245
bench1/_513       11403 us        12398 us          227
bench1/_1024      97645 us       106154 us           26

-------------------------------------------------------
Benchmark             Time             CPU   Iterations (after)
-------------------------------------------------------
bench1/_63         13.3 us         14.6 us       192001
bench1/_64         12.2 us         13.5 us       208939
bench1/_65         13.6 us         15.0 us       185875
bench1/_128         104 us          114 us        24219
bench1/_256         898 us          994 us         2815
bench1/_511        7392 us         8181 us          342
bench1/_512        7288 us         8069 us          347
bench1/_513        7982 us         8809 us          315
bench1/_1024      60892 us        67220 us           42
*/