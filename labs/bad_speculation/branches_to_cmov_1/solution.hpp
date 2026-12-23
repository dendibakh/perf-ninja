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

public:

    void reset(const Grid& grid) {
        current = future = grid;
    }

    int getPopulationCount() {
        int populationCount = 0;
        for (const auto& row: current)
            for (auto& item: row)
                populationCount += item;
        return populationCount;
    }

    void printCurrentGrid() {
        for (const auto& row: current) {
            for (auto& item: row) // X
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
        auto checkBounds = [N, M](const auto x, const auto y) {
            return x >= 0 && x < M && y >= 0 && y < N;
        };
        // Loop through every cell
        for(int i = 0; i < M; i++) {
            for(int j = 0; j < N; j++) {
                int aliveNeighbours = 0;      
                bool notOnBounds = i > 0 && i < M-1 && j > 0 && j < N-1;
                if (notOnBounds) {
                    aliveNeighbours += current[i-1][j-1] + current[i-1][j] + current[i-1][j+1] + 
                                        current[i][j-1] + current[i][j] + current[i][j+1] + 
                                        current[i+1][j-1] + current[i+1][j] + current[i+1][j+1];
                }
                else {
                    // finding the number of neighbours that are alive                  
                    for(int p = -1; p <= 1; p++) {              // row-offet (-1,0,1)
                        for(int q = -1; q <= 1; q++) {          // col-offset (-1,0,1)
                            if (checkBounds(i+p, j+q)) 
                                aliveNeighbours += current[i + p][j + q];
                        }
                    }
                }

                aliveNeighbours -= current[i][j];
                // The cell needs to be subtracted from
                // its neighbours as it was counted before
                // aliveNeighbours -= current[i][j];
                const int isTwo = aliveNeighbours == 2;
                const int isThree = aliveNeighbours == 3;
                future[i][j] = isTwo * current[i][j] + isThree;
                // Implementing the Rules of Life:
                // switch(aliveNeighbours) {
                //     // 1. Cell is lonely and dies
                //     case 0:
                //     case 1:
                //         future[i][j] = 0;
                //         break;                   
                //     // 2. Remains the same
                //     case 2:
                //         future[i][j] = current[i][j];
                //         break;
                //     // 3. A new cell is born
                //     case 3:
                //         future[i][j] = 1;
                //         break;
                //     // 4. Cell dies due to over population
                //     default:
                //         future[i][j] = 0;
                // }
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
