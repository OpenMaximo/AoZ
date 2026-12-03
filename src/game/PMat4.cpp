// FLAGS: -str readonly
#include "PMat4.h"
#include "Debug.h"
#include "FastMath.h"
extern "C" void sceVu0ApplyMatrix(float *pDst, float (*pMat)[4], float *pSrc);

// SDK/libc and data symbol declarations (no owning header)
extern "C" void sceVu0InversMatrix(float (*)[4], float (*)[4]);
extern "C" void sceVu0MulMatrix(float (*)[4], float (*)[4], float (*)[4]);
extern "C" void sceVu0TransMatrix(PMat4 *m0, PMat4 *m1, float *trans);
extern "C" void sceVu0CopyMatrix(float (*)[4], float (*)[4]);
extern int SCREEN_WIDTH;
extern int SCREEN_HEIGHT;
extern "C" float tanf(float x);

extern "C" void sceVu0SubVector(float *pDst, float *pA, float *pB);
extern "C" float sqrtf(float x);
extern "C" void sceVu0AddVector(float *pDst, float *pA, float *pB);

class PVec3 {
public:
    ~PVec3();
    float GetLength();
    PVec3 operator-(PVec3 &rOther);
    PVec3 operator+(PVec3 &rOther);
    float m_v[4];
};

// FUNCTION: 0x0026E920 __sinit_PMat4.cpp
PMat4 gUnitMatrix;

// DRAFT: 0x001305F0 Round180__Ff
// 21 words differ: original likely-branch loops (neg.s in delay slot, no nops); tried while/for/do-break, fHalf=-fHalf, separate n=-fHalf; ours emits nop-filled bc1t.
float Round180(float arg0) {
    float fHalf = 180.0f;
    float fFull = 360.0f;
    do { if (arg0 < fHalf) break; arg0 -= fFull; } while (1);
    float n = -fHalf;
    do { if (n <= arg0) break; arg0 += fFull; } while (1);
    return arg0;
}

// FUNCTION: 0x00130640 __dt__5PVec3Fv
PVec3::~PVec3() {
}

// FUNCTION: 0x00130690 MakeProjectionMatrix__5PMat4FPA4_fffiiii
void PMat4::MakeProjectionMatrix(float (*arg0)[4], float arg1, float arg2, int arg3, int arg4, int arg5, int arg6) {
    float f3 = (float)(-arg3 / 2) + arg1;
    float f4 = (((float)(arg3 / 2) + arg1) - f3) / 2.0f;
    float f5 = (float)(-arg4 / 2) + arg2;
    float f2 = (((float)(arg4 / 2) + arg2) - f5) / 2.0f;
    float f6 = (float)arg6;
    float f1 = ((float)arg5 - f6) / 2.0f;
    float fK = -1.0f;
    arg0[0][0] = f4;
    arg0[1][0] = 0.0f;
    arg0[2][0] = 0.0f;
    arg0[3][0] = f3 - f4 * fK;
    arg0[0][1] = 0.0f;
    arg0[1][1] = f2;
    arg0[2][1] = 0.0f;
    arg0[3][1] = f5 - f2 * fK;
    arg0[0][2] = 0.0f;
    arg0[1][2] = 0.0f;
    arg0[2][2] = f1;
    arg0[3][2] = f6 - f1 * fK;
    arg0[0][3] = 0.0f;
    arg0[1][3] = 0.0f;
    arg0[2][3] = 0.0f;
    arg0[3][3] = 1.0f;
}

extern "C" void sceVu0CameraMatrix(float (*m)[4], float *p, float *zd, float *yd);

