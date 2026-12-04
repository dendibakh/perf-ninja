#include <vector>
#include <iostream>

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
    std::vector<int> lookUpTable = {0, 0, 0, 1, 0, 0, 0, 0, 0, 0};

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
        //printCurrentGrid();
        int M = current.size();
        int N = current[0].size();
        
        auto countSlow = [&] (int i, int j) {
            int aliveNeighbours = 0;
            for(int p = -1; p <= 1; p++) {              // row-offet (-1,0,1)
                for(int q = -1; q <= 1; q++) {          // col-offset (-1,0,1)
                    if((i + p < 0) ||                   // if row offset less than UPPER boundary
                       (i + p > M - 1) ||               // if row offset more than LOWER boundary
                       (j + q < 0) ||                   // if column offset less than LEFT boundary
                       (j + q > N - 1))                 // if column offset more than RIGHT boundary
                        continue;
                    aliveNeighbours += current[i + p][j + q];
                }
            }
            aliveNeighbours -= current[i][j];
            // Implementing the Rules of Life:
            int cell = current[i][j];
            cell = aliveNeighbours != 2 ? 0 : cell;
            cell = aliveNeighbours == 3 ? 1 : cell;
            future[i][j] = cell;
        };

        for (int i = 0; i < M; i++) {
            countSlow(i, 0);
            countSlow(i, N - 1);
        }
        for (int j = 1; j < N - 1; j++) {
            countSlow(0, j);
            countSlow(M - 1, j);
        }
        // Loop through every cell
        for(int i = 1; i < M - 1; i++) {
            for(int j = 1; j < N - 1; j++) {
                // // finding the number of neighbours that are alive   
                int aliveNeighbours = current[i - 1][j - 1] + current[i - 1][j]
                                    + current[i - 1][j + 1] + current[i][j - 1]
                                    + current[i][j + 1] + current[i + 1][j - 1]
                                    + current[i + 1][j] + current[i + 1][j + 1];

                // Implementing the Rules of Life:
                int cell = current[i][j];
                cell = aliveNeighbours != 2 ? 0 : cell;
                cell = aliveNeighbours == 3 ? 1 : cell;
                future[i][j] = cell;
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

/*
-----------------------------------------------------
Benchmark           Time             CPU   Iterations
-----------------------------------------------------
bench1            226 ms          217 ms           13
*/