// FLAGS: -str readonly
#include "types.h"
#include "Debug.h"
#include "PMotionBlur.h"
#include "PMNode.h"
#include "PParticleManager.h"
#include "PGfxEngine.h"
#include "PDisplayList.h"
#include "PMesh.h"
#include "PMat4.h"

// TODO(header): foreign declarations
extern "C" void *__construct_new_array(void *pArray, void (*pCtor)(void *), void (*pDtor)(void *), unsigned int nElemSize, int nCount); // runtime
extern "C" void __ct__5PMat4Fv(void *pThis); // PMat4.h has no constructor and has too many includers to edit
extern "C" void __dt__5PMat4Fv(void *pThis); // passed as a function pointer to the runtime array helpers
extern "C" void *__nwa__FUi(unsigned int nSize); // raw cookie array feeds __construct_new_array
extern "C" void *memset(void *pDst, int nValue, unsigned int nSize);
extern "C" void *memcpy(void *pDst, const void *pSrc, unsigned int nSize);
extern PGfxEngine gGfxEng; // data symbol; PGfxEngine.h does not declare it
extern "C" void EndVertexGlow__10PGfxEngineFv(void *pThis); // PGfxEngine.h declares it only under PGFXENGINE_EMBED_DISPLAYLIST
extern "C" void sceVu0ScaleVector(float *pDst, float *pSrc, float *pScale); // SDK

// Child-list view of PMNode fields m_unk14 (count), m_unk18 (index), m_unk1C (children).
struct PMNodeChildList {
    unsigned int m_unk0;
    unsigned int m_unk4;
    PMNode **m_unk8;
};

// FUNCTION: 0x001C8AE0 CreateBlurNodes__11PMotionBlurFP6PMNodeP6PMNode
void PMotionBlur::CreateBlurNodes(PMNode *poSourceObj, PMNode *poBlurObj) {
    PMNode *pFound;
    PMotionBlurEntry *apData;
    PMNode *pChild;
    PMNodeChildList *apoSourceChildList;
    int nCount;
    unsigned int nIndex;

    pFound = 0;
    nCount = 0;
    if (poSourceObj != 0 && poBlurObj != 0) {
        if (poSourceObj->m_unk10 != 0) {
            if (poSourceObj->m_unk08 != 0) {
                pFound = poBlurObj->Find(poSourceObj->m_unk08);
                if (pFound != 0) {
                    nCount = (int)pFound->m_unk10;
                }
            }
        }
        if (pFound != 0 && nCount != 0) {
            apData = new PMotionBlurEntry;
            if (apData == 0) {
                CdsAssert("PMotionBlur.cpp", 0x12F, "apData");
            }
            apData->pMatCache = __construct_new_array(__nwa__FUi((m_unk88 << 6) + 0x10), __ct__5PMat4Fv, __dt__5PMat4Fv, 0x40, m_unk88);
            if (apData->pMatCache == 0) {
                CdsAssert("PMotionBlur.cpp", 0x132, "apData->pMatCache");
            }
            apData->m_unk4 = nCount;
            apData->m_pSource = poSourceObj;
            moBlurNodes.Add(apData);
        }
        apoSourceChildList = (PMNodeChildList *)&poSourceObj->m_unk14;
        if (apoSourceChildList == 0) {
            CdsAssert("PMotionBlur.cpp", 0x13C, "apoSourceChildList");
        }
        apoSourceChildList->m_unk4 = 0;
        pChild = 0;
        if (apoSourceChildList->m_unk0 != 0) {
            pChild = *apoSourceChildList->m_unk8;
        }
        if (pChild != 0) {
            do {
                CreateBlurNodes(pChild, poBlurObj);
                nIndex = apoSourceChildList->m_unk4 + 1;
                apoSourceChildList->m_unk4 = nIndex;
                pChild = 0;
                if (nIndex < apoSourceChildList->m_unk0) {
                    pChild = apoSourceChildList->m_unk8[apoSourceChildList->m_unk4];
                }
            } while (pChild != 0);
        }
    }
}

// FUNCTION: 0x001C8CB0 Reset__11PMotionBlurFv
void PMotionBlur::Reset() {
    int nCount;
    int i;
    PMotionBlurEntry *pEntry;

    nCount = moBlurNodes.m_unk0;
    for (i = 0; i < nCount; i++) {
        pEntry = (i < moBlurNodes.m_unk0) ? (PMotionBlurEntry *)moBlurNodes.m_unk8[i] : 0;
        if (pEntry != 0) {
            if (pEntry->pMatCache != 0) {
                delete[] (PMat4 *)pEntry->pMatCache;
                pEntry->pMatCache = 0;
            }
            delete pEntry;
        }
    }
    if (moBlurNodes.m_unk8 != 0) {
        moBlurNodes.m_unk0 = 0;
        moBlurNodes.m_unk4 = 0;
    }
    memset(this, 0, 0x80);
    m_unk60 = 0;
    m_unk80 = 0;
    m_unk84 = 0;
    m_unkA0 = 0;
    m_unkA5 = 0;
}

