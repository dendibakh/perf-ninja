#include "solution.hpp"
#include <algorithm>
#include <cassert>
#include <type_traits>
#include <iostream>

// The alignment algorithm which computes the alignment of the given sequence
// pairs.
result_t compute_alignment(std::vector<sequence_t> const &sequences1,
                           std::vector<sequence_t> const &sequences2)
{
  result_t result{};

  int sequence_count = sequences1.size();
  // for (size_t sequence_idx = 0; sequence_idx < sequences1.size();
  //      ++sequence_idx) {
  std::vector<std::vector<uint8_t>> transposed_sequences1(200, std::vector<uint8_t> (sequence_count));
  std::vector<std::vector<uint8_t>> transposed_sequences2(200, std::vector<uint8_t> (sequence_count));
  for (int i = 0; i < 200; i++) {
    for (int j = 0; j < sequence_count; j++) {
      transposed_sequences1[i][j] = sequences1[j][i];
      transposed_sequences2[i][j] = sequences2[j][i];
    }
  }
  using score_t = int16_t;
  using column_t = std::array<score_t, sequence_size_v + 1>;

  /*
   * Initialise score values.
   */
  const score_t gap_open{-11};
  const score_t gap_extension{-1};
  const score_t match{6};
  const score_t mismatch{-4};

  /*
   * Setup the matrix.
   * Note we can compute the entire matrix with just one column in memory,
   * since we are only interested in the last value of the last column in the
   * score matrix.
   */
  // std::vector<column_t> score_column(sequence_count);
  std::vector<std::vector<int16_t>> score_column(201, std::vector<int16_t> (sequence_count));
  // std::vector<column_t> horizontal_gap_column(sequence_count);
  std::vector<std::vector<int16_t>> horizontal_gap_column(201, std::vector<int16_t> (sequence_count));
  std::vector<score_t> last_vertical_gap(sequence_count);

  /*
   * Initialise the first column of the matrix.
   */
  for (int index = 0; index < sequence_count; index++)
  {
    horizontal_gap_column[0][index] = gap_open;
    last_vertical_gap[index] = gap_open;
  }
  for (size_t i = 1; i < score_column.size(); i++)
  {
    for (int index = 0; index < sequence_count; index++) {
      score_column[i][index] = last_vertical_gap[index];
      horizontal_gap_column[i][index] = last_vertical_gap[index] + gap_open;
      last_vertical_gap[index] += gap_extension;
    }
  }

  /*
   * Compute the main recursion to fill the matrix.
   */
  for (unsigned col = 1; col <= sequences2[0].size(); ++col)
  {
    std::vector<score_t> last_diagonal_score(sequence_count);
    for (int index = 0; index < sequence_count; index++)
    {
      last_diagonal_score[index] = score_column[0][index]; // Cache last diagonal score to compute this cell.
      score_column[0][index] = horizontal_gap_column[0][index];
      last_vertical_gap[index] = horizontal_gap_column[0][index] + gap_open;
      horizontal_gap_column[0][index] += gap_extension;
    }

    for (unsigned row = 1; row <= sequences1[0].size(); ++row)
    {
      // Compute next score from diagonal direction with match/mismatch.
      for (int index = 0; index < sequence_count; index++)
      {
        score_t best_cell_score = last_diagonal_score[index] 
                                + (transposed_sequences1[row - 1][index] == transposed_sequences2[col - 1][index] ? match : mismatch);
        // Determine best score from diagonal, vertical, or horizontal
        // direction.
        best_cell_score = std::max(best_cell_score, last_vertical_gap[index]);
        best_cell_score = std::max(best_cell_score, horizontal_gap_column[row][index]);
        // Cache next diagonal value and store optimum in score_column.
        last_diagonal_score[index] = score_column[row][index];
        score_column[row][index] = best_cell_score;
        // Compute the next values for vertical and horizontal gap.
        best_cell_score += gap_open;
        last_vertical_gap[index] += gap_extension;
        horizontal_gap_column[row][index] += gap_extension;
        // Store optimum between gap open and gap extension.
        last_vertical_gap[index] = std::max(last_vertical_gap[index], best_cell_score);
        horizontal_gap_column[row][index] = std::max(horizontal_gap_column[row][index], best_cell_score);
      }
    }
  }

  for (int index = 0; index < sequence_count; index++) {
    result[index] = score_column.back()[index];
  }
  // Report the best score.
  // result[sequence_idx] = score_column.back();

  return result;
}

/*
------------------------------------------------------------------
Benchmark                        Time             CPU   Iterations
------------------------------------------------------------------
bench_compute_alignment    1744323 ns      1894407 ns         1478

Benchmark                        Time             CPU   Iterations
------------------------------------------------------------------
bench_compute_alignment     554010 ns       529448 ns         5286

------------------------------------------------------------------
Benchmark                        Time             CPU   Iterations
------------------------------------------------------------------
bench_compute_alignment    1093240 ns      1027084 ns         2702

*/