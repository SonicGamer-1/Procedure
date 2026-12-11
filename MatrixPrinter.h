#pragma once

#include "Matrix.h"
#include "RGB.h"
#include <string>

void printMatrix(const Matrix<RGB> &matrix);
bool exportPPM(const Matrix<RGB> &matrix, const std::string &filename);
bool exportPNG(const Matrix<RGB> &matrix, const std::string &pngFilename, bool keepPPM = false);
