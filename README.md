# Procedure

Procedure is a small C++17 library for storing, generating, smoothing, and
reading or writing two-dimensional RGB image data. Its core is a generic,
contiguous `Matrix<T>` container and a three-byte `RGB` pixel type.

Procedure does **not** depend on SDL or any other graphics or rendering
library. It can be used as a lightweight data-processing library without a
window, renderer, or graphics context.

## Main features

- Contiguous row-major `Matrix<T>` storage and direct raw-data access.
- A tightly packed, three-byte `RGB` type.
- Reproducible, seed-based RGB matrix generation.
- Configurable inverse-distance-squared smoothing.
- Binary PPM (P6) import/export and optional PNG conversion through FFmpeg.
- CMake target, installation rules, and a dependency-free test executable.

## Requirements

- CMake 3.16 or newer.
- A C++17-compatible compiler.
- FFmpeg on `PATH` only when PNG import or export is used.

The core library, Matrix/RGB types, PPM handling, and tests require no graphics
libraries or third-party packages.

## Installation

Build and install Procedure with CMake:

```sh
cmake -S . -B build -DCMAKE_INSTALL_PREFIX=/path/to/install
cmake --build build --config Release
cmake --install build
```

On Windows, use a CMake generator and compiler installed on the machine, for
example Visual Studio or MinGW. The same configure/build/install commands work
with either toolchain.

## Building from source

From the repository root, configure and build:

```sh
cmake -S . -B build -DBUILD_TESTING=ON
cmake --build build --config Release
```

CTest tests are enabled by default through `BUILD_TESTING`. Set
`-DBUILD_TESTING=OFF` to omit the test executable. Set
`-DPROCEDURE_ENABLE_WARNINGS=OFF` to disable the library's compiler warning
options.

## CMake integration

To build Procedure as part of another source tree:

```cmake
add_subdirectory(path/to/Procedure)
target_link_libraries(my_app PRIVATE Procedure::Procedure)
```

For an installed copy:

```cmake
find_package(Procedure CONFIG REQUIRED)
target_link_libraries(my_app PRIVATE Procedure::Procedure)
```

`Procedure::Procedure` propagates the public include directory and C++17
requirement. PNG conversion remains optional; FFmpeg is a runtime executable
requirement, not a CMake or link-time dependency.

For convenience, `<procedure.h>` includes all public Procedure headers.
Individual headers remain available, and
`<procedure/MatrixPrinter.h>` forwards to the renamed
`<procedure/MatrixExporter.h>` for source compatibility.

## Quick start

This example uses only core and PPM functionality:

```cpp
#include <procedure.h>

int main()
{
    procedure::Matrix<procedure::RGB> image(
        64, 64, procedure::RGB{128, 128, 128});

    int seed = 42;
    procedure::modifyMatrix(image, seed);
    procedure::smoothMatrix(image, 0.35f, 2, 3);

    return procedure::exportPPM(image, "output.ppm") ? 0 : 1;
}
```

Compile and link the program against `Procedure::Procedure`.

## Matrix API

`Matrix<T>` is constructed with `(rowCount, columnCount, initialValue)`.
`initialValue` defaults to `T()`. Rows and columns may be zero; storage then
contains zero elements. The public `rows`, `cols`, and `data` members, along
with `matrix(row, column)` indexing, remain available for compatibility.

The matrix stores elements contiguously in row-major order. Its accessors are:

- `width()` — number of columns.
- `height()` — number of rows.
- `stride()` — number of elements between the starts of consecutive rows;
  for this tightly packed matrix it equals `width()`.
- `dataPtr()` — mutable `T*` or const `const T*` to the first element.

For example:

```cpp
procedure::Matrix<procedure::RGB> image(10, 20);
procedure::RGB *pixels = image.dataPtr();
pixels[image.stride() * 3 + 4] = procedure::RGB{255, 0, 0};

const procedure::Matrix<procedure::RGB> &readOnlyImage = image;
const procedure::RGB *readOnlyPixels = readOnlyImage.dataPtr();
```

