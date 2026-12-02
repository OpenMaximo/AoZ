#ifndef FASTMATH_H
#define FASTMATH_H

#include "types.h"

struct tagVuMatrixBox;

float FastMath_Fabs(float f);
float FastMath_Sin180(float fAngle);
void InversMatrix(float (*pOut)[4][4], float (*pIn)[4][4]);
void FastMath_PointInMatrixBox(tagVuMatrixBox *pBoxTable, int nBoxes, float *pPoint, int *piResultTable);

#endif
