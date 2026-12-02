// FLAGS: -lang c++ -str readonly
#include "types.h"
#include "FastMath.h"

// TODO(header): foreign declarations
extern "C" void CdsAssert__FPciPc(char *pFile, int nLine, char *pExpr);
extern "C" void Vu0_Pt_In_MatrixBox(void);

struct tagVuMatrixBox { float m[5][4]; };

// FUNCTION: 0x0012F2E0 FastMath_PointInSingleMatrixBox__FPfP14tagVuMatrixBox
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

static float *gpConstants180;
static float *gpSineTable180;
static float *gpCosTable180;

// FUNCTION: 0x0012FB40 FastMath_MatRotateX__FPA4_fPA4_ff
asm void FastMath_MatRotateX(float (*pOut)[4], float (*pIn)[4], float fAngle) {
    vsub.xyzw vf5, vf5, vf5
    lw t0, gpSineTable180
    lw t1, gpCosTable180
    lw t2, gpConstants180
    lwc1 f1, 0(t2)
    sub.s f12, f12, f1
    abs.s f12, f12
    cvt.w.s f1, f12
    mfc1 t3, f1
    sll t3, t3, 2
    cvt.s.w f2, f1
    sub.s f3, f12, f2
    add t0, t0, t3
    add t1, t1, t3
    lwc1 f4, 0(t0)
    lwc1 f5, 4(t0)
    lwc1 f6, 0(t1)
    lwc1 f7, 4(t1)
    sub.s f8, f5, f4
    mul.s f9, f8, f3
    add.s f0, f4, f9
    sub.s f8, f7, f6
    mul.s f9, f8, f3
    add.s f1, f6, f9
    neg.s f0, f0
    mfc1 v0, f0
    qmtc2.ni v0, vf4
    mfc1 v0, f1
    qmtc2.ni v0, vf1
    vaddx.y vf4, vf0, vf1x
    vsub.zw vf4, vf4, vf4
    vmove.xyzw vf6, vf5
    vmove.xyzw vf7, vf5
    vmove.xyzw vf8, vf5
    vmove.xyzw vf9, vf5
    vaddw.x vf6, vf5, vf0w
    vaddw.w vf9, vf5, vf0w
    vsub.zw vf4, vf4, vf4
    vaddx.z vf7, vf5, vf4x
    vaddy.y vf7, vf5, vf4y
    vsubx.y vf8, vf5, vf4x
    vaddy.z vf8, vf5, vf4y
    addi a3, zero, 4
loop:
    lqc2 vf4, 0(a1)
    vmulax.xyzw ACC, vf6, vf4x
    vmadday.xyzw ACC, vf7, vf4y
    vmaddaz.xyzw ACC, vf8, vf4z
    vmaddw.xyzw vf5, vf9, vf4w
    addi a3, a3, -1
    addi a1, a1, 0x10
    sqc2 vf5, 0(a0)
    bne zero, a3, loop
    addi a0, a0, 0x10
    jr ra
    nop
}

// FUNCTION: 0x0012FD00 FastMath_MatRotateZ__FPA4_fPA4_ff
asm void FastMath_MatRotateZ(float (*pOut)[4], float (*pIn)[4], float fAngle) {
    vsub.xyzw vf5, vf5, vf5
    lw t0, gpSineTable180
    lw t1, gpCosTable180
    lw t2, gpConstants180
    lwc1 f1, 0(t2)
    sub.s f12, f12, f1
    abs.s f12, f12
    cvt.w.s f1, f12
    mfc1 t3, f1
    sll t3, t3, 2
    cvt.s.w f2, f1
    sub.s f3, f12, f2
    add t0, t0, t3
    add t1, t1, t3
    lwc1 f4, 0(t0)
    lwc1 f5, 4(t0)
    lwc1 f6, 0(t1)
    lwc1 f7, 4(t1)
    sub.s f8, f5, f4
    mul.s f9, f8, f3
    add.s f0, f4, f9
    sub.s f8, f7, f6
    mul.s f9, f8, f3
    add.s f1, f6, f9
    neg.s f0, f0
    mfc1 v0, f0
    qmtc2.ni v0, vf4
    mfc1 v0, f1
    qmtc2.ni v0, vf1
    vaddx.y vf4, vf0, vf1x
    vsub.zw vf4, vf4, vf4
    vmove.xyzw vf6, vf5
    vmove.xyzw vf7, vf5
    vmove.xyzw vf9, vf0
    vsub.xyz vf9, vf9, vf9
    vmr32.xyzw vf8, vf9
    vsub.zw vf4, vf4, vf4
    vaddx.y vf6, vf5, vf4x
    vaddy.x vf6, vf5, vf4y
    vsubx.x vf7, vf5, vf4x
    vaddy.y vf7, vf5, vf4y
    addi a3, zero, 4
loop:
    lqc2 vf4, 0(a1)
    vmulax.xyzw ACC, vf6, vf4x
    vmadday.xyzw ACC, vf7, vf4y
    vmaddaz.xyzw ACC, vf8, vf4z
    vmaddw.xyzw vf5, vf9, vf4w
    addi a3, a3, -1
    addi a1, a1, 0x10
    sqc2 vf5, 0(a0)
    bne zero, a3, loop
    addi a0, a0, 0x10
    jr ra
    nop
}

// FUNCTION: 0x0012FE60 FastMath_Cos180__Ff
asm float FastMath_Cos180(float fAngle) {
    lw t0, gpCosTable180
    lw t1, gpConstants180
    lwc1 f1, 0(t1)
    sub.s f12, f12, f1
    abs.s f12, f12
    cvt.w.s f1, f12
    mfc1 t1, f1
    sll t1, t1, 2
    cvt.s.w f2, f1
    sub.s f3, f12, f2
    add t0, t0, t1
    lwc1 f4, 0(t0)
    lwc1 f5, 4(t0)
    sub.s f6, f5, f4
    mul.s f7, f6, f3
    add.s f0, f4, f7
    jr ra
    nop
}

// FUNCTION: 0x0012FEB0 FastMath_Sin180__Ff
asm float FastMath_Sin180(float fAngle) {
    lw t0, gpSineTable180
    lw t1, gpConstants180
    lwc1 f1, 0(t1)
    sub.s f12, f12, f1
    abs.s f12, f12
    cvt.w.s f1, f12
    mfc1 t1, f1
    sll t1, t1, 2
    cvt.s.w f2, f1
    sub.s f3, f12, f2
    add t0, t0, t1
    lwc1 f4, 0(t0)
    lwc1 f5, 4(t0)
    sub.s f6, f5, f4
    mul.s f7, f6, f3
    add.s f0, f4, f7
    neg.s f0, f0
    jr ra
    nop
}
