# Quantum Sudoku Solver with Grover's Search

An educational C++ project combining a classical 4×4 Sudoku solver with a small state-vector simulation of Grover's search. It demonstrates how Sudoku constraints can mark valid assignments and how Grover iterations change the probability of measuring one.

## Features

- Accepts a 4×4 puzzle from the console; enter `0` for a blank cell.
- Checks clue values and detects conflicts in rows, columns, and 2×2 boxes.
- Uses classical backtracking to count solutions and print one completed board.
- Encodes each blank with two bits, representing values 1–4, in row-major order.
- Searches the candidate assignments with a simulated phase oracle and Grover diffuser.
- Samples 1,024 outcomes and reports observed and theoretical success rates.
- Supports 1–8 blanks in the Grover demonstration. The state space is `4^b`; eight blanks require 65,536 complex amplitudes. The classical solver can still handle puzzles with more blanks, but Grover simulation is skipped for them.
- Reports invalid clues, puzzles with no solution, and already completed boards clearly.

## Requirements

- Windows with MinGW g++ or another C++11-compatible compiler
- No external libraries

## Build and run on Windows PowerShell

From the repository root (`C:\Users\kotha\pro_quantam`):

```powershell
g++ -std=c++11 -O2 sudoku.cpp -o output\sudoku.exe
.\output\sudoku.exe
```

If you are already in the `output` folder:

```powershell
g++ -std=c++11 -O2 ..\sudoku.cpp -o sudoku.exe
.\sudoku.exe
```

## Entering a puzzle

Enter four integers for each row, separated by spaces. Use values 1–4 for clues and `0` for blanks. Example with four blanks in the first row:

```text
0 0 0 0
3 4 1 2
2 1 4 3
4 3 2 1
```

The program first checks and solves the puzzle classically. For puzzles with 1–8 blanks, it then lists valid encoded assignments and runs the Grover state-vector demonstration.

## How the state encoding works

Each blank is assigned two bits, with blank cells ordered from top to bottom and left to right. Each 2-bit value maps to a Sudoku value from 1 through 4. With three blanks, for example, there are `2^(2×3) = 64` candidate states. A state is marked when filling the blanks produces a complete, valid 4×4 Sudoku board.

The measurement sampler uses a fixed seed (`42`) so its sample output is reproducible. The observed measurement rate can differ slightly from the theoretical probability because the program samples a finite number of shots.

## Scope and limitations

This is a learning simulator, not a quantum hardware implementation. The oracle checks candidates with ordinary C++ Sudoku validation, and the diffuser operates directly on a classical vector of complex amplitudes. The program does not construct a reversible gate-by-gate quantum circuit or run on a quantum processor. It illustrates Grover amplitude amplification but does not demonstrate a practical speedup over classical Sudoku solving.

The backtracking solver and Grover simulator are separate methods in this program. The classical solver computes the puzzle's solution count; the Grover simulation searches the encoded candidate space and estimates the probability of measuring a valid assignment.

## Possible future work

- Add file-based puzzle input and support multiple puzzles per run.
- Create a reversible circuit oracle and compare its gate and qubit costs.
- Port the circuit to a quantum SDK simulator, then explore available cloud hardware.

## License

No license has been selected. Add a `LICENSE` file before inviting others to reuse or redistribute the project.