// FUNCTION: 0x001C8DA0 Enable__11PMotionBlurFb
void PMotionBlur::Enable(bool value) {
    m_unkA4 = (unsigned char)value;
}

// DRAFT: 0x001C8DB0 Render__11PMotionBlurFv
// note: 226 words differ (size 0x3D4 vs 0x404); vScale's {1,1,1,0} initializer is @N at 0x249D40. First element read is sltu/beqz/b in the original: early-return epilogue 16 insns short, assert delay slot (nop vs lui a0), ramp arm order and register use, loop i/j in fp/s7/s6 not matched. Tried: fTime init above m_unkA4 test (238->228), if-form assert (same), m_unk8C operand order (same).
void PMotionBlur::Render() {
    PMotionBlurEntry *pEntry;
    float fTime;
    float fMid;
    float vBlend[4];
    int i;
    int nAge;
    int j;
    int nCount;

    fTime = 0.0f;
    if (m_unkA4 == 0) {
        gGfxEng.FadeFullScreenMotionBlur(0, 0);
        return;
    }
    ((moBlurNodes.m_unk0) ? (void)0 : CdsAssert("PMotionBlur.cpp", 0x91, "moBlurNodes.GetCount()"));
    pEntry = (moBlurNodes.m_unk0 != 0) ? (PMotionBlurEntry *)moBlurNodes.m_unk8[0] : 0;
    if (pEntry != 0) {
        fTime = ((PMNode *)pEntry->m_pSource)->GetFrameTime();
    }
    if (fTime < m_unk6C || !(fTime <= m_unk70)) {
        gGfxEng.FadeFullScreenMotionBlur(0, 10);
    } else if (m_unkA5 != 0) {
        gGfxEng.FadeFullScreenMotionBlur(m_unk68, 0);
        m_unkA5 = 0;
    }
    if (fTime >= m_unk0 && fTime <= m_unk4) {
        fMid = 0.5f * (m_unk0 + m_unk4);
        if (fTime < fMid) {
            fTime = m_unk8C * ((fTime - m_unk0) / (fMid - m_unk0));
        } else {
            fTime = m_unk8C - m_unk8C * ((fTime - fMid) / (m_unk4 - fMid));
        }
    }
    for (i = 0; i < m_unk8; i++) {
        nAge = m_unkA0 - ((int *)m_pad0C)[i];
        if (nAge < 0) {
            nAge += m_unk88;
        }
        if (m_unk60) {
            float vScale[4] = {1.0f, 1.0f, 1.0f, 0.0f};
            vScale[3] = fTime / 128.0f;
            sceVu0ScaleVector(vBlend, (float *)((char *)this + i * 16 + 0x20), vScale);
            gGfxEng.SetZBufferUpdate(false, (eGsContext)0);
            gGfxEng.BeginFxRender();
            gGfxEng.SetGlowSizeAndColor(0.6f, 0.6f, vBlend);
            gGfxEng.SetMaterial(m_unk64, vScale, true, 0x48, 0x50000);
        } else {
            gGfxEng.SetAmbientLight((float *)((char *)this + i * 16 + 0x20));
            gGfxEng.UpdateLights();
        }
        nCount = moBlurNodes.m_unk0;
        for (j = 0; j < nCount; j++) {
            pEntry = (j < moBlurNodes.m_unk0) ? (PMotionBlurEntry *)moBlurNodes.m_unk8[j] : 0;
            if (pEntry != 0) {
                gGfxEng.SetWorldMatrix((PMat4 *)((char *)pEntry->pMatCache + (nAge << 6)));
                if (m_unk60) {
                    gGfxEng.BeginVertexGlow();
                    ((PMesh *)pEntry->m_unk4)->RenderAllPolys();
                    EndVertexGlow__10PGfxEngineFv(&gGfxEng);
                } else {
                    gGfxEng.BeginMesh((eBoxIntersect)2);
                    ((PMesh *)pEntry->m_unk4)->Render((int)fTime, 0, false);
                    gGfxEng.m_unk154C80->EndMesh();
                }
            }
        }
        if (m_unk60) {
            gGfxEng.SetZBufferUpdate(true, (eGsContext)0);
        }
        gGfxEng.EndFxRender();
    }
}

