#pragma once

#include "procedure/dataTypes/Matrix.h"
#include "procedure/dataTypes/RGB.h"

namespace procedure
{
void advanceSeed(int &seed);
void modifyMatrix(Matrix<RGB> &matrix, int &seed);
}
