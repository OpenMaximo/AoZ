// FLAGS: -str readonly
#include "types.h"
#include "Debug.h"
#include "Shadow.h"
#include "PShadowBuffer.h"
#include "PShadowVolume.h"
#include "PParticleManager.h"
#include "PResourceManager.h"
#include "PFrustrum.h"
#include "PMesh.h"
#include "PMNode.h"
#include "PMat4.h"
#include "Vu1Engine.h"

// TODO(header): foreign declarations
extern char gGfxEng[1504384]; // data symbol, no owning header
class EntityBaseClass;
extern void *mpFrustum__15EntityBaseClass; // static member not declared in EntityBaseClass.h (header has many includers)
extern "C" void sceVu0UnitMatrix(void *pMat); // SDK
extern "C" void vu1BeginMesh__F13eBoxIntersect(int eResult); // Vu1Engine.h lacks it; eBoxIntersect is a placeholder in PMNode.h and PGfxEngine.h

// DRAFT: 0x001B0200 Render__6ShadowFP15EntityBaseClass
// note: 53 words differ; the m_unk0/m_unk4 guard is beqz to our final return instead of the original's shared return-0 b with bnez into the body; single-exit and early-return forms tried (79 and 57 words), nested and combined guards at 53.
extern "C" int Render__6ShadowFP15EntityBaseClass(Shadow *pThis, EntityBaseClass *pEntity) {
    if (pThis->mpShadowVolume != 0) {
        void *pInfo = *(void **)((char *)pEntity + 0x38);
        if (pInfo != 0) {
            float fValue = *(float *)((char *)pInfo + 0xB4);
            if (fValue != -1000.0f) {
                *(float *)((char *)pThis->mpShadowVolume + 0x10) = fValue;
            }
        }
        return 0;
    }
    if (pThis->m_unk0 != 0 && pThis->m_unk4 != 0) {
        float aMatrix[4][4];
        sceVu0UnitMatrix(aMatrix);
        void *pInfo = *(void **)((char *)pEntity + 0x38);
        if (pInfo == 0) {
            return 0;
        }
        *(u_long128 *)aMatrix[3] = *(u_long128 *)((char *)pInfo + 0xB0);
        aMatrix[0][0] = pThis->m_unk8;
        aMatrix[2][2] = pThis->m_unk8;
        int eResult = ((PFrustrum *)mpFrustum__15EntityBaseClass)->IntersectBox((float (*)[2][4])((char *)pThis->m_unk4 + 0x10), (PMat4 *)aMatrix);
        if (eResult == 0) {
            return 0;
        }
        gGfxEng[0x158E22] = 0;
        vu1SetWorldMatrix((PMat4 *)aMatrix);
        vu1BeginMesh__F13eBoxIntersect(eResult);
        int nResult = ((PMesh *)pThis->m_unk4)->Render(0x80, 0, 0);
        vu1EndMesh();
        gGfxEng[0x158E22] = 1;
        return nResult;
    }
    return 0;
}

// FUNCTION: 0x001B0340 __dt__6ShadowFv
extern "C" Shadow *__dt__6ShadowFv(Shadow *pThis, short nFlag) {
    if (pThis != 0) {
        if (pThis->m_unk4 != 0) {
            pThis->m_unk4 = 0;
        }
        if (pThis->mpShadowVolume != 0) {
            ((PShadowBuffer *)(gGfxEng + 0x157000))->RemoveShadowVolume(pThis->mpShadowVolume);
            delete pThis->mpShadowVolume;
            pThis->mpShadowVolume = 0;
        }
        if (nFlag > 0) {
            delete pThis;
        }
    }
    return pThis;
}

// FUNCTION: 0x001B03D0 __ct__6ShadowFQ26Shadow10ShadowTypeUi
extern "C" Shadow *__ct__6ShadowFQ26Shadow10ShadowTypeUi(Shadow *pThis, int eType, unsigned int nId) {
    pThis->m_unk0 = 0;
    switch (eType) {
    case Shadow::eShadowParticle:
        pThis->mpShadowVolume = (PShadowVolume *)((PParticleManager *)(gGfxEng + 0x154F00))->GetResource(nId);
        if (pThis->mpShadowVolume == 0) {
            CdsAssert("Shadow.cpp", 0x27, "mpShadowVolume");
        }
        ((PShadowBuffer *)(gGfxEng + 0x157000))->AddShadowVolume(pThis->mpShadowVolume);
        return pThis;
    }
    pThis->m_unk4 = 0;
    pThis->mpShadowVolume = 0;
    return pThis;
}

// TODO(header): foreign declarations (float ctor)
extern void *mpResMgr__15EntityBaseClass; // static member not declared in EntityBaseClass.h (header has many includers)

// DRAFT: 0x001B0460 __ct__6ShadowFQ26Shadow10ShadowTypef
// note: 31 words differ; the else path puts the sw zero,4 in the delay slot of a b, ours stores before the branch, and the tail order differs. Tried: branch sense (beqz matched), duplicated mpShadowVolume store in the early-return branch (worse).
extern "C" Shadow *__ct__6ShadowFQ26Shadow10ShadowTypef(Shadow *pThis, int eType, float fValue) {
    pThis->m_unk0 = 0;
    pThis->mpShadowVolume = 0;
    if (eType != 0) {
        pThis->m_unk4 = 0;
        return pThis;
    }
    PMNode *pNode = ((PResourceManager *)mpResMgr__15EntityBaseClass)->GetResource(0x81000004U, true);
    if (pNode == 0) {
        CdsAssert("Shadow.cpp", 0x14, "pNode");
    }
    pThis->m_unk4 = pNode->GetFirstMesh();
    pThis->m_unk8 = fValue;
    return pThis;
}
