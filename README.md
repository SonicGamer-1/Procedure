# Procedure

Procedure is a reusable C++17 library for creating and processing RGB matrices.
It provides matrix and color types, seeded color generation, smoothing, and
PPM/PNG import and export.

## Features

- Generic row-and-column `Matrix<T>` storage and an 8-bit `RGB` color type.
- Seed-based color changes, clamped to channel values 20–220.
- Configurable neighborhood smoothing.
- Binary PPM (P6) and PNG image import/export.

## Requirements

- CMake 3.16 or newer
- A C++17-compatible compiler
- `ffmpeg` on `PATH` when using PNG import or export

## Build

For MSYS2/MinGW on Windows:

```powershell
cmake -S . -B build -G "MinGW Makefiles"
cmake --build build --config Release
```

For other toolchains, omit `-G "MinGW Makefiles"` or replace it with a
generator supported by your compiler. This project builds a library, not a
standalone executable.

## Use from another CMake project

Add Procedure as a subdirectory and link its exported target:

```cmake
add_subdirectory(path/to/Procedure)
target_link_libraries(my_app PRIVATE Procedure::Procedure)
```

The target propagates the public include directory and C++17 requirement. For
example:

```cpp
#include <procedure/MatrixGenerator.h>
#include <procedure/MatrixPrinter.h>
#include <procedure/SmoothMatrix.h>
#include <procedure/dataTypes/Matrix.h>
#include <procedure/dataTypes/RGB.h>

int main()
{
    procedure::Matrix<procedure::RGB> matrix(
        64, 64, procedure::RGB(128, 128, 128));

    int seed = 42;
    procedure::modifyMatrix(matrix, seed);
    procedure::smoothMatrix(matrix, 0.5f);

    if (!procedure::exportPPM(matrix, "output.ppm"))
        return 1;
    if (!procedure::exportPNG(matrix, "output.png"))
        return 1;

    return 0;
}
```

## Public API

- `procedure/dataTypes/Matrix.h` — generic matrix container.
- `procedure/dataTypes/RGB.h` — RGB value type and clamped channel updates.
- `procedure/MatrixGenerator.h` — seed advancement and matrix color generation.
- `procedure/SmoothMatrix.h` — configurable in-place smoothing.
- `procedure/MatrixPrinter.h` — terminal display and PPM/PNG export.
- `procedure/input/MatrixImporter.h` — PPM/PNG import.

PPM import supports binary RGB P6 files. PNG conversion uses `ffmpeg`; failed
imports and exports return `false`.

`src/main.cpp` is a scaffold for a consumer application and is not included in
the library target.
