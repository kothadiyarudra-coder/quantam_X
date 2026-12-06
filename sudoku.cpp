#include <array>
#include <iostream>
#include <vector>
#include <cmath>
#include <complex>
#include <random>
#include <utility>
#include<cstddef>

const int SIZE = 4;
const int EMPTY = 0;

using Board = std::array<std::array<int, SIZE>, SIZE>;

bool isValidBoard(const Board &board)
{
    // Check values are 0 through 4.
    for (int row = 0; row < SIZE; ++row)
    {
        for (int col = 0; col < SIZE; ++col)
        {
            if (board[row][col] < 0 || board[row][col] > SIZE)
            {
                return false;
            }
        }
    }

    // Check rows and columns.
    for (int i = 0; i < SIZE; ++i)
    {
        bool rowSeen[SIZE + 1] = {};
        bool colSeen[SIZE + 1] = {};

        for (int j = 0; j < SIZE; ++j)
        {
            int rowValue = board[i][j];
            int colValue = board[j][i];

            if (rowValue != EMPTY && rowSeen[rowValue])
                return false;
            if (colValue != EMPTY && colSeen[colValue])
                return false;

            if (rowValue != EMPTY)
                rowSeen[rowValue] = true;
            if (colValue != EMPTY)
                colSeen[colValue] = true;
        }
    }

    // Check each 2x2 box.
    for (int boxRow = 0; boxRow < SIZE; boxRow += 2)
    {
        for (int boxCol = 0; boxCol < SIZE; boxCol += 2)
        {
            bool seen[SIZE + 1] = {};

            for (int row = boxRow; row < boxRow + 2; ++row)
            {
                for (int col = boxCol; col < boxCol + 2; ++col)
                {
                    int value = board[row][col];
                    if (value != EMPTY && seen[value])
                        return false;
                    if (value != EMPTY)
                        seen[value] = true;
                }
            }
        }
    }

    return true;
}

std::vector<std::pair<int, int>> findBlankCells(const Board& puzzle) {
    std::vector<std::pair<int, int>> blanks;

    for (int row = 0; row < SIZE; ++row) {
        for (int col = 0; col < SIZE; ++col) {
            if (puzzle[row][col] == EMPTY) {
                blanks.push_back({row, col});
            }
        }
    }

    return blanks;
}

bool isMarkedCandidate(const Board& puzzle, unsigned int state) {
    const std::vector<std::pair<int, int>> blanks = findBlankCells(puzzle);

    if (blanks.empty() || blanks.size() > 8) {
        return false;
    }

    Board candidate = puzzle;

    for (std::size_t i = 0; i < blanks.size(); ++i) {
        const int value =
            static_cast<int>((state >> (2 * i)) & 0x3U) + 1;
        const int row = blanks[i].first;
        const int col = blanks[i].second;

        candidate[row][col] = value;
    }

    if (!isValidBoard(candidate)) {
        return false;
    }

    for (const auto& row : candidate) {
        for (int value : row) {
            if (value == EMPTY) {
                return false;
            }
        }
    }

    return true;
}

using Complex = std::complex<double>;
using State = std::vector<Complex>;

std::size_t getStateCount(std::size_t blankCount) {
    return std::size_t{1} << (2 * blankCount);
}

int countMarkedStates(const Board& puzzle) {
    const std::size_t blankCount = findBlankCells(puzzle).size();

    if (blankCount == 0 || blankCount > 8) {
        return 0;
    }

    const std::size_t stateCount = getStateCount(blankCount);
    int count = 0;

    for (std::size_t state = 0; state < stateCount; ++state) {
        if (isMarkedCandidate(puzzle, static_cast<unsigned int>(state))) {
            ++count;
        }
    }

    return count;
}

void applyOracle(State& amplitudes, const Board& puzzle) {
    for (std::size_t state = 0; state < amplitudes.size(); ++state) {
        if (isMarkedCandidate(puzzle, static_cast<unsigned int>(state))) {
            amplitudes[state] = -amplitudes[state];
        }
    }
}

void applyDiffuser(State& amplitudes) {
    Complex mean(0.0, 0.0);

    for (const Complex& amplitude : amplitudes) {
        mean += amplitude;
    }

    mean /= static_cast<double>(amplitudes.size());

    for (Complex& amplitude : amplitudes) {
        amplitude = 2.0 * mean - amplitude;
    }
}

