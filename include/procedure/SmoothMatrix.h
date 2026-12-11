#pragma once

#include "dataTypes/Matrix.h"
#include "dataTypes/RGB.h"

void smoothMatrix(Matrix<RGB> &matrix, float smoothingFactor, int radius = 2, int passes = 3);
