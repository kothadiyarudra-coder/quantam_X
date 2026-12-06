# Quantum Sudoku Solver with Grover's Search

An educational C++ project that combines a classical 4×4 Sudoku solver with a small state-vector simulation of Grover's search. It demonstrates how Sudoku constraints can be represented as a search oracle and how Grover iterations change the probability of measuring a valid assignment.

## What it does

- Represents a 4×4 Sudoku board with 2×2 subgrids. Use `0` for an empty cell; clues must be in the range 1–4.
- Checks that given clues do not conflict in a row, column, or 2×2 subgrid.
- Uses classical backtracking to find and print Sudoku solutions.
- Encodes each blank cell using two bits, giving four possible values (1–4) per blank.
- Marks complete, valid Sudoku assignments with a phase oracle, then applies Grover's diffuser to a simulated state vector.
- Samples 1,024 measurement outcomes and reports the observed and theoretical success rates.
- Supports 1–8 blanks in the Grover simulation. The state space is `4^b`, where `b` is the number of blanks; eight blanks require 65,536 state amplitudes.

The current program has two example puzzles hard-coded in `main()`. Edit those board initializers in `sudoku.cpp` to try other puzzles.

## Requirements

- Windows with MinGW g++ (or another compiler that supports C++11)
- No external libraries are required

## Build and run on Windows PowerShell

From the repository root (`C:\Users\kotha\pro_quantam`), compile the program:

```powershell
g++ -std=c++11 -O2 sudoku.cpp -o output\sudoku.exe
```

Then run it:

```powershell
.\output\sudoku.exe
```

If you are already in the `output` folder, compile and run with:

```powershell
g++ -std=c++11 -O2 ..\sudoku.cpp -o sudoku.exe
.\sudoku.exe
```

## Understanding the state encoding

Each blank receives two bits, interpreted as a value from 1 to 4. Blanks are assigned in row-major order (top to bottom, then left to right). For example, with three blanks, the state index has six bits and there are `2^6 = 64` candidate states. A valid complete Sudoku assignment is a marked state.

The printed state index and its decoded blank values identify a candidate solution. Measurement counts vary if the random-number generator seed in `runGrover` is changed; the current fixed seed makes the sample output reproducible.

## Important scope and limitations

This is a learning simulator, not a quantum hardware implementation. Its oracle checks candidate states using ordinary C++ Sudoku validation, and its diffuser operates directly on a classical vector of complex amplitudes. It does not build a reversible gate-by-gate quantum circuit or run on a quantum processor. The simulation is useful for understanding Grover's amplitude amplification, but it does not demonstrate a practical speedup over a classical Sudoku solver.

The classical solver and Grover demonstration are separate approaches in this program: the backtracking solver finds solutions directly, while the Grover simulation explores the encoded candidate space and estimates the probability of measuring a valid candidate.

## Possible next improvements

- Read a puzzle from user input or a file instead of editing `main()`.
- Add explicit handling for puzzles with no solution and puzzles with multiple solutions.
- Print clearer input errors and validate each example consistently.
- Add a gate-by-gate reversible oracle and compare its resource cost with classical search.
- Explore a quantum SDK simulator or cloud hardware after validating the circuit design.

## License

No license has been selected yet. Add a `LICENSE` file before inviting others to reuse or redistribute this project.
