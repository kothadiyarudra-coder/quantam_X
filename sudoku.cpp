#include <array>
#include <iostream>
#include <vector>
#include <cmath>
#include <complex>
#include <random>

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

bool isMarkedCandidate(const Board &puzzle, unsigned int state)
{
    Board candidate = puzzle;

    // Two bits per blank: encoded 0..3 means Sudoku value 1..4.
    int firstValue = static_cast<int>(state & 0x3U) + 1;
    int secondValue = static_cast<int>((state >> 2) & 0x3U) + 1;

    candidate[0][2] = firstValue;
    candidate[0][3] = secondValue;

    if (!isValidBoard(candidate))
    {
        return false;
    }

    // A marked candidate must fill every cell.
    for (const auto &row : candidate)
    {
        for (int value : row)
        {
            if (value == EMPTY)
            {
                return false;
            }
        }
    }

    return true;
}

using Complex = std::complex<double>;
using State = std::array<Complex, 16>;

int countMarkedStates(const Board &puzzle)
{
    int count = 0;

    for (unsigned int state = 0; state < 16; ++state)
    {
        if (isMarkedCandidate(puzzle, state))
        {
            ++count;
        }
    }

    return count;
}

void applyOracle(State &amplitudes, const Board &puzzle)
{
    for (unsigned int state = 0; state < 16; ++state)
    {
        if (isMarkedCandidate(puzzle, state))
        {
            amplitudes[state] = -amplitudes[state];
        }
    }
}

void applyDiffuser(State &amplitudes)
{
    Complex mean = Complex(0.0, 0.0);

    for (const Complex &amplitude : amplitudes)
    {
        mean += amplitude;
    }

    mean /= 16.0;

    for (Complex &amplitude : amplitudes)
    {
        amplitude = 2.0 * mean - amplitude;
    }
}

void runGrover(const Board &puzzle)
{
    const int stateCount = 16;
    const int markedCount = countMarkedStates(puzzle);

    if (markedCount == 0)
    {
        std::cout << "No valid Sudoku assignments found.\n";
        return;
    }

    State amplitudes;
    const double initialAmplitude = 1.0 / std::sqrt(stateCount);
    amplitudes.fill(Complex(initialAmplitude, 0.0));

    const double pi = std::acos(-1.0);
    const int iterations = static_cast<int>(
        std::floor((pi / 4.0) * std::sqrt(
                                    static_cast<double>(stateCount) / markedCount)));

    for (int i = 0; i < iterations; ++i)
    {
        applyOracle(amplitudes, puzzle);
        applyDiffuser(amplitudes);
    }

    std::cout << "Grover iterations: " << iterations << "\n";

    for (int state = 0; state < stateCount; ++state)
    {
        const double probability = std::norm(amplitudes[state]);

        if (probability > 0.0001)
        {
            std::cout << "State " << state
                      << ", probability " << probability << "\n";
        }
    }

    const int shots = 1024;
    std::array<double, 16> probabilities{};
    std::array<int, 16> counts{};

    for (int state = 0; state < stateCount; ++state)
    {
        probabilities[state] = std::norm(amplitudes[state]);
    }

    std::mt19937 generator(42);
    std::discrete_distribution<int> measurement(
        probabilities.begin(), probabilities.end());

    int validShots = 0;

    for (int shot = 0; shot < shots; ++shot)
    {
        const int result = measurement(generator);
        ++counts[result];

        if (isMarkedCandidate(puzzle, result))
        {
            ++validShots;
        }
    }

    std::cout << "Measurement results (" << shots << " shots):\n";

    for (int state = 0; state < stateCount; ++state)
    {
        if (counts[state] > 0)
        {
            std::cout << "State " << state << ": "
                      << counts[state] << " shots";

            if (isMarkedCandidate(puzzle, state))
            {
                std::cout << " (valid Sudoku solution)";
            }

            std::cout << "\n";
        }
    }

    const double theta = std::asin(
        std::sqrt(static_cast<double>(markedCount) / stateCount));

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

int main()
{
    Board puzzle = {{{{1, 2, 0, 0}},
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
    std::cout << "Valid candidate states:\n";

    for (unsigned int state = 0; state < 16; ++state)
    {
        if (isMarkedCandidate(puzzle, state))
        {
            int firstValue = static_cast<int>(state & 0x3U) + 1;
            int secondValue = static_cast<int>((state >> 2) & 0x3U) + 1;

            std::cout << "state " << state
                      << " -> blanks are "
                      << firstValue << ", " << secondValue << "\n";
        }
    }

    runGrover(puzzle);
    return 0;
}