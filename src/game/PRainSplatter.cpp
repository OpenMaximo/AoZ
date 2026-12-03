#include "types.h"
#include "Debug.h"
#define PRAINSPLATTER_DEFINE_CTOR
#include "PRainSplatter.h"
#include "PMat4.h"
#include "PMNode.h"
#include "PGfxEngine.h"
#include "PDisplayList.h"

// TODO(header): foreign declarations
extern "C" void memset(void *pDst, int nVal, unsigned int nSize); // libc/SDK, no game owner
extern "C" void sceVu0CopyVector(float *pDst, float *pSrc); // libc/SDK, no game owner
extern "C" void sceVu0SubVector(float *pDst, float *pA, float *pB); // libc/SDK, no game owner
extern "C" void EndParticles__10PGfxEngineFv(void *pThis); // PGfxEngine::EndParticles is declared only under PGFXENGINE_EMBED_DISPLAYLIST
extern PGfxEngine gGfxEng; // data symbol, tus.tsv maps code only
extern float gUnitMatrix[16]; // data symbol, tus.tsv maps code only

// FUNCTION: 0x001D00B0 Render__13PRainSplatterFv
void PRainSplatter::Render() {
    float fB = 1.0f;
    float vec[4] = {1.0f, 1.0f, 1.0f, 1.0f};
    gGfxEng.SetMaterial(m_unk30, vec, 1, 0x48, 0x50000);
    gGfxEng.SetWorldMatrix((PMat4 *)gUnitMatrix);
    gGfxEng.BeginParticles((eBoxIntersect)2);
    float fA = 0.5f;
    gGfxEng.DrawParticles((tagVuParticle *)m_unk00, m_unk04, fA, fB, 0);
    EndParticles__10PGfxEngineFv(&gGfxEng);
}

// DRAFT: 0x001D0160 Animate__13PRainSplatterFf
// note: DIFF 64 words (was 86); integer-address spelling plus opt_strength_reduction off fixed this/pOut sregs and loop shape; remaining: compiler emits lw for xb with the mfc1 dropped (orig lwc1+mfc1), float constant regs f3/f4 swapped, i*32/i*16 sll order; separate mfc1 asm block (69) and volatile xb (error) tried. mfc1 feeding qmtc2 may stay in the block as glue only with a `// asm glue:` proof (.claude/rules/mwcc-asm.md).
#pragma opt_strength_reduction off
void PRainSplatter::Animate(float fDelta) {
    float vec[4];
    sceVu0SubVector(vec, m_unk20, m_unk10);
    void *pOut = gGfxEng.m_unk154C80->AllocParticles(m_unk04, 2);
    if (pOut == 0) {
        CdsAssert("PRainSplatter.cpp", 0x49, "apVuParticles");
    }
    m_unk00 = pOut;
    for (int i = 0; i < m_unk04; i++) {
        char *pEl = (char *)pOut + i * 0x20;
        *(float *)((unsigned int)mpParticlePosAge + 0xC + i * 0x10) += 0.04f;
        if (!(*(float *)((unsigned int)mpParticlePosAge + 0xC + i * 0x10) <= 1.0f)) {
            *(float *)((unsigned int)mpParticlePosAge + 0xC + i * 0x10) = 1.0f;
            *(int *)(pEl + 0xC) = 0;
        } else {
            *(float *)(pEl + 0x0) = *(float *)((unsigned int)mpParticlePosAge + i * 0x10);
            *(float *)(pEl + 0x4) = *(float *)((unsigned int)mpParticlePosAge + 4 + i * 0x10);
            *(float *)(pEl + 0x8) = *(float *)((unsigned int)mpParticlePosAge + 8 + i * 0x10);
            *(float *)(pEl + 0xC) = 0.2f + 0.3f * *(float *)((unsigned int)mpParticlePosAge + 0xC + i * 0x10);
            float xb = *(float *)((unsigned int)mpParticlePosAge + 0xC + i * 0x10);
            int xi;
            float *pSrc = m_unk10;
            float *pDst = (float *)(pEl + 0x10);
            float *pVec = vec;
            asm {
                lqc2 vf1, 0x0(pVec)
                lqc2 vf2, 0x0(pSrc)
                mfc1 xi, xb
                qmtc2.i xi, vf3
                vmulx.xyzw vf4, vf1, vf3x
                vnop
                vnop
                vnop
                vadd.xyzw vf5, vf4, vf2
                vnop
                vnop
                vnop
                sqc2 vf5, 0x0(pDst)
            }
        }
    }
}

#pragma opt_strength_reduction reset
// DRAFT: 0x001D0320 Splatter__13PRainSplatterFPf
// note: DIFF 31 words (was 32); body matches with (unsigned int)mpParticlePosAge + K + o stores; remaining diff is original's delay-slot nop after bc1t, nop before slt and trailing nop (short-loop padding); break vs return, continue forms (31-35), scheduling/peephole off (31/37) and opt_common_subs off (27 but different structure) tried.
void PRainSplatter::Splatter(float *pPos) {
    int i;
    int off;
    for (i = 0, off = 0; i < m_unk04; i++, off += 0x10) {
        if (!(*(float *)((char *)mpParticlePosAge + off + 0xC) < 1.0f)) {
            int o = i * 0x10;
            *(int *)((unsigned int)mpParticlePosAge + 0xC + o) = 0;
            *(float *)((unsigned int)mpParticlePosAge + o) = pPos[0];
            *(float *)((unsigned int)mpParticlePosAge + 4 + o) = 0.5f + pPos[1];
            *(float *)((unsigned int)mpParticlePosAge + 8 + o) = pPos[2];
            return;
        }
    }
}

// FUNCTION: 0x001D03D0 Create__13PRainSplatterFiPf
int PRainSplatter::Create(int nCount, float *pPos) {
    m_unk04 = nCount;
    mpParticlePosAge = new char[nCount * 0x10];
    if (mpParticlePosAge == 0) {
        CdsAssert("PRainSplatter.cpp", 0x20, "mpParticlePosAge");
    }
    memset(mpParticlePosAge, 0, nCount * 0x10);
    sceVu0CopyVector(m_unk10, pPos);
    sceVu0CopyVector(m_unk20, pPos);
    m_unk2C = 0;
    m_unk00 = 0;
    return 1;
}

// FUNCTION: 0x001D0470 __dt__13PRainSplatterFv
PRainSplatter::~PRainSplatter() {
    if (mpParticlePosAge != 0) {
        delete[] (char *)mpParticlePosAge;
        mpParticlePosAge = 0;
    }
}

// FUNCTION: 0x001D04E0 __ct__13PRainSplatterFv
PRainSplatter::PRainSplatter() {
    *(int *)((char *)this + 0x8) = 0;
}