// FUNCTION: 0x001C91C0 Update__11PMotionBlurFv
void PMotionBlur::Update() {
    char *pSrc;
    int nCount;
    int i;
    PMotionBlurEntry *pEntry;

    if (m_unkA4 != 0) {
        nCount = moBlurNodes.m_unk0;
        for (i = 0; i < nCount; i++) {
            pEntry = (i < moBlurNodes.m_unk0) ? (PMotionBlurEntry *)moBlurNodes.m_unk8[i] : 0;
            if (pEntry != 0) {
                pSrc = (char *)pEntry->m_pSource;
                char *pDst = (char *)pEntry->pMatCache + (m_unkA0 << 6);
                *(u_long128 *)(pDst + 0x00) = *(u_long128 *)(pSrc + 0x40);
                *(u_long128 *)(pDst + 0x10) = *(u_long128 *)(pSrc + 0x50);
                *(u_long128 *)(pDst + 0x20) = *(u_long128 *)(pSrc + 0x60);
                *(u_long128 *)(pDst + 0x30) = *(u_long128 *)(pSrc + 0x70);
            }
        }
        m_unkA0++;
        if (m_unkA0 < m_unk88) {
            return;
        }
        m_unkA0 = 0;
    }
}

// FUNCTION: 0x001C9280 Create__11PMotionBlurFP6PMNodeP6PMNodei
bool PMotionBlur::Create(PMNode *poSourceObj, PMNode *poBlurObj, int nCount) {
    if (poSourceObj == 0) {
        CdsAssert("PMotionBlur.cpp", 0x49, "poSourceObj");
    }
    if (poBlurObj == 0) {
        CdsAssert("PMotionBlur.cpp", 0x4A, "poBlurObj");
    }
    Reset();
    m_unk80 = poSourceObj;
    m_unk84 = poBlurObj;
    m_unk88 = nCount;
    m_unkA0 = 0;
    CreateBlurNodes(m_unk80, m_unk84);
    m_unkA4 = 0;
    return moBlurNodes.m_unk0 != 0;
}

// DRAFT: 0x001C9340 SetData__11PMotionBlurFP19tagMotionBlurParams
// note: 12 words differ, all register allocation (original i=t0 j=t1 k=t2 pSrc=a3 pEntry=a2; ours i=a2 pEntry=t2 k=t0 j=t1). Best order: nCount, i, pEntry, pSrc, k, j, pDst with pEntry/pSrc hoisted. Tried ~14 variants + 120 declaration permutations (best 12), block-scoped j/k/pDst (15), k as j*0x40 (18), pre-increment i (12), i init hoisted (12), nCount inline (22): declaration orders (14, 15, 20 words), block scoping, pDst placement, and a file-local GetMotionBlurEntry inline accessor (45 words, worse).
void PMotionBlur::SetData(tagMotionBlurParams *pData) {
    int nCount;
    int i;
    PMotionBlurEntry *pEntry;
    char *pSrc;
    int k;
    int j;
    char *pDst;

    if (pData == 0) {
        CdsAssert("PMotionBlur.cpp", 0x27, "pData");
    }
    if (pData->iNumBlurObjects >= 4) {
        CdsAssert("PMotionBlur.cpp", 0x28, "pData->iNumBlurObjects < MAX_BLUR_OBJECTS");
    }
    memcpy(this, pData, 0x80);
    m_unkA0 = 0;
    m_unkA4 = 1;
    m_unkA5 = 1;
    nCount = moBlurNodes.m_unk0;
    if (0 < nCount) {
        i = 0;
        do {
            pEntry = (i < moBlurNodes.m_unk0) ? (PMotionBlurEntry *)moBlurNodes.m_unk8[i] : 0;
            if (pEntry != 0) {
                pSrc = (char *)pEntry->m_pSource + 0x40;
                j = 0;
                k = 0;
                while (j < m_unk88) {
                    j++;
                    pDst = (char *)pEntry->pMatCache + k;
                    *(u_long128 *)(pDst + 0x00) = *(u_long128 *)(pSrc + 0x00);
                    k += 0x40;
                    *(u_long128 *)(pDst + 0x10) = *(u_long128 *)(pSrc + 0x10);
                    *(u_long128 *)(pDst + 0x20) = *(u_long128 *)(pSrc + 0x20);
                    *(u_long128 *)(pDst + 0x30) = *(u_long128 *)(pSrc + 0x30);
                }
            }
            i++;
        } while (i < nCount);
    }
}

// FUNCTION: 0x001C9480 __dt__11PMotionBlurFv
PMotionBlur::~PMotionBlur() {
    Reset();
}

// FUNCTION: 0x001C94E0 __ct__11PMotionBlurFv
PMotionBlur::PMotionBlur() {
    memset(this, 0, 0x80);
    m_unkA0 = 0;
    m_unk80 = 0;
    m_unk84 = 0;
    m_unk88 = 0;
    m_unkA4 = 0;
    m_unkA5 = 0;
    m_unk8C = 20.0f;
}
