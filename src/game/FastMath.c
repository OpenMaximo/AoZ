// FLAGS: -lang c++ -str readonly
#include "types.h"
#include "FastMath.h"

// TODO(header): foreign declarations
extern "C" void CdsAssert__FPciPc(char *pFile, int nLine, char *pExpr);
extern "C" void Vu0_Pt_In_MatrixBox(void);

extern "C" float sinf(float x);
extern "C" float cosf(float x);
extern "C" void sceGsResetPath(void);
extern "C" void sceDevVif0Reset(void);
extern "C" void sceDevVu0Reset(void);
extern "C" void sceDmaReset(int nFlag);
extern "C" char vu0_math_microcode_dma_packet[];
// original passes the 28-bit address as a 64-bit value; GsUtils.cpp declares the pointer form
extern "C" void DmaVu0Microcode__FP1b(unsigned long nAddr, bool bFlag);

struct tagVuMatrixBox { float m[5][4]; };

static float *gpConstants180;
static float *gpSineTable180;
static float *gpCosTable180;

// SKIP: 0x0012F190 InversMatrix__FPA4_A4_fPA4_A4_f
// note: hand-written VU0 asm in the original: no prologue, t0-t7 used freely, prot3w/vsqrt/vdiv/vwaitq sequence; a whole-asm copy does not count; the original bytes stay linked.

// FUNCTION: 0x0012F2E0 FastMath_PointInSingleMatrixBox__FPfP14tagVuMatrixBox
// asm glue: the sw consumes the hand-named t1; with the store in C (`qmfc2.i nRes` + `*pRes = nRes`) MWCC allocates v1 (2 words off) and has no register binding
bool FastMath_PointInSingleMatrixBox(float *pPoint, tagVuMatrixBox *pBox) {
    int nOut;
    int *pRes = &nOut;
    asm {
        lqc2 vf6, 0(pPoint)
        lqc2 vf1, 0x0(pBox)
        lqc2 vf2, 0x10(pBox)
        lqc2 vf3, 0x20(pBox)
        lqc2 vf4, 0x30(pBox)
        lqc2 vf5, 0x40(pBox)
        vcallms Vu0_Pt_In_MatrixBox
        qmfc2.i t1, vf31
        sw t1, 0(pRes)
    }
    return nOut != 0;
}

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

// SKIP: 0x0012FB40 FastMath_MatRotateX__FPA4_fPA4_ff
// note: hand-written VU0 asm in the original: trapping `add`/`addi` (never MWCC output), no prologue, gp tables read into t0-t2 and a VU0 matrix loop. A C body with asm blocks cannot reproduce it, and a whole-asm copy does not count; the original bytes stay linked.

// SKIP: 0x0012FC20 FastMath_MatRotateY__FPA4_fPA4_ff
// note: hand-written VU0 asm in the original: trapping `addi`/`add` (never MWCC output), no prologue, gp tables read into t0-t2; a whole-asm copy does not count; the original bytes stay linked.

// SKIP: 0x0012FD00 FastMath_MatRotateZ__FPA4_fPA4_ff
// note: hand-written VU0 asm in the original, same shape as FastMath_MatRotateX (`add`/`addi`, no prologue); a whole-asm copy does not count; the original bytes stay linked.

// FUNCTION: 0x0012FE20 FastMath_IntCos180__Fi
float FastMath_IntCos180(int nAngle) {
    return *(float *)((char *)gpCosTable180 + (nAngle << 2) + 720);
}

// FUNCTION: 0x0012FE40 FastMath_IntSin180__Fi
float FastMath_IntSin180(int nAngle) {
    return *(float *)((char *)gpSineTable180 + (nAngle << 2) + 720);
}

// SKIP: 0x0012FE60 FastMath_Cos180__Ff
// note: hand-written leaf asm in the original: trapping `add t0,t0,t1` (never MWCC output) and abs.s on f12 in place; plain C calls Fabs and spills ra. A whole-asm copy does not count; the original bytes stay linked.

// SKIP: 0x0012FEB0 FastMath_Sin180__Ff
// note: hand-written leaf asm in the original, as FastMath_Cos180 plus neg.s; a whole-asm copy does not count; the original bytes stay linked.

// FUNCTION: 0x0012FF00 FastMath_Setup__Fv
void FastMath_Setup(void) {
    float *pSin = (float *)0x70000000;
    int i;
    int j;
    gpSineTable180 = pSin;
    for (i = -180; i <= 180; i++) {
        *pSin++ = sinf(0.017453292f * (float)i);
    }
    gpCosTable180 = pSin;
    for (i = -180; i <= 180; i++) {
        *pSin++ = cosf(0.017453292f * (float)i);
    }
    *pSin = 180.0f;
    gpConstants180 = pSin;
    for (j = -180; j <= 180; j++) {
        float *pV = (float *)0x11004000;
        pV[j * 4] = gpSineTable180[j + 180];
        pV[j * 4 + 1] = gpCosTable180[j + 180];
    }
    sceGsResetPath();
    sceDevVif0Reset();
    sceDevVu0Reset();
    sceDmaReset(1);
    DmaVu0Microcode__FP1b((unsigned long)vu0_math_microcode_dma_packet & 0xFFFFFFF, true);
}
