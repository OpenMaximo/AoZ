#ifndef FASTMATH_H
#define FASTMATH_H

#include "types.h"

struct tagVuMatrixBox;

void FTOI4(float *pDst, float *pSrc);
float FastMath_Fabs(float f);
float FastMath_Sin180(float fAngle);
float FastMath_Cos180(float fAngle);
float FastMath_IntSin180(int nAngle);
float FastMath_IntCos180(int nAngle);
void FastMath_Vu0SinCos(float fAngle, float *pOut);
void FastMath_ComputeMatrix(float (*pMat)[4][4], float (*pA)[4], float (*pB)[4], float (*pC)[4], float (*pD)[4], float (*pE)[4], float (*pF)[4][4]);
void FastMath_ComputeMatrixLite(float (*pOut)[4][4], float (*pA)[4], float (*pB)[4], float (*pC)[4], float (*pD)[4][4]);
void FastMath_RotateMatrix(float (*pOut)[4][4], float (*pIn)[4][4], float (*pAxis)[4], float (*pMat)[4][4]);
void FastMath_MatRotateX(float (*pOut)[4], float (*pIn)[4], float fAngle);
void FastMath_MatRotateY(float (*pOut)[4], float (*pIn)[4], float fAngle);
void FastMath_MatRotateZ(float (*pOut)[4], float (*pIn)[4], float fAngle);
void InversMatrix(float (*pOut)[4][4], float (*pIn)[4][4]);
bool FastMath_PointInSingleMatrixBox(float *pPoint, tagVuMatrixBox *pBox);
void FastMath_PointInMatrixBox(tagVuMatrixBox *pBoxTable, int nBoxes, float *pPoint, int *piResultTable);

#endif