// FUNCTION: 0x001307D0 MakePerspectiveMatrix__5PMat4Fffff
void PMat4::MakePerspectiveMatrix(float arg0, float arg1, float arg2, float arg3) {
    float cot = 1.0f / tanf(0.017453292f * (arg0 / 2.0f));
    m_unk00[0][0] = cot / arg1;
    m_unk00[0][1] = 0.0f;
    m_unk00[0][2] = 0.0f;
    m_unk00[0][3] = 0.0f;
    m_unk00[1][0] = 0.0f;
    m_unk00[1][1] = cot;
    m_unk00[1][2] = 0.0f;
    m_unk00[1][3] = 0.0f;
    m_unk00[2][0] = 0.0f;
    m_unk00[2][1] = 0.0f;
    m_unk00[2][2] = (arg3 + arg2) / (arg3 - arg2);
    m_unk00[2][3] = 1.0f;
    m_unk00[3][0] = 0.0f;
    m_unk00[3][1] = 0.0f;
    m_unk00[3][2] = -(2.0f * arg3 * arg2) / (arg3 - arg2);
    m_unk00[3][3] = 0.0f;
}

// DRAFT: 0x001308B0 MakeMayaMatrix__5PMat4Fv
// note: MW folds literal-only float ops (1.4994709f/1.4f, 0.07257143f*1.0f) the original keeps as runtime div.s/mul.s; size 0x264 vs 0x3B8; tried 3 variants (float-only, lazy float, double chains)
void PMat4::MakeMayaMatrix() {
    float f20 = 0.07257143f * 1.0f;
    float f21 = 1.4994709f / 1.4f;
    float f25 = 0.0f;
    if ((double)f21 > 1.0) {
        f25 = f25 * (0.945f - 0.945f * f21) / 2.0f;
    }
    double d1 = -0.5 * (double)1.417f;
    double d2 = d1 * 1.0;
    double d3 = 0.0 + d2;
    double d4 = 0.0 + d3;
    float f22 = (float)((double)f20 * d4);
    double d5 = 0.5 * (double)1.417f;
    double d6 = d5 * 1.0;
    double d7 = 0.0 + d6;
    double d8 = 0.0 + d7;
    float f23 = (float)((double)f20 * d8);
    double e1 = -0.5 * (double)0.945f;
    double e2 = e1 * (double)f21;
    double e3 = 0.0 + e2;
    double e4 = (double)f25 + e3;
    float f24 = (float)((double)f20 * e4);
    double g1 = 0.5 * (double)0.945f;
    double g2 = g1 * (double)f21;
    double g3 = 0.0 + g2;
    double g4 = (double)f25 + g3;
    float f0 = (float)((double)f20 * g4);
    float f4 = f23 - f22;
    float f3 = f23 + f22;
    float f5 = f0 - f24;
    m_unk00[0][0] = 0.2f / f4;
    m_unk00[1][0] = 0.0f;
    m_unk00[2][0] = f3 / f4;
    m_unk00[3][0] = 0.0f;
    m_unk00[0][1] = 0.0f;
    m_unk00[1][1] = 0.2f / f5;
    m_unk00[2][1] = (f0 + f24) / f5;
    m_unk00[3][1] = 0.0f;
    m_unk00[0][2] = 0.0f;
    m_unk00[1][2] = 0.0f;
    m_unk00[2][2] = 1.0001999f;
    m_unk00[3][2] = -200.0f / 999.9f;
    m_unk00[0][3] = 0.0f;
    m_unk00[1][3] = 0.0f;
    m_unk00[2][3] = 1.0f;
    m_unk00[3][3] = 0.0f;
}

// FUNCTION: 0x00130C70 MakeMayaProjectionMatrix__5PMat4Fffffff
void PMat4::MakeMayaProjectionMatrix(float arg0, float arg1, float arg2, float arg3, float arg4, float arg5) {
    float proj[4][4];
    float tmp[4][4];

    sceVu0UnitMatrix(&tmp[0][0]);
    ((PMat4 *)&tmp[0][0])->MakeMayaMatrix();
    MakeProjectionMatrix(proj, arg0, arg1, (int)arg2, (int)arg3, (int)arg4, (int)arg5);
    sceVu0MulMatrix((float (*)[4])this, proj, tmp);
}

// FUNCTION: 0x00130D30 __dt__5PMat4Fv
PMat4::~PMat4() {
}

