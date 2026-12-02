// FLAGS: -str readonly
#include "types.h"
#include "Debug.h"
#include "Rain.h"
#include "PParticleManager.h"
extern "C" void *memcpy(void *pDst, const void *pSrc, unsigned int nBytes); // libc/SDK, no game owner

// TODO(header): foreign declarations
extern char gGfxEng[1504384]; // data symbol, no owning header

#define CDS_ASSERT(line, cond) ((cond) ? (void)0 : CdsAssert("Rain.cpp", line, #cond))

// FUNCTION: 0x001CD4B0 OutputDebug__4RainFv
void Rain::OutputDebug() {
}

// FUNCTION: 0x001CD4C0 GetClassName__4RainFv
const char *Rain::GetClassName() {
    return "Rain";
}

// FUNCTION: 0x001CD4D0 SetEditableVars__4RainFPc
void Rain::SetEditableVars(char *pSrc) {
    memcpy((char *)this + 0x1B0, pSrc, 0x8);
}

// FUNCTION: 0x001CD4E0 Execute__4RainFv
void Rain::Execute() {
    switch (m_unk20) {
    case -1: {
        PParticleManager *apParticleMgr = (PParticleManager *)(gGfxEng + 0x154F00);
        CDS_ASSERT(0x22, apParticleMgr);
        apParticleMgr->CreateRain(m_unk1B0);
        apParticleMgr->SetLightningDensity(m_unk1B4);
        SetState(0);
        break;
    }
    case 0:
        break;
    case -2: {
        PParticleManager *apParticleMgr = (PParticleManager *)(gGfxEng + 0x154F00);
        CDS_ASSERT(0x30, apParticleMgr);
        apParticleMgr->DestroyRain();
        break;
    }
    }
}

// FUNCTION: 0x001CD5B0 __dt__4RainFv
Rain::~Rain() {
    PParticleManager *apParticleMgr = (PParticleManager *)(gGfxEng + 0x154F00);
    CDS_ASSERT(0x12, apParticleMgr);
    apParticleMgr->DestroyRain();
}

// FUNCTION: 0x001CD650 __ct__4RainFv
Rain::Rain() : EntityBaseClass((LoadClass)5, 0) { EnableSleep(false, false); }
