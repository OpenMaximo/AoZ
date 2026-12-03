#include "types.h"
#include "Debug.h"
#include "PGrimBarAura.h"
#include "PParticleManager.h"
#include "PDisplayList.h"

// TODO(header): the destructor is a hand-written extern "C" function over a stored __vt__ pointer (PParticleSystem declares no virtuals), so its __dt__/__dl__ calls and the vtable stay.
extern "C" void *__dt__15PParticleSystemFv(void *, short);
extern "C" void __dl__FPv(void *);
// libc and data with no owning file
extern "C" void *memset(void *pDst, int nVal, unsigned int nSize);
extern unsigned char __vt__12PGrimBarAura[];
extern char gGfxEng[1504384];

// FUNCTION: 0x00213DA0 FrustrumTest__12PGrimBarAuraFP9PFrustrumPfff
void PGrimBarAura::FrustrumTest(PFrustrum *, float *, float, float) {
    *(int *)((char *)this + 0xA4) = 1;
}

// DRAFT: 0x00213DB0 Animate__12PGrimBarAuraFf
// note: 23 words differ: f-reg numbering of the 0.0f/m_unk100 compare, c.eq.s operand order, add.s dest reg, clamp branch layout (original bc1t to mov.s 0 / store-then-b), off/pOut regs a3/a2 swapped. `fT = fDelta*m_unk108; fT += m_unk10C;` took 58 -> 23. Also tried: opt_propagation/common_subs/strength off, float zero local, ternary clamp, !(==) forms, cond reorder.
void PGrimBarAura::Animate(float fDelta) {
    if (m_unk15 != 0) {
        m_unk08 = ((PDisplayList *)*(char **)(gGfxEng + 0x154C80))->AllocParticles(m_unk04, 2);
        if (m_unk08 == 0) {
            CdsAssert("PGrimBarAura.cpp", 0x63, "mpVuParticles");
        }
        if (m_unk100 != 0.0f) {
            float fT = fDelta * m_unk108;
            fT += m_unk10C;
            m_unk10C = fT;
            if ((fT <= 0.6f) || !(fT < 1.0f)) {
                m_unk108 = -m_unk108;
            }
        }
        unsigned int i = 0;
        int off = 0;
        while (i < m_unk04) {
            unsigned char *pElem = (unsigned char *)mpAuraParticles + off;
            char *pOut = (char *)m_unk08 + off;
            float fLife = *(float *)(pElem + 0x10);
            if (fLife != 0.0f && pElem[0x14] == 0) {
                float v = fLife - (fDelta * (1.0f / m_unk104));
                if (!(v > 0.0f)) v = 0.0f;
                *(float *)(pElem + 0x10) = v;
            }
            off += 0x20;
            i++;
            *(u_long128 *)pOut = *(u_long128 *)pElem;
            *(u_long128 *)(pOut + 0x10) = m_unkF0;
            *(float *)(pOut + 0x1C) = *(float *)(pOut + 0x1C) * (*(float *)(pElem + 0x10) * m_unk10C);
            *(float *)(pOut + 0xC) = m_unkA0;
        }
    }
}

// DRAFT: 0x00213F50 EnableParticle__12PGrimBarAuraFib
// note: 1 word differs: first-block addu has index/base operands swapped (addu v1,a3,v1 vs v1,v1,a3); second block matches via `b = (b + 0x14) + (int)i`, but that reassign form in block 1 colours the 1.0f constant first (6). Also tried (best 1): 192-form grid of block-1 decl order/types/casts/reassign/temp k, struct GBAP[] access (12-16), static inline address helpers (4-10), shared b/i across blocks (6), float/int constant temps (6), pragmas opt_*/peephole/schedule/optimization_level (12+), goto/volatile (6), permute.py 600s (1).
void PGrimBarAura::EnableParticle(int nIndex, bool bEnable) {
    if (nIndex < (int)m_unk04) {
        if (bEnable) {
            unsigned int a = (unsigned int)mpAuraParticles;
            unsigned int j = (unsigned int)nIndex << 5;
            *(float *)((int)j + (a + 0x10)) = 1.0f;
        }
        unsigned int b = (unsigned int)mpAuraParticles;
        unsigned int i = (unsigned int)nIndex << 5;
        b = (b + 0x14) + (int)i;
        *(char *)b = bEnable;
    }
}

// FUNCTION: 0x00213FA0 SetParticlePos__12PGrimBarAuraFiPf
void PGrimBarAura::SetParticlePos(int nIndex, float *pPos) {
    if (nIndex < (int)m_unk04) {
        *(u_long128 *)(mpAuraParticles + (nIndex << 5)) = *(u_long128 *)pPos;
    }
}

// FUNCTION: 0x00213FD0 Create__12PGrimBarAuraFifffPf
int PGrimBarAura::Create(int nNum, float fA, float fB, float fC, float *pPos) {
    if (nNum) {
        unsigned int n = nNum;
        if (!PParticleSystem::Create(n, false)) {
            return 0;
        }
        mpAuraParticles = new char[n << 5];
        if (mpAuraParticles == 0) {
            CdsAssert("PGrimBarAura.cpp", 0x2D, "mpAuraParticles");
        }
        memset(mpAuraParticles, 0, n << 5);
        m_unk100 = fB;
        m_unk104 = fC;
        m_unkF0 = *(u_long128 *)pPos;
        float t = 60.0f * (1.0f - m_unk100);
        t = (t > 2.0f) ? t : 2.0f;
        m_unk108 = -(1.0f / t);
        m_unkA0 = fA;
        m_unkD4 = 3;
        m_unk10 = ((PParticleManager *)(gGfxEng + 0x154F00))->GetFxTexture(0x84000004);
        m_unk30 = 0x48;
        m_unk15 = 1;
    }
    return 1;
}

// FUNCTION: 0x00214130 __dt__12PGrimBarAuraFv
extern "C" void *__dt__12PGrimBarAuraFv(void *pThis, short nFlag) {
    if (pThis != 0) {
        PGrimBarAura *pSelf = (PGrimBarAura *)pThis;
        *(void **)pThis = __vt__12PGrimBarAura;
        if (pSelf->mpAuraParticles != 0) {
            delete[] pSelf->mpAuraParticles;
            pSelf->mpAuraParticles = 0;
        }
        __dt__15PParticleSystemFv(pThis, 0);
        if (nFlag > 0) {
            __dl__FPv(pThis);
        }
    }
    return pThis;
}

// FUNCTION: 0x002141B0 __ct__12PGrimBarAuraFv
PGrimBarAura::PGrimBarAura() {
    *(void **)this = __vt__12PGrimBarAura;
    mpAuraParticles = 0;
    m_unk100 = 0.0f;
    m_unk104 = 0.0f;
    m_unk10C = 1.0f;
}
