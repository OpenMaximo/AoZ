// FLAGS: -str readonly
#include "types.h"
#include "Debug.h"
#include "PParticleTexture.h"
#include "PGfxEngine.h"
#include "PTextureManager.h"
#include "PMat4.h"
#include "PDisplayList.h"
#include "GsUtils.h"

// SDK/libc and data with no owning file
extern "C" void *memset(void *pDst, int nValue, unsigned int nSize);
extern "C" void sceVu0UnitMatrix(float *pMatrix);
extern char gGfxEng[1504384];

// Virtual numbers follow PParticleSystem's vtable: Start is slot 0x20, virtual number 6.
class PParticleSystemView {
public:
    virtual ~PParticleSystemView();
    virtual void Slot1(float fStep);
    virtual void Render();
    virtual void ModifyPosition(void *pMatrix);
    virtual void FrustrumTest(void *pFrustrum, float fA, float fB, float fC);
    virtual void FadeAndDie(unsigned int nFlags);
    virtual void Start();
};

// DRAFT: 0x001EFA70 InitGsRegs__16PParticleTextureFib
// note: stores and asserts follow the asm; bit-field expression shapes not yet matched.
void PParticleTexture::InitGsRegs(int nIndex, bool bFlag) {
    if (nIndex == 0) {
        CdsAssert("PParticleTexture.cpp", 0xD6, "hTargetTexture");
    }
    int nHandle = *(int *)(gGfxEng + 0x16D408);
    char *pEnv = (char *)((PTextureManager *)(gGfxEng + 0x154C90))->GetTexEnv(nHandle ? nHandle : nIndex);
    if (pEnv == 0) {
        CdsAssert("PParticleTexture.cpp", 0xDA, "apTargetTexEnv");
    }
    int nAddr = GsGetTexByteAddr((tagGsTextureEnvironment *)pEnv);
    long long nQ = *(long long *)(pEnv + 0x30);
    int nS1 = 1 << ((unsigned long long)((long long)*(unsigned char *)(pEnv + 0x33) << 58) >> 60);
    int nS2 = 1 << ((unsigned long long)(nQ << 30) >> 60);
    int nV = nAddr >> 13;
    if (nAddr < 0) {
        nV = (nAddr + 0x1FFF) >> 13;
    }
    *(long long *)(m_unk10 + 0x0) = (((unsigned long long)((long long)*(unsigned short *)(pEnv + 0x32) << 0x36) >> 0x3A) << 0x18)
        | ((long long)nV) | ((((unsigned long long)(nQ << 0x2C)) >> 0x3A) << 0x10);
    *(long long *)(m_unk10 + 0x8) = 0x4C;
    *(long long *)(m_unk10 + 0x10) = ((long long)(0x800 - (nS1 >> 1)) * 0x10) | (((long long)(0x800 - (nS2 >> 1)) * 0x10) << 0x20);
    *(long long *)(m_unk10 + 0x18) = 0x18;
    *(long long *)(m_unk10 + 0x20) = ((long long)(nS1 - 1) << 0x10) | ((long long)(nS2 - 1) << 0x30);
    *(long long *)(m_unk10 + 0x28) = 0x40;
    int nX = *(int *)(gGfxEng + 0x158E04);
    long long nSat = (long long)((nX << 13) >> 13);
    if (nX & 0x40000) {
        nSat = (long long)((nX << 13) + 0x1FFF) >> 13;
    }
    *(long long *)(m_unk10 + 0x30) = ((long long)(int)nSat) | ((long long)*(short *)(gGfxEng + 0x158E02) << 0x18) | (1LL << 0x20);
    *(long long *)(m_unk10 + 0x38) = 0x4E;
    *(long long *)(m_unk10 + 0x40) = bFlag ? 0 : 1;
    *(long long *)(m_unk10 + 0x48) = 0x4A;
    m_unk4C0 = GsInitClearPacket((tagGsClearSprites *)_pad60, nS1, nS2, 0, 0, 0, 0, 0);
    if (bFlag) {
        m_unk4C4 = (void *)GsCreateMoveRG2BAPacket(nAddr, nS1, nS2,
            (int)((unsigned long long)((long long)*(unsigned char *)(pEnv + 0x33) << 0x3A) >> 0x3C),
            (int)((unsigned long long)(*(long long *)(pEnv + 0x30) << 0x1E) >> 0x3C),
            *(int *)_pad4C8);
    }
}

