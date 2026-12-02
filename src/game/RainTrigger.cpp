#include "types.h"
#include "Debug.h"
#include "RainTrigger.h"
#include "EntityManager.h"
#include "PParticleManager.h"
extern "C" void *memcpy(void *pDst, const void *pSrc, unsigned int nBytes);

// TODO(header): foreign declarations
extern "C" float Distance__7MathAPIFPA4_fPA4_f(float (*pA)[4], float (*pB)[4]); // MathAPI::Distance is non-static but the original passes no this
extern char gGfxEng[1504384]; // data symbol, no owning header

// FUNCTION: 0x001CD6A0 __dt__11RainTriggerFv
RainTrigger::~RainTrigger() {
}

// FUNCTION: 0x001CD700 GetClassName__11RainTriggerFv
const char *RainTrigger::GetClassName() {
    return "RainTrigger";
}

// FUNCTION: 0x001CD710 SetEditableVars__11RainTriggerFPc
void RainTrigger::SetEditableVars(char *pSrc) {
    memcpy((char *)this + 0x1B0, pSrc, 0x1C);
}

// FUNCTION: 0x001CD720 Execute__11RainTriggerFv
void RainTrigger::Execute()
{
    char *pAlt;
    char *pTarget;
    char *pPlayer;
    char *pSelf;
    PParticleManager *mgr;

    switch (m_unk20) {
    case -1:
        SetState(0);
        break;
    case 0: {
        if (m_unk1CC == 0) {
            pPlayer = (char *)EntityManager::mPlayerAPI;
            pAlt = *(char **)(pPlayer + 0x3C);
            pTarget = pPlayer + 0x190;
            if (pAlt != 0) {
                pTarget = pAlt + 0x80;
            }
            pSelf = (char *)m_unk190;
            pAlt = (char *)m_unk3C;
            if (pAlt != 0) {
                pSelf = pAlt + 0x80;
            }
            if (Distance__7MathAPIFPA4_fPA4_f((float (*)[4])pSelf, (float (*)[4])pTarget) <= m_unk1C8) {
                SetState(1);
            }
        }
        {
            char *pA;
            char *pP = (char *)EntityManager::mPlayerAPI;
            pA = *(char **)(pP + 0x3C);
            pTarget = pP + 0x190;
            if (pA != 0) {
                pTarget = pA + 0x80;
            }
        }
        pSelf = (char *)m_unk190;
        pAlt = (char *)m_unk3C;
        if (pAlt != 0) {
            pSelf = pAlt + 0x80;
        }
        if (!(Distance__7MathAPIFPA4_fPA4_f((float (*)[4])pSelf, (float (*)[4])pTarget) <= m_unk1C8)) {
            m_unk1CC = 0;
        }
        break;
    }
    case 1: {
        mgr = (PParticleManager *)(gGfxEng + 0x154F00);
        if (mgr == 0) {
            CdsAssert("RainTrigger.cpp", 0x2D, "apParticleMgr");
        }
        mgr->SetRainDensity(m_unk1B0, m_unk1B4 != 0);
        mgr->SetLightningDensity(m_unk1B8);
        m_unk1CC = 1;
        SetState(0);
        break;
    }
    case -2:
        break;
    }
}

// FUNCTION: 0x001CD880 __ct__11RainTriggerFv
RainTrigger::RainTrigger() : EntityBaseClass((LoadClass)2, 0) {
    m_unk1CC = 0;
}
