#pragma once

#include "procedure/dataTypes/Matrix.h"
#include "procedure/dataTypes/RGB.h"
#include <string>

namespace procedure
{
bool importPPM(Matrix<RGB> &matrix, const std::string &ppmFilename);
bool importPNG(Matrix<RGB> &matrix, const std::string &pngFilename, bool keepPPM = false);
}
