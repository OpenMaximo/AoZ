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
// note: original keeps addiu +0x10/+0x14 before the index addu and reloads mpAuraParticles per block;  Now 6 words via (unsigned int) integer add, index first; remaining diff is v1/a3 swap of base/index regs. Tried: swapped add operand order (8), inline offsets, locals, char* base, nOff local either order, single-expression add (worse). Also tried (still 6+): early return, (unsigned)(ptr+K) inline, nIndex*32, unsigned shift, opt_* pragmas.
void PGrimBarAura::EnableParticle(int nIndex, bool bEnable) {
    if (nIndex < (int)m_unk04) {
        if (bEnable) {
            char *pBase = mpAuraParticles + 0x10;
            *(float *)((nIndex << 5) + (unsigned int)pBase) = 1.0f;
        }
        char *pByte = mpAuraParticles + 0x14;
        *(char *)((nIndex << 5) + (unsigned int)pByte) = bEnable;
    }
}

// FUNCTION: 0x00213FA0 SetParticlePos__12PGrimBarAuraFiPf
void PGrimBarAura::SetParticlePos(int nIndex, float *pPos) {
    if (nIndex < (int)m_unk04) {
        *(u_long128 *)(mpAuraParticles + (nIndex << 5)) = *(u_long128 *)pPos;
    }
}

// DRAFT: 0x00213FD0 Create__12PGrimBarAuraFifffPf
// note: 9 words differ: original copies nNum to s1 after the beqz (ours hoists it before), so f-reg saves and beqz offset shift by one. Dropping the inner `return 1` (single shared return 1 after the if) took 22 -> 9. Tried: nNum<<=5, nSize/nCount locals (all 9).
int PGrimBarAura::Create(int nNum, float fA, float fB, float fC, float *pPos) {
    if (nNum) {
        if (!PParticleSystem::Create(nNum, false)) {
            return 0;
        }
        mpAuraParticles = new char[nNum << 5];
        if (mpAuraParticles == 0) {
            CdsAssert("PGrimBarAura.cpp", 0x2D, "mpAuraParticles");
        }
        memset(mpAuraParticles, 0, nNum << 5);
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