// FUNCTION: 0x001EFCE0 Reset__16PParticleTextureFv
void PParticleTexture::Reset() {
    m_unk0 = 0;
    m_unk550 = 0;
    m_unk554 = 0;
    memset(m_unk10, 0, 0x50);
    m_unk4C0 = 0;
    if (m_unk4C4 != 0) {
        delete[] (char *)m_unk4C4;
        m_unk4C4 = 0;
    }
}

// DRAFT: 0x001EFD40 Update__16PParticleTextureFf
// note: DIFF 180 words; only 18 of 198 words match. MWCC hoists the BeginFxRender `lui a0` into the first bnez delay slot (original keeps a nop there). Tried: runtime gGfxEng+0x154C80 for the first SetGsRegisters (197, worse); goto body with one or two early-return branches (180, size 0x2F4 vs 0x318); plain early return (180). aPacket table copy (original ld/sd through t2..t7) not matched.
void PParticleTexture::Update(float fStep) {
    PParticleMatrix sp50;
    PParticleMatrix sp90;
    long long aPacket[12];
    void *pEnv0 = 0;
    void *pEnv1 = 0;

    if (m_unk0 == 0) {
        return;
    }
    if (m_unk550 != 0 || m_unk554 != 0) {
        ((PGfxEngine *)gGfxEng)->BeginFxRender();
        ((PDisplayList *)(*(void **)(gGfxEng + 0x154C80)))->SetGsRegisters((u_long128 *)m_unk10, 5);
        ((PDisplayList *)(*(void **)(gGfxEng + 0x154C80)))->SendGsPacket(_pad60, m_unk4C0, true);
        sceVu0CopyMatrix((float (*)[4])&sp50, (float (*)[4])(gGfxEng + 0x16D380));
        sceVu0CopyMatrix((float (*)[4])&sp90, (float (*)[4])(gGfxEng + 0x16D3C0));
        ((PGfxEngine *)gGfxEng)->SetScreenMatrix((PMat4 *)&m_unk510);
        ((PGfxEngine *)gGfxEng)->SetViewMatrix((PMat4 *)&m_unk4D0);
        ((PGfxEngine *)gGfxEng)->SetClipMatrix((PMat4 *)(char *)((int)gGfxEng + 0x16D340));
        if (m_unk550 != 0) {
            ((PParticleSystemView *)m_unk550)->Slot1(fStep);
            int nHandle = *(int *)(gGfxEng + 0x16D408);
            pEnv0 = ((PTextureManager *)(gGfxEng + 0x154C90))->GetTexEnv(nHandle ? nHandle : *(int *)((char *)m_unk550 + 0x10));
            GsSetTCC((tagGsTextureEnvironment *)pEnv0, false);
            ((PParticleSystemView *)m_unk550)->Render();
        }
        if (m_unk554 != 0) {
            ((PParticleSystemView *)m_unk554)->Slot1(fStep);
            int nHandle = *(int *)(gGfxEng + 0x16D408);
            pEnv1 = ((PTextureManager *)(gGfxEng + 0x154C90))->GetTexEnv(nHandle ? nHandle : *(int *)((char *)m_unk554 + 0x10));
            GsSetTCC((tagGsTextureEnvironment *)pEnv1, false);
            ((PParticleSystemView *)m_unk554)->Render();
        }
        if (m_unk4C4 != 0) {
            ((PDisplayList *)(*(void **)(gGfxEng + 0x154C80)))->SendGsPacket(m_unk4C4, *(int *)_pad4C8, false);
        }
        {
            char *pTable;
            if (*(int *)(gGfxEng + 0x158DE0) & 1) {
                pTable = gGfxEng + 0x158C10;
            } else {
                pTable = gGfxEng + 0x158D00;
            }
            aPacket[0] = 1;
            aPacket[1] = 0x3F;
            aPacket[2] = *(long long *)(pTable + 0x0);
            aPacket[3] = 0x4C;
            aPacket[4] = *(long long *)(pTable + 0x20);
            aPacket[5] = 0x18;
            aPacket[6] = *(long long *)(pTable + 0x30);
            aPacket[7] = 0x40;
            aPacket[8] = *(long long *)(pTable + 0x10);
            aPacket[9] = 0x4E;
            aPacket[10] = 0;
            aPacket[11] = 0x4A;
        }
        ((PDisplayList *)(*(void **)(gGfxEng + 0x154C80)))->SetGsRegisters((u_long128 *)aPacket, 6);
        ((PGfxEngine *)gGfxEng)->EndFxRender();
        ((PGfxEngine *)gGfxEng)->SetScreenMatrix((PMat4 *)&sp90);
        ((PGfxEngine *)gGfxEng)->SetViewMatrix((PMat4 *)&sp50);
        ((PGfxEngine *)gGfxEng)->SetClipMatrix((PMat4 *)(gGfxEng + 0x16D340));
        if (pEnv0 != 0) {
            GsSetTCC((tagGsTextureEnvironment *)pEnv0, true);
        }
        if (pEnv1 != 0) {
            GsSetTCC((tagGsTextureEnvironment *)pEnv1, true);
        }
    }
}

