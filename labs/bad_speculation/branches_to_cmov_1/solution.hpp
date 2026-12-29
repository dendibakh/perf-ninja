#include <iostream>
#include <vector>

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
  Life()
      : current(GridXDimension + 2, std::vector<int>(GridYDimension + 2, 0)),
        future(GridXDimension + 2, std::vector<int>(GridYDimension + 2, 0)) {}

  void reset(const Grid &grid) {
    for (size_t i = 0; i < grid.size(); ++i) {
      std::copy(grid[i].begin(), grid[i].end(), current[i + 1].begin() + 1);
    }
  }

  int getPopulationCount() {
    int populationCount = 0;
    for (auto &row : current)
      for (auto &item : row)
        populationCount += item;
    return populationCount;
  }

  void printCurrentGrid() {
    for (auto &row : current) {
      for (auto &item : row)
        item ? std::cout << "x " : std::cout << ". ";
      std::cout << "\n";
    }
    std::cout << "\n";
  }

  // Simulate the next generation of life
  void simulateNext() {
    // printCurrentGrid();
    int M = current.size();
    int N = current[0].size();

    // Loop through every cell
    for (int i = 1; i < M - 1; i++) {
      for (int j = 1; j < N - 1; j++) {
        int aliveNeighbours = 0;
        // finding the number of neighbours that are alive
        for (int p = -1; p <= 1; p++) {   // row-offet (-1,0,1)
          for (int q = -1; q <= 1; q++) { // col-offset (-1,0,1)
            aliveNeighbours += current[i + p][j + q];
          }
        }
        // The cell needs to be subtracted from
        // its neighbours as it was counted before
        aliveNeighbours -= current[i][j];

        // Implementing the Rules of Life:
        future[i][j] =
            (aliveNeighbours == 3) | ((aliveNeighbours == 2) & current[i][j]);
      }
    }
    std::swap(current, future);
  }
};

// Init random starting grid of the game
Life::Grid initRandom();
// Simulates N steps of the game for each starting grid
// and return population count
std::vector<int> solution(const std::vector<Life::Grid> &grids);