Raw access avoids copying the matrix data. A zero-element matrix has no
elements to access; do not dereference its returned pointer. The stride is in
elements, not bytes.

`RGB` occupies exactly three bytes in `r`, `g`, `b` order, so its matrix data
can represent tightly packed RGB24 pixels. When interoperating with an
external graphics or image API, verify its channel order, pixel format,
required row pitch/alignment, and ownership rules. Some APIs use BGR, RGBA, or
padded rows and will need conversion. Procedure itself does not include or
depend on those APIs.

## RGB API

`RGB` exposes three `std::uint8_t` channels (`r`, `g`, `b`) and a default
constructor that initializes them to zero. `addClamped(dr, dg, db, minVal,
maxVal)` applies signed channel changes and clamps each result. Bounds must
satisfy `0 <= minVal <= maxVal <= 255`; invalid bounds throw
`std::invalid_argument`.

## Matrix generation

`modifyMatrix(Matrix<RGB>&, int& seed)` applies deterministic, independently
distributed signed channel changes with magnitudes from 1 through 50, then
clamps channels to 20–220. It uses a local `std::mt19937` engine, so it does
not modify global random-number state. The supplied seed is advanced once per
call. Identical matrix contents and starting seeds produce identical output
with the same standard-library implementation.

`advanceSeed(int&)` is also available to advance a seed explicitly.

## Smoothing

`smoothMatrix(matrix, smoothingFactor, radius, passes)` updates an RGB matrix
in place. Each pixel blends its original channel values with neighboring
pixels weighted by the inverse square of their distance. Neighborhoods are
clipped at image edges; the center pixel is excluded from the neighbor
average.

The smoothing factor is clamped to `[0, 1]`; non-finite factors throw
`std::invalid_argument`. A non-positive radius or pass count, an empty matrix,
or a factor of zero leaves the matrix unchanged. Each pass reads from a
snapshot of the preceding pass.

## Image importing and exporting

- `importPPM` and `exportPPM` support binary RGB PPM (P6). PPM import accepts
  channel maximum values from 1 through 65535, scales samples to 0–255, and
  decodes two-byte big-endian samples when the maximum is above 255. Malformed
  headers, invalid dimensions, samples above the declared maximum, and
  truncated payloads fail without replacing the destination matrix.
- `importPNG` and `exportPNG` use the `ffmpeg` executable. Conversion is
  optional and does not add a link-time library dependency. These functions
  return `false` when a file cannot be accessed or conversion fails.
- Both PNG functions accept `keepPPM`; when true, the intermediate PPM is
  retained in a uniquely created directory under the system temporary
  directory. Otherwise, temporary data is removed after conversion, including
  on failure.
- `printMatrix` writes a colored ANSI terminal representation to standard
  output.

## Dependencies

Procedure has no mandatory third-party dependencies. CMake and a C++17
compiler are needed to build it. FFmpeg is needed only for PNG conversion.
There is no SDL, rendering, or graphics-library dependency.

## Examples

The source tree contains a small application scaffold in `src/main.cpp`; it
is not part of the library target. The quick-start example above can be used
as a minimal application. PNG conversion can be used in place of PPM export
when FFmpeg is installed:

```cpp
if (!procedure::exportPNG(image, "output.png"))
{
    return 1;
}
```

## Testing

The project provides a lightweight CTest executable with no test-framework
dependency. It covers Matrix construction and raw access, RGB clamping,
generation reproducibility, smoothing edge cases, and PPM import/export and
invalid inputs. PNG round-trip tests are included when CMake finds FFmpeg.
Tests can be disabled with `-DBUILD_TESTING=OFF`.

## License

Procedure is licensed under the MIT License.
See [LICENSE](LICENSE) for details.
