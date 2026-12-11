#pragma once

#include "procedure/dataTypes/Matrix.h"
#include "procedure/dataTypes/RGB.h"
#include <string>

namespace procedure
{
void printMatrix(const Matrix<RGB> &matrix);
bool exportPPM(const Matrix<RGB> &matrix, const std::string &filename);
bool exportPNG(const Matrix<RGB> &matrix, const std::string &pngFilename, bool keepPPM = false);
}
