# Procedure

A C++ console program that generates a colorful 32 × 32 pixel matrix and saves
it as `output.png` and `output.ppm`. Pixel colors are adjusted using a
seed-based pseudo-random sequence, with channel values clamped to 20–220.

## Requirements

- CMake 3.16 or newer
- A C++17-compatible compiler
- `ffmpeg` available on `PATH` to create the PNG output

## Build and run

Configure and build with CMake:

```powershell
cmake -S . -B build -G "MinGW Makefiles"
cmake --build build --config Release
```

Run the generated `procedure.exe` from the build directory (or its `Release`
subdirectory when using a multi-configuration generator).

## Code layout

- `src/main.cpp` contains the program entry point.
- `src/matrixModifiers/` contains the matrix generation implementation.
- `src/MatrixPrinter.cpp` handles terminal output and image exports.
- `include/dataTypes/` defines the RGB color and matrix types.
- `include/procedure/` declares generation and output interfaces.

## Use

The program writes the matrix images to the current working directory, then
prompts for a new seed. Enter an integer to update the existing matrix or `-1`
to exit.
