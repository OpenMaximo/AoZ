#include "types.h"
#include "Debug.h"
#include "BlowingLeaves.h"
#include "PParticleManager.h"
extern "C" void *memcpy(void *pDst, const void *pSrc, unsigned int nBytes); // libc/SDK, no game owner

// TODO(header): foreign declarations
extern char gGfxEng[1504384]; // data symbol, no owning header

// FUNCTION: 0x001FCE40 OutputDebug__13BlowingLeavesFv
void BlowingLeaves::OutputDebug() {
}

// FUNCTION: 0x001FCE50 GetClassName__13BlowingLeavesFv
const char *BlowingLeaves::GetClassName() {
    return "BlowingLeaves";
}

// FUNCTION: 0x001FCE60 NeedsToBeWoken__13BlowingLeavesFv
int BlowingLeaves::NeedsToBeWoken() {
    return m_unk1EC;
}

// FUNCTION: 0x001FCE70 SetEditableVars__13BlowingLeavesFPc
void BlowingLeaves::SetEditableVars(char *pSrc) {
    memcpy(&m_unk1B0, pSrc, 0x40);
}

// FUNCTION: 0x001FCE80 Execute__13BlowingLeavesFv
void BlowingLeaves::Execute() {
    switch (m_unk20) {
    case -1: {
        PParticleManager *apParticleMgr = (PParticleManager *)(gGfxEng + 0x154F00);
        if (apParticleMgr == 0) {
            CdsAssert("BlowingLeaves.cpp", 0x25, "apParticleMgr");
        }
        float vecA[4] = {0.0f, 5.0f, 0.0f, 1.0f};
        float vecB[3];
        float vecC[3];
        vecB[0] = m_unk1CC[0];
        vecB[1] = m_unk1CC[1];
        vecB[2] = m_unk1CC[2];
        vecC[0] = m_unk1DC[0];
        vecC[1] = m_unk1DC[1];
        vecC[2] = m_unk1DC[2];
        float fRate = m_unk1B4;
        float lim = (fRate < 100.0f) ? fRate : 100.0f;
        if (lim > 0.0f) {
            fRate = (fRate < 100.0f) ? fRate : 100.0f;
        } else {
            fRate = 0.0f;
        }
        fRate /= 100.0f;
        m_unk1F0 = (unsigned int)apParticleMgr->CreateBlowingLeaves(vecA, vecB, vecC, m_unk1B0, fRate, m_unk1B8 != 0);
        SetState(0);
        break;
    }
    case 0:
        break;
    case -2: {
        PParticleManager *apParticleMgr = (PParticleManager *)(gGfxEng + 0x154F00);
        if (apParticleMgr == 0) {
            CdsAssert("BlowingLeaves.cpp", 0x42, "apParticleMgr");
        }
        apParticleMgr->Destroy(m_unk1F0);
        m_unk1F0 = 0;
        break;
    }
    }
}

// FUNCTION: 0x001FD020 __dt__13BlowingLeavesFv
BlowingLeaves::~BlowingLeaves() {
    if (m_unk1F0 != 0) {
        PParticleManager *apParticleMgr = (PParticleManager *)(gGfxEng + 0x154F00);
        if (apParticleMgr == 0) {
            CdsAssert("BlowingLeaves.cpp", 0x14, "apParticleMgr");
        }
        apParticleMgr->Destroy(m_unk1F0);
        m_unk1F0 = 0;
    }
}

// FUNCTION: 0x001FD0D0 __ct__13BlowingLeavesFv
BlowingLeaves::BlowingLeaves() : EntityBaseClass((LoadClass)5, 0) {
    EnableSleep(false, false);
    m_unk1F0 = 0;
}
