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
// note: 58 words differ: register allocation (m_unk108/m_unk10C/m_unk100 f-regs swapped), loop off/pOut registers swapped, element-test c.eq.s operand order, clamp branch layout. Clamp as `v = (v <= 0) ? 0 : v` store-once matches the branch shape. Tried: if/else clamp (77), fLife local (58), 0.0f != m_unk100 / !(==) forms (58), pOut before pElem (60), ternary clamp (77), swapped i/off declarations (60), 0.0f compare operand order (58), unsigned char pElem (58).
void PGrimBarAura::Animate(float fDelta) {
    if (m_unk15 != 0) {
        m_unk08 = ((PDisplayList *)*(char **)(gGfxEng + 0x154C80))->AllocParticles(m_unk04, 2);
        if (m_unk08 == 0) {
            CdsAssert("PGrimBarAura.cpp", 0x63, "mpVuParticles");
        }
        if (m_unk100 != 0.0f) {
            float fT = m_unk10C + (fDelta * m_unk108);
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
// note: original keeps addiu +0x10/+0x14 before the index addu and reloads mpAuraParticles per block;  Now 6 words via (unsigned int) integer add, index first; remaining diff is v1/a3 swap of base/index regs. Tried: swapped add operand order (8), inline offsets, locals, char* base, nOff local either order, single-expression add (worse).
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
// note: 42 words differ (size 0x150 vs 0x154). Original copies nNum after the nonzero branch, and our prologue copies it before; the clamp uses c.le.s/bc1t. Clamp as `t = (t > 2.0f) ? t : 2.0f` took it 42 -> 22. Remaining: nNum copy to s1 is hoisted before the beqz (original copies it after), and the shared tail (original lets nNum==0 skip `return 1`; dropping the final return gives size match but 59 words, nop in bnez delay slot). Tried: early return on nNum==0 (58), local nCount copy (22), if(==0) return 1 + block (77).
int PGrimBarAura::Create(int nNum, float fA, float fB, float fC, float *pPos) {
    if (nNum != 0) {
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
        return 1;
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
