// FLAGS: -str readonly
#include "PGasTexture.h"
#include "Debug.h"
#include "PArray.h"
#include "PParticleSystem.h"

#include "PParticleGas.h"
#include "PParticleManager.h"
#include "PParticleTexture.h"
extern "C" void *memset(void *pDst, int nValue, unsigned int nSize);
extern char gGfxEng[1504384]; // data symbol, no owning header

struct tagParticleGasParams {
    int m_unk0;
    int m_unk4;
    int m_unk8;
    float m_unkC;
    float m_unk10;
    float m_unk14;
    float m_unk18;
    float m_unk1C;
    float m_unk20;
    float m_unk24;
    float m_unk28;
    float m_unk2C;
    float m_unk30;
    float m_unk34;
    float m_unk38;
    float m_unk3C;
    float m_unk40;
    int m_unk44;
    float m_unk48;
    char _pad4C[0x24];
};

class PGasParticleView {
public:
    virtual void Slot08();
    virtual void Slot0C();
    virtual void Render();
    virtual void ModifyPosition();
    virtual void FrustrumTest();
    virtual void FadeAndDie(unsigned int nUnused);  // 0x1C
    virtual void Start();                           // 0x20
};

// FUNCTION: 0x001EF530 Reset__11PGasTextureFv
void PGasTexture::Reset()
{
    if (mpGasFx1 != 0) {
        delete mpGasFx1;
        mpGasFx1 = 0;
    }
    if (mpGasFx2 != 0) {
        delete mpGasFx2;
        mpGasFx2 = 0;
    }
    m_unk0 = 0;
    m_unk10.Reset();
}

// FUNCTION: 0x001EF5B0 Update__11PGasTextureFv
void PGasTexture::Update()
{
    if (!m_unk0 || !mpGasFx1 || !mpGasFx2) {
        return;
    }
    m_unk10.Update(1.0f);
}

// FUNCTION: 0x001EF600 Init__11PGasTextureFP24tagProceduralTextureDataP6PArray
int PGasTexture::Init(struct tagProceduralTextureData *pData, PArray *poTextureHandles)
{
    int nIndex;
    int nResult;
    int nSlot;

    if (pData == 0) {
        CdsAssert("PGasTexture.cpp", 0x5C, "pData");
    }
    if (poTextureHandles == 0) {
        CdsAssert("PGasTexture.cpp", 0x5D, "poTextureHandles");
    }
    nSlot = *(int *)((char *)pData + 0x20);
    nResult = 1;
    if (nSlot > 0) {
        nIndex = 0;
        if ((unsigned int)nSlot < poTextureHandles->m_unk0) {
            nIndex = (int)poTextureHandles->m_unk8[nSlot];
        }
        nResult = Init(nIndex);
    }
    return nResult;
}

// FUNCTION: 0x001EF6B0 Init__11PGasTextureFi
int PGasTexture::Init(int nIndex)
{
    PParticleGas *pGas;
    int hTexture;
    tagParticleGasParams params;

    m_unk0 = nIndex;
    if (m_unk0 != 0) {
        memset(&params, 0, 0x70);
        hTexture = ((PParticleManager *)(gGfxEng + 0x154F00))->GetFxTexture(0x84000006U);
        params.m_unk0 = 0;
        params.m_unk4 = 0;
        params.m_unk8 = 0;
        params.m_unkC = 1.0f;
        params.m_unk10 = 2.25f;
        params.m_unk14 = 2.25f;
        params.m_unk18 = 2.25f;
        params.m_unk1C = 1.0f;
        params.m_unk20 = 130.0f;
        params.m_unk24 = 130.0f;
        params.m_unk28 = 130.0f;
        params.m_unk2C = 55.0f;
        params.m_unk30 = 0.5f;
        params.m_unk44 = 80;
        params.m_unk38 = 0.8f;
        params.m_unk3C = 1.25f;
        params.m_unk40 = 1.75f;
        params.m_unk34 = 0.4f;
        params.m_unk48 = 1.0f;

        pGas = new PParticleGas;
        mpGasFx1 = (PGasTextureHandle *)pGas;
        ((void)((mpGasFx1) ? (void)0 : CdsAssert("PGasTexture.cpp", 0x3A, "mpGasFx1")));
        ((PParticleGas *)mpGasFx1)->Create(&params, 0.0f, 0.0f, 0.0f);
        ((PParticleSystem *)mpGasFx1)->m_unk10 = hTexture;
        ((PParticleSystem *)mpGasFx1)->m_unk30 = 0x48;
        ((PGasParticleView *)mpGasFx1)->Start();

        params.m_unk0 = 0;
        params.m_unk4 = 0;
        params.m_unk8 = 0;
        params.m_unkC = 1.0f;
        params.m_unk10 = 2.25f;
        params.m_unk14 = 2.25f;
        params.m_unk18 = 2.25f;
        params.m_unk1C = 1.0f;
        params.m_unk20 = 130.0f;
        params.m_unk24 = 130.0f;
        params.m_unk28 = 130.0f;
        params.m_unk2C = 35.0f;
        params.m_unk30 = 0.1f;
        params.m_unk44 = 80;
        params.m_unk38 = 0.4f;
        params.m_unk3C = 1.25f;
        params.m_unk40 = 1.75f;
        params.m_unk34 = 0.8f;
        params.m_unk48 = 1.0f;

        pGas = new PParticleGas;
        mpGasFx2 = (PGasTextureHandle *)pGas;
        ((void)((mpGasFx2) ? (void)0 : CdsAssert("PGasTexture.cpp", 0x4D, "mpGasFx2")));
        ((PParticleGas *)mpGasFx2)->Create(&params, 0.0f, 0.0f, 0.0f);
        ((PParticleSystem *)mpGasFx2)->m_unk10 = hTexture;
        ((PParticleSystem *)mpGasFx2)->m_unk30 = 0x48;
        ((PGasParticleView *)mpGasFx2)->Start();

        m_unk10.Init(m_unk0, (PParticleSystem *)mpGasFx1, (PParticleSystem *)mpGasFx2, true);
    }
    return 1;
}

// FUNCTION: 0x001EF9D0 __dt__11PGasTextureFv
PGasTexture::~PGasTexture()
{
    Reset();
}

// FUNCTION: 0x001EFA30 __ct__11PGasTextureFv
PGasTexture::PGasTexture()
{
    m_unk0 = 0;
    mpGasFx1 = 0;
    mpGasFx2 = 0;
}