// FUNCTION: 0x00130D80 MakeOrthographicMatrix__5PMat4FPA4_fffffff
void PMat4::MakeOrthographicMatrix(float (*arg0)[4], float arg1, float arg2, float arg3, float arg4, float arg5, float arg6) {
    arg0[0][0] = 2.0f / (arg2 - arg1);
    arg0[0][1] = 0.0f;
    arg0[0][2] = 0.0f;
    arg0[0][3] = 0.0f;
    arg0[1][0] = 0.0f;
    arg0[1][1] = 2.0f / (arg3 - arg4);
    arg0[1][2] = 0.0f;
    arg0[1][3] = 0.0f;
    arg0[2][0] = 0.0f;
    arg0[2][1] = 0.0f;
    arg0[2][2] = 2.0f / (arg6 - arg5);
    arg0[2][3] = 0.0f;
    arg0[3][0] = -(arg2 + arg1) / (arg2 - arg1);
    arg0[3][1] = -(arg3 + arg4) / (arg3 - arg4);
    arg0[3][2] = -(-(arg6 + arg5) / (arg6 - arg5));
    arg0[3][3] = 1.0f;
}

// FUNCTION: 0x00130E10 MakeParallelProjectionMatrix__5PMat4Fffffffffffff
void PMat4::MakeParallelProjectionMatrix(float arg0, float arg1, float arg2, float arg3, float arg4, float arg5, float arg6, float arg7, float arg8, float arg9, float arg10, float arg11) {
    float ortho[4][4];
    float proj[4][4];

    MakeOrthographicMatrix(ortho, arg6, arg7, arg8, arg9, arg10, arg11);
    MakeProjectionMatrix(proj, arg0, arg1, (int)arg2, (int)arg3, (int)arg4, (int)arg5);
    sceVu0MulMatrix((float (*)[4])this, proj, ortho);
}

// FUNCTION: 0x00130EE0 MakeScreenMatrix2__5PMat4Fffffffff
void PMat4::MakeScreenMatrix2(float arg0, float arg1, float arg2, float arg3, float arg4, float arg5, float arg6, float arg7) {
    float proj[4][4];
    float persp[4][4];

    sceVu0UnitMatrix(&persp[0][0]);
    ((PMat4 *)&persp[0][0])->MakePerspectiveMatrix(arg0, arg1, arg6, arg7);
    MakeProjectionMatrix(proj, arg2, arg3, SCREEN_WIDTH, SCREEN_HEIGHT, (int)arg4, (int)arg5);
    sceVu0MulMatrix((float (*)[4])this, proj, persp);
}

// FUNCTION: 0x00130FC0 MakeScreenMatrix__5PMat4Ffffffffff
void PMat4::MakeScreenMatrix(float arg0, float arg1, float arg2, float arg3, float arg4, float arg5, float arg6, float arg7, float arg8) {
    float tmp[4][4];

    sceVu0UnitMatrix((float *)this);
    m_unk00[0][0] = arg0;
    m_unk00[1][1] = arg0;
    m_unk00[2][2] = 0.0f;
    m_unk00[3][3] = 0.0f;
    m_unk00[3][2] = 1.0f;
    m_unk00[2][3] = 1.0f;
    sceVu0UnitMatrix(&tmp[0][0]);
    tmp[0][0] = arg1;
    tmp[1][1] = arg2;
    tmp[3][0] = arg3;
    tmp[3][1] = arg4;
    tmp[2][2] = (arg8 * arg7 * (-arg5 + arg6)) / (-arg7 + arg8);
    tmp[3][2] = (-arg6 * arg7 + arg5 * arg8) / (-arg7 + arg8);
    sceVu0MulMatrix((float (*)[4])this, tmp, (float (*)[4])this);
}

// FUNCTION: 0x001310D0 MakeViewMatrix__5PMat4FPfPfPf
void PMat4::MakeViewMatrix(float *pEye, float *pAt, float *pUp) {
    sceVu0CameraMatrix((float (*)[4])this, pEye, pAt, pUp);
}

// FUNCTION: 0x001310E0 MulVector__5PMat4FPfPf
void PMat4::MulVector(float *pA, float *pB) {
    sceVu0ApplyMatrix(pA, (float (*)[4])this, pB);
}

