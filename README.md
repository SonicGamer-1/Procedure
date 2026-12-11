# Procedure

A small C++ console program that generates and displays a colorful 256 × 256
pixel matrix. Each pixel starts as medium gray, then its red, green, and blue
channels are independently adjusted using a seed-based pseudo-random sequence.
Channel values are clamped to the range 20–220.

## Requirements

- A C++17-compatible compiler
- A terminal that supports 24-bit ANSI background colors

## Build and run

With `g++`:

```sh
g++ -std=c++17 -O2 -o procedure main.cpp MatrixGenerator.cpp MatrixPrinter.cpp
./procedure
```

On Windows, run `procedure.exe` after compiling:

```powershell
g++ -std=c++17 -O2 -o procedure.exe main.cpp MatrixGenerator.cpp MatrixPrinter.cpp
.\procedure.exe
```

## Code layout

- `main.cpp` contains the interactive program loop.
- `RGB.h` defines the RGB color type and channel clamping.
- `Matrix.h` provides the reusable matrix template.
- `MatrixGenerator.h` and `MatrixGenerator.cpp` implement seed handling and
  matrix color changes.
- `MatrixPrinter.h` and `MatrixPrinter.cpp` render the matrix with ANSI colors.

## Use

The program displays the matrix and its current seed, then prompts for a new
seed. Enter an integer to update the seed and modify the existing matrix again.
Enter `-1` to exit. Each update is applied to the current colors rather than
resetting the matrix to gray.