void runGrover(const Board& puzzle) {
    const std::size_t blankCount = findBlankCells(puzzle).size();

    if (blankCount == 0 || blankCount > 8) {
        std::cout << "Grover demo supports 1 to 8 blanks.\n";
        return;
    }

    const std::size_t stateCount = getStateCount(blankCount);
    const int markedCount = countMarkedStates(puzzle);

    if (markedCount == 0) {
        std::cout << "No valid Sudoku assignments found.\n";
        return;
    }

    State amplitudes(stateCount, Complex(1.0 / std::sqrt(
        static_cast<double>(stateCount)), 0.0));

    const double pi = std::acos(-1.0);
    const int iterations = static_cast<int>(std::floor(
        (pi / 4.0) * std::sqrt(
            static_cast<double>(stateCount) / markedCount)));

    for (int i = 0; i < iterations; ++i) {
        applyOracle(amplitudes, puzzle);
        applyDiffuser(amplitudes);
    }

    std::cout << "Search states: " << stateCount << "\n";
    std::cout << "Grover iterations: " << iterations << "\n";

    const int shots = 1024;
    std::vector<double> probabilities(stateCount);
    std::vector<int> counts(stateCount, 0);

    for (std::size_t state = 0; state < stateCount; ++state) {
        probabilities[state] = std::norm(amplitudes[state]);
    }

    std::mt19937 generator(42);
    std::discrete_distribution<std::size_t> measurement(
        probabilities.begin(), probabilities.end());

    int validShots = 0;

    for (int shot = 0; shot < shots; ++shot) {
        const std::size_t result = measurement(generator);
        ++counts[result];

        if (isMarkedCandidate(puzzle, static_cast<unsigned int>(result))) {
            ++validShots;
        }
    }

    std::cout << "Measurement results (" << shots << " shots):\n";

    for (std::size_t state = 0; state < stateCount; ++state) {
        if (counts[state] > 0) {
            std::cout << "State " << state << ": " << counts[state]
                      << " shots";

            if (isMarkedCandidate(puzzle, static_cast<unsigned int>(state))) {
                std::cout << " (valid Sudoku solution)";
            }

            std::cout << "\n";
        }
    }

    const double theta = std::asin(std::sqrt(
        static_cast<double>(markedCount) / stateCount));

    const double theoreticalRate = std::pow(
        std::sin((2 * iterations + 1) * theta), 2);

    const double observedRate =
        static_cast<double>(validShots) / shots;

    std::cout << "Valid measurements: " << validShots
              << " / " << shots << "\n";
    std::cout << "Observed success rate: " << observedRate << "\n";
    std::cout << "Theoretical success rate: " << theoreticalRate << "\n";
}

void solve(Board &board, std::vector<Board> &solutions)
{
    for (int row = 0; row < SIZE; ++row)
    {
        for (int col = 0; col < SIZE; ++col)
        {
            if (board[row][col] == EMPTY)
            {
                for (int value = 1; value <= SIZE; ++value)
                {
                    board[row][col] = value;

                    if (isValidBoard(board))
                    {
                        solve(board, solutions);
                    }

                    board[row][col] = EMPTY;
                }
                return;
            }
        }
    }

    solutions.push_back(board);
}

void printValidCandidateStates(const Board& puzzle) {
    const auto blanks = findBlankCells(puzzle);

    if (blanks.empty() || blanks.size() > 8) {
        std::cout << "Candidate listing supports 1 to 8 blanks.\n";
        return;
    }

    const std::size_t stateCount = getStateCount(blanks.size());
    bool found = false;

    std::cout << "Valid candidate states:\n";

    for (std::size_t state = 0; state < stateCount; ++state) {
        if (!isMarkedCandidate(puzzle, static_cast<unsigned int>(state))) {
            continue;
        }

        found = true;
        std::cout << "state " << state << " -> blanks are ";

        for (std::size_t i = 0; i < blanks.size(); ++i) {
            const int value =
                static_cast<int>((state >> (2 * i)) & 0x3U) + 1;

            std::cout << value;
            if (i + 1 < blanks.size()) {
                std::cout << ", ";
            }
        }

        std::cout << "\n";
    }

    if (!found) {
        std::cout << "No valid candidate states found.\n";
    }
}

int main()
{
    Board puzzle = {{{{1, 0, 0, 0}},
                     {{3, 4, 1, 2}},
                     {{2, 1, 4, 3}},
                     {{4, 3, 2, 1}}}};

    std::vector<Board> solutions;

    if (isValidBoard(puzzle))
    {
        solve(puzzle, solutions);
    }

    std::cout << "Valid starting puzzle: "
              << (isValidBoard(puzzle) ? "yes" : "no") << "\n";
    std::cout << "Number of solutions: " << solutions.size() << "\n";

    for (const Board &solution : solutions)
    {
        for (const auto &row : solution)
        {
            for (int value : row)
            {
                std::cout << value << " ";
            }
            std::cout << "\n";
        }
    }
    printValidCandidateStates(puzzle);

    runGrover(puzzle);

    std::cout << "case 2:"<< "\n";
    Board secondPuzzle = {{
    {{1, 2, 3, 4}},
    {{3, 4, 1, 2}},
    {{2, 1, 4, 3}},
    {{0, 0, 2, 1}}
}};
    std::vector<Board> solutions2;

    if (isValidBoard(secondPuzzle))
    {
        solve(secondPuzzle, solutions2);
    }

    std::cout << "Valid starting puzzle: "
              << (isValidBoard(secondPuzzle) ? "yes" : "no") << "\n";
    std::cout << "Number of solutions: " << solutions2.size() << "\n";

    for (const Board &solution : solutions2)
    {
        for (const auto &row : solution)
        {
            for (int value : row)
            {
                std::cout << value << " ";
            }
            std::cout << "\n";
        }
    }
    printValidCandidateStates(secondPuzzle);

runGrover(secondPuzzle);
    return 0;
}