// FUNCTION: 0x001310F0 InverseByRT__5PMat4FPfPf
void PMat4::InverseByRT(float *arg0, float *arg1) {
    float *tmp[4];
    float vec[4];
    float out[4];
    float pad[4];

    tmp[0] = arg1;
    sceVu0UnitMatrix((float *)this);
    *(u_long128 *)out = *(u_long128 *)tmp;
    *(u_long128 *)pad = *(u_long128 *)tmp;
    vec[0] = -tmp[0][0];
    vec[1] = -tmp[0][1];
    vec[2] = -tmp[0][2];
    vec[3] = 1.0f;
    RotateZ(-arg0[2]);
    RotateY(-arg0[1]);
    RotateX(-arg0[0]);
    MulVector(out, vec);
    out[3] = 1.0f;
    *(u_long128 *)m_unk00[3] = *(u_long128 *)out;
}

// FUNCTION: 0x001311B0 Inverse__5PMat4FP5PMat4
void PMat4::Inverse(PMat4 *arg0) {
    if (arg0 == 0) {
        CdsAssert("PMat4.cpp", 0x118, "pMatResult");
    }
    sceVu0InversMatrix((float (*)[4])arg0, (float (*)[4])this);
}

// FUNCTION: 0x00131210 Inverse__5PMat4Fv
extern "C" int Inverse__5PMat4Fv(PMat4 *pThis, float *pSrc) {
    float tmp[4][4];

    sceVu0UnitMatrix(&tmp[0][0]);
    sceVu0InversMatrix(tmp, (float (*)[4])pSrc);
    sceVu0CopyMatrix((float (*)[4])pThis, tmp);
    return 0;
}

// FUNCTION: 0x00131260 Translate__5PMat4Ffff
void PMat4::Translate(float arg0, float arg1, float arg2) {
    float vec[4];

    vec[0] = arg0;
    vec[3] = 1.0f;
    vec[1] = arg1;
    vec[2] = arg2;
    sceVu0TransMatrix(this, this, vec);
}

// FUNCTION: 0x001312A0 RotateZ__5PMat4Ff
void PMat4::RotateZ(float arg0) {
    FastMath_MatRotateZ((float (*)[4])this, (float (*)[4])this, Round180(arg0));
}

// FUNCTION: 0x001312E0 RotateY__5PMat4Ff
void PMat4::RotateY(float arg0) {
    FastMath_MatRotateY((float (*)[4])this, (float (*)[4])this, Round180(arg0));
}

// FUNCTION: 0x00131320 RotateX__5PMat4Ff
void PMat4::RotateX(float arg0) {
    FastMath_MatRotateX((float (*)[4])this, (float (*)[4])this, Round180(arg0));
}

// FUNCTION: 0x00131360 Mul__5PMat4FP5PMat4
extern "C" int Mul__5PMat4FP5PMat4(PMat4 *pThis, PMat4 *pA, PMat4 *pB) {
    float tmp[4][4];

    sceVu0UnitMatrix(&tmp[0][0]);
    if (pB == 0) {
        CdsAssert("PMat4.cpp", 0x5F, "pMat");
    }
    sceVu0MulMatrix(tmp, (float (*)[4])pA, (float (*)[4])pB);
    sceVu0CopyMatrix((float (*)[4])pThis, tmp);
    return 0;
}

// FUNCTION: 0x001313E0 Mul__5PMat4F5PMat4
extern "C" int Mul__5PMat4F5PMat4(PMat4 *pThis, float *pA, float *pB) {
    float tmp[4][4];

    sceVu0UnitMatrix(&tmp[0][0]);
    sceVu0MulMatrix(tmp, (float (*)[4])pA, (float (*)[4])pB);
    sceVu0CopyMatrix((float (*)[4])pThis, tmp);
    return 0;
}

// FUNCTION: 0x00131440 LoadCol__5PMat4Fiffff
void PMat4::LoadCol(int nCol, float arg1, float arg2, float arg3, float arg4) {
    unsigned int nOff = (unsigned int)nCol << 4;
    *(float *)((unsigned int)this + nOff) = arg1;
    *(float *)((unsigned int)this + 4 + nOff) = arg2;
    *(float *)((unsigned int)this + 8 + nOff) = arg3;
    *(float *)((unsigned int)this + 12 + nOff) = arg4;
}

