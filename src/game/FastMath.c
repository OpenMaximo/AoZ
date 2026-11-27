// FLAGS: -lang c++ -str readonly
#include "types.h"
#include "FastMath.h"

// TODO(header): foreign declarations
extern "C" void CdsAssert__FPciPc(char *pFile, int nLine, char *pExpr);
extern "C" void Vu0_Pt_In_MatrixBox(void);

struct tagVuMatrixBox { float m[5][4]; };

// DRAFT: 0x0012F320 FastMath_PointInMatrixBox__FP14tagVuMatrixBoxiPfPi
// note: 18 words: original keeps i<<2 live in a0 (sll in bnez delay slot), stores via s0+a0 formed before vcallms, nRes in t1; tried index forms, split asm blocks, decl order, off/pOut locals, off as for-header var, off reuse as pointer
void FastMath_PointInMatrixBox(tagVuMatrixBox *pBoxTable, int nBoxes, float *pPoint, int *piResultTable) {
    int nRes;
    int i;
    if (pBoxTable == 0) CdsAssert__FPciPc("FastMath.c", 0x70E, "pBoxTable");
    if (piResultTable == 0) CdsAssert__FPciPc("FastMath.c", 0x70F, "piResultTable");
    asm { lqc2 vf6, 0(pPoint) }
    for (i = 0; i < nBoxes; i++) {
        int off = i << 2;
        tagVuMatrixBox *pBox = (tagVuMatrixBox *)((char *)pBoxTable + ((off + i) << 4));
        asm {
            lqc2 vf1, 0x0(pBox)
            lqc2 vf2, 0x10(pBox)
            lqc2 vf3, 0x20(pBox)
            lqc2 vf4, 0x30(pBox)
            lqc2 vf5, 0x40(pBox)
            vcallms Vu0_Pt_In_MatrixBox
            qmfc2.i nRes, vf31
        }
        *(int *)((char *)piResultTable + off) = nRes;
    }
}
