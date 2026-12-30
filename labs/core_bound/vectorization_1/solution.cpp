#include "solution.hpp"
#include <algorithm>
#include <cassert>

result_t compute_alignment(
    const std::vector<sequence_t>& sequences1,
    const std::vector<sequence_t>& sequences2) {

    using score_t = int16_t;

    constexpr size_t N = sequence_size_v;
    constexpr size_t K = sequence_count_v;

    constexpr score_t gap_open = -11;
    constexpr score_t gap_extension = -1;
    constexpr score_t match = 6;
    constexpr score_t mismatch = -4;

    assert(sequences1.size() == sequences2.size());
    assert(sequences1.size() <= K);

    const size_t count = sequences1.size();

    result_t result{};

    // CHANGE 1: Transpose input sequences.
    // Store independent sequence values contiguously.

    std::array<std::array<score_t, K>, N> seq1{};
    std::array<std::array<score_t, K>, N> seq2{};

    for (size_t s = 0; s < count; ++s) {
        for (size_t i = 0; i < N; ++i) {
            seq1[i][s] = sequences1[s][i];
            seq2[i][s] = sequences2[s][i];
        }
    }

    // CHANGE 2: Maintain independent state
    // for every sequence pair.

    using lane_t = std::array<score_t, K>;
    using column_t = std::array<lane_t, N + 1>;

    column_t score_column{};
    column_t horizontal_gap_column{};

    lane_t last_vertical_gap{};
    lane_t last_diagonal_score{};

    // Initialize first column.

    for (size_t s = 0; s < K; ++s) {
        horizontal_gap_column[0][s] = gap_open;
        last_vertical_gap[s] = gap_open;
    }

    for (size_t row = 1; row <= N; ++row) {
        for (size_t s = 0; s < K; ++s) {
            score_column[row][s] =
                last_vertical_gap[s];

            horizontal_gap_column[row][s] =
                last_vertical_gap[s] + gap_open;

            last_vertical_gap[s] += gap_extension;
        }
    }

    // CHANGE 3: Reorder the main loops.

    for (size_t col = 1; col <= N; ++col) {

        for (size_t s = 0; s < K; ++s) {
            last_diagonal_score[s] =
                score_column[0][s];

            score_column[0][s] =
                horizontal_gap_column[0][s];

            last_vertical_gap[s] =
                horizontal_gap_column[0][s] + gap_open;

            horizontal_gap_column[0][s] +=
                gap_extension;
        }

        for (size_t row = 1; row <= N; ++row) {

            // Independent iterations:
            // This is the vectorization candidate.

            for (size_t s = 0; s < K; ++s) {

                score_t best_cell_score =
                    last_diagonal_score[s] +
                    (seq1[row - 1][s] ==
                     seq2[col - 1][s]
                         ? match : mismatch);

                best_cell_score = std::max(
                    best_cell_score,
                    last_vertical_gap[s]);

                best_cell_score = std::max(
                    best_cell_score,
                    horizontal_gap_column[row][s]);

                last_diagonal_score[s] =
                    score_column[row][s];

                score_column[row][s] =
                    best_cell_score;

                best_cell_score += gap_open;

                last_vertical_gap[s] +=
                    gap_extension;

                horizontal_gap_column[row][s] +=
                    gap_extension;

                last_vertical_gap[s] = std::max(
                    last_vertical_gap[s],
                    best_cell_score);

                horizontal_gap_column[row][s] =
                    std::max(
                        horizontal_gap_column[row][s],
                        best_cell_score);
            }
        }
    }

    // Collect final alignment scores.

    for (size_t s = 0; s < count; ++s) {
        result[s] = score_column[N][s];
    }

    return result;
}