// DRAFT: 0x001F0060 Init__16PParticleTextureFiP15PParticleSystemP15PParticleSystemb
// note: 7 words differ under rbit (5000.0f built in v0 not v1, sw/mtc1 order near 0x1D4). Matched only by file size under the old per-run Wine prefix (ad60830); rbit's fixed prefix ignores size (scanned +0..+1600).
int PParticleTexture::Init(int nIndex, PParticleSystem *pSystemA, PParticleSystem *pSystemB, bool bFlag) {
    if (nIndex == 0 || (pSystemA == 0 && pSystemB == 0)) {
        return 0;
    }
    m_unk0 = nIndex;
    m_unk550 = pSystemA;
    m_unk554 = pSystemB;
    m_unk558 = bFlag;
    if (m_unk550 != 0) {
        ((PParticleSystemView *)m_unk550)->Start();
    }
    if (m_unk554 != 0) {
        ((PParticleSystemView *)m_unk554)->Start();
    }
    InitGsRegs(m_unk0, m_unk558);
    int nHandle = *(int *)(gGfxEng + 0x16D408);
    int nTexIndex = m_unk0;
    char *pEnv = (char *)((PTextureManager *)(gGfxEng + 0x154C90))->GetTexEnv(nHandle ? nHandle : nTexIndex);
    if (pEnv == 0) {
        CdsAssert("PParticleTexture.cpp", 50, "apTexEnv");
    }
    if (!m_unk558) {
        GsSetTCC((tagGsTextureEnvironment *)pEnv, false);
    }
    int nSize = 1 << ((unsigned long long)((long long)*(unsigned char *)(pEnv + 0x33) << 58) >> 60);
    float fScale = 0.0f;
    switch (nSize) {
    case 0x200:
        fScale = -7.0f;
        break;
    case 0x100:
        fScale = -13.25f;
        break;
    case 0x80:
        fScale = -25.0f;
        break;
    case 0x40:
        fScale = -50.0f;
        break;
    case 0x20:
        fScale = -100.0f;
        break;
    }
    float aView[4] = {0.0f, 0.0f, 1.0f, 1.0f};
    float aUp[4] = {0.0f, -1.0f, 0.0f, 1.0f};
    float aEye[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    aEye[2] = fScale;
    ((PMat4 *)(&m_unk4D0))->MakeViewMatrix(aEye, aView, aUp);
    float fFar = 5000.0f;
    ((PMat4 *)(&m_unk510))->MakeScreenMatrix(360.0f, 1.0f, 1.0f, 2048.0f, 2048.0f, 128.0f, 16777216.0f, 1.0f, fFar);
    return 1;
}

// FUNCTION: 0x001F0280 __dt__16PParticleTextureFv
PParticleTexture::~PParticleTexture() {
    Reset();
}

// FUNCTION: 0x001F02E0 __ct__16PParticleTextureFv
PParticleTexture::PParticleTexture() {
    sceVu0UnitMatrix((float *)&m_unk4D0);
    sceVu0UnitMatrix((float *)&m_unk510);
    m_unk4C4 = 0;
    Reset();
}

