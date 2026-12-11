#pragma once

#include "dataTypes/Matrix.h"
#include "dataTypes/RGB.h"
#include <string>

bool importPPM(Matrix<RGB> &matrix, const std::string &ppmFilename);
bool importPNG(Matrix<RGB> &matrix, const std::string &pngFilename, bool keepPPM = false);
