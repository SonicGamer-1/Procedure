# Procedure

Procedure is a reusable C++17 library for working with RGB matrices. It
provides matrix and color types, seeded color generation, smoothing, and PPM
and PNG import/export.

## Requirements

- CMake 3.16 or newer
- A C++17-compatible compiler
- `ffmpeg` on `PATH` when using PNG import or export

## Build

```powershell
cmake -S . -B build -G "MinGW Makefiles"
cmake --build build --config Release
```

The CMake target is `Procedure::Procedure`. Add the project to another CMake
project and link that target:

```cmake
add_subdirectory(path/to/Procedure)
target_link_libraries(my_app PRIVATE Procedure::Procedure)
```

The library exports headers under the `procedure/` include prefix. For example:

```cpp
#include <procedure/dataTypes/Matrix.h>
#include <procedure/dataTypes/RGB.h>
#include <procedure/MatrixGenerator.h>

int main()
{
    procedure::Matrix<procedure::RGB> matrix(64, 64, procedure::RGB(128, 128, 128));
    int seed = 42;
    procedure::modifyMatrix(matrix, seed);
}
```

Public headers are in `include/procedure/`; implementations are in `src/`.
`src/main.cpp` remains a scaffold for a consumer application and is not part
of the library target.
