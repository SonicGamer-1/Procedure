#pragma once

#include "dataTypes/Matrix.h"
#include "dataTypes/RGB.h"
#include <string>

void printMatrix(const Matrix<RGB> &matrix);
bool exportPPM(const Matrix<RGB> &matrix, const std::string &filename);
bool exportPNG(const Matrix<RGB> &matrix, const std::string &pngFilename, bool keepPPM = false);
