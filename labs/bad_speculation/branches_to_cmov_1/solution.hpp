#include <vector>
#include <iostream>
#include <map>

constexpr int NumberOfGrids = 16;
constexpr int GridXDimension = 1024;
constexpr int GridYDimension = 1024;
constexpr int NumberOfSims = 10;

class Life {

public:
    using Grid = std::vector<std::vector<int>>;
private:    
    Grid current;
    Grid future;

public:

    void reset(const Grid& grid) {
        current = future = grid;
    }

    int getPopulationCount() {
        int populationCount = 0;
        for (auto& row: current)
            for (auto& item: row)
                populationCount += item;
        return populationCount;
    }

    void printCurrentGrid() {
        for (auto& row: current) {
            for (auto& item: row)
                item ? std::cout << "x " : std::cout << ". ";
            std::cout << "\n";
        }
        std::cout << "\n";
    }    

    // Simulate the next generation of life
    void simulateNext() {
        int M = current.size();
        int N = current[0].size();

        std::vector<int> zero(N, 0);

        for (int i = 0; i < M; ++i) {
            const auto& prev = (i > 0) ? current[i-1] : zero;
            const auto& curr = current[i];
            const auto& next = (i + 1 < M) ? current[i+1] : zero;

            auto& out = future[i];

            auto columnSum = [&](int j) {
                return prev[j] + curr[j] + next[j];
            };

            auto nextCell = [&](int j, int left, int right) {
                int neighbours = left + prev[j] + next[j] + right;
                return (neighbours | curr[j]) == 3;
            };

            // First column
            out[0] = nextCell(0, 0,
                             N > 1 ? columnSum(1) : 0);

            // Interior columns
            for (int j = 1; j < N - 1; ++j) {
                out[j] = nextCell(
                    j,
                    columnSum(j - 1),
                    columnSum(j + 1)
                );
            }

            // Last column
            if (N > 1) {
                out[N-1] = nextCell(
                    N - 1,
                    columnSum(N - 2),
                    0
                );
            }
        }

        std::swap(current, future);
    }
};

// Init random starting grid of the game
Life::Grid initRandom();
// Simulates N steps of the game for each starting grid 
// and return population count
std::vector<int> solution(const std::vector<Life::Grid>& grids);
