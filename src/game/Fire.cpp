// FLAGS: -str readonly
#include "types.h"
#include "Debug.h"
#include "Fire.h"
#include "TimerAPI.h"
#include "EntityManager.h"
#include "PMNode.h"
extern "C" void *memcpy(void *pDst, const void *pSrc, unsigned int nBytes);

// TODO(header): foreign declarations
// Data symbols with no owning file.
extern char gEng[105360];
extern unsigned int Fire_IdleSeq[18];
extern unsigned int Steam_IdleSeq[18];

// FUNCTION: 0x001B3F70 __dt__4FireFv
Fire::~Fire() {}

// FUNCTION: 0x001B3FD0 GetClassName__4FireFv
const char *Fire::GetClassName() {
    return "Fire";
}

// FUNCTION: 0x001B3FE0 SetEditableVars__4FireFPc
void Fire::SetEditableVars(char *pSrc) {
    memcpy((char *)this + 0x1B0, pSrc, 0xC);
}

// FUNCTION: 0x001B3FF0 OnAttackEvent__4FireFP15EntityBaseClassi
void Fire::OnAttackEvent(EntityBaseClass *arg0, int arg1) {
    if (m_unk1BC == 0) {
        m_unk1BC = EntityManager::mTimerAPI.CreateTimer(m_unk04, 1, false);
    }
}

// FUNCTION: 0x001B4040 OnTimerEvent__4FireFUi
void Fire::OnTimerEvent(unsigned int arg0) {
    if ((int)arg0 == m_unk1BC) {
        ResetCollisions();
        EntityManager::mTimerAPI.KillTimer(m_unk1BC);
        m_unk1BC = 0;
    }
}

// FUNCTION: 0x001B4090 Execute__4FireFv
void Fire::Execute() {
    switch (m_unk20) {
    case -1:
        CheckVariable(m_unk1B0, 3);
        SetState(0);
        m_unk1BC = 0;
        m_unk1C0 = 0;
        if (m_unk1B0 == 1 || m_unk1B0 == 2) {
            m_unk1C8 = PlaySound(0x97);
        }
        break;
    case 0:
        if (*((unsigned char *)this + 0xE9) != 0) { // 0xE9 is unnamed padding in EntityBaseClass.h
            unsigned int *seq;
            if (m_unk1B0 != 0) {
                seq = Steam_IdleSeq;
            } else {
                seq = Fire_IdleSeq;
            }
            PlaySequence(seq);
            if (m_unk1B0 == 1 || m_unk1B0 == 2) {
                StopSoundBySoundRef(m_unk1C8);
                m_unk1C8 = PlaySound(0xAF);
            }
            PMNode *node = (PMNode *)m_unk3C;
            if (node != 0) {
                node->SetAnimLoopCount(m_unk1B4, true);
                if (m_unk1B0 == 2) {
                    PMNode *found = node->Find(0xA4293D97U);
                    if (found == 0) {
                        CdsAssert("Fire.cpp", 0x4F, "pConeNode");
                    }
                    *(int *)((char *)found + 0x2C) = 0;
                    return;
                }
            }
        } else if ((m_unk160 != 0) ^ 1) {
            m_unk1C4 = 60.0f * m_unk1B8;
            SetState(1);
            if (m_unk1B0 == 1 || m_unk1B0 == 2) {
                StopSoundBySoundRef(m_unk1C8);
                m_unk1C8 = PlaySound(0x97);
                return;
            }
        }
        break;
    case 1:
        m_unk1C4 = m_unk1C4 - *(float *)&gEng[0x1E8];
        if (m_unk1C4 <= 0.0f) {
            SetState(0);
        }
        break;
    case -2:
        break;
    }
}

// FUNCTION: 0x001B4290 __ct__4FireFv
Fire::Fire() : EntityBaseClass((LoadClass)5, 0) {
    m_unk1BC = 0;
    m_unk10C = 0x02000108;
}
