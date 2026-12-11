#pragma once

#include "procedure/dataTypes/Matrix.h"
#include "procedure/dataTypes/RGB.h"

namespace procedure
{
void smoothMatrix(Matrix<RGB> &matrix, float smoothingFactor, int radius = 2, int passes = 3);
}