// FUNCTION: 0x00131480 GetLength__5PVec3Fv
float PVec3::GetLength() {
    return sqrtf(m_v[0] * m_v[0] + m_v[1] * m_v[1] + m_v[2] * m_v[2]);
}

// DRAFT: 0x001314B0 __mi__5PVec3FR5PVec3
// 13 words differ: original sets v0=0 before the copy-out; tried PVec3 local NRV, loop copy, PVec3* deref, dummy int=0 (no change).
PVec3 PVec3::operator-(PVec3 &rOther) {
    float tmp[4];
    sceVu0SubVector(tmp, m_v, rOther.m_v);
    return *(PVec3 *)tmp;
}

// DRAFT: 0x00131500 __pl__5PVec3FR5PVec3
// 13 words differ: original sets v0=0 before the copy-out (same as __mi__); not reproduced.
PVec3 PVec3::operator+(PVec3 &rOther) {
    float tmp[4];
    sceVu0AddVector(tmp, m_v, rOther.m_v);
    return *(PVec3 *)tmp;
}

// FUNCTION: 0x00131550 QwordCopy__FP1P1Ui
void QwordCopy(u_long128 *pDst, u_long128 *pSrc, unsigned int nCount) {
    for (unsigned int i = 0; i < nCount; i++) {
        pDst[i] = pSrc[i];
    }
}

// DRAFT: 0x00131600 QwordMemset__FP1Ui1
// 7 words differ: extra nop before bnez and 3 trailing nops in original; tried while/for/do-break, i++ in body, if(nCount) wrapper, int count (no change).
void QwordMemset(u_long128 *pDst, unsigned int nCount, u_long128 val) {
    for (unsigned int i = 0; i < nCount; i++) {
        pDst[i] = val;
    }
}

// FUNCTION: 0x00131690 MakePBoundBox__FPfPfPA2_A4_f
void MakePBoundBox(float *pMin, float *pMax, float (*pBox)[2][4]) {
    float *b = &(*pBox)[0][0];
    b[0] = (pMax[0] + pMin[0]) * 0.5f;
    b[1] = (pMax[1] + pMin[1]) * 0.5f;
    b[2] = (pMax[2] + pMin[2]) * 0.5f;
    b[3] = 1.0f;
    b[4] = b[0] - pMin[0];
    b[5] = b[1] - pMin[1];
    b[6] = b[2] - pMin[2];
    b[7] = sqrtf(b[4] * b[4] + b[5] * b[5] + b[6] * b[6]);
}

// FUNCTION: 0x00131740 PBoundBoxToBoundBox__FPA2_A4_fPA2_A4_f
void PBoundBoxToBoundBox(float (*pSrc)[2][4], float (*pDst)[2][4]) {
    float *s = &(*pSrc)[0][0];
    float *d = &(*pDst)[0][0];
    d[0] = s[0] - s[4];
    d[1] = s[1] - s[5];
    d[2] = s[2] - s[6];
    d[3] = 1.0f;
    d[4] = s[0] + s[4];
    d[5] = s[1] + s[5];
    d[6] = s[2] + s[6];
    d[7] = 1.0f;
}

// DRAFT: 0x001317B0 ShellSort__FPFPvPv_bPPvi
// note: 92 words under default compiler (original pads loops with nops); with // COMPILER: mwcps2-3.0-011126 file-wide 2 words ($at vs $v1 in the sltu) and QwordMemset matches, but that loses 6 FUNCTIONs.
void ShellSort(bool (*pCmp)(void *, void *), void **pArr, int nCount) {
    int i, j, h;
    void *v;
    h = 1;
    while (h <= nCount / 9) {
        h = h * 3 + 1;
    }
    while (h > 0) {
        for (i = h; i < nCount; i++) {
            v = pArr[i];
            j = i;
            if (pCmp) {
                while (j >= h && pCmp(pArr[j - h], v)) {
                    pArr[j] = pArr[j - h];
                    j -= h;
                }
            } else {
                while (j >= h && (unsigned int)v < (unsigned int)pArr[j - h]) {
                    pArr[j] = pArr[j - h];
                    j -= h;
                }
            }
            pArr[j] = v;
        }
        h /= 3;
    }
}
