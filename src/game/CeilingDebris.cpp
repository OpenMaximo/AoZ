#include "types.h"
#include "Debug.h"
#include "CeilingDebris.h"
extern "C" void *memcpy(void *pDst, const void *pSrc, unsigned int nBytes);

// TODO(header): foreign declarations
// Data symbols with no owning file.
extern unsigned int ChurchCeilingDebris_FallSeq[16];
extern unsigned int DeadseaCeilingDebris_FallSeq[16];

#define CDS_ASSERT(line, cond) ((cond) ? (void)0 : CdsAssert("CeilingDebris.cpp", line, #cond))

// FUNCTION: 0x0020F7C0 __dt__13CeilingDebrisFv
CeilingDebris::~CeilingDebris() {
}

// FUNCTION: 0x0020F820 GetClassName__13CeilingDebrisFv
const char *CeilingDebris::GetClassName() {
    return "CeilingDebris";
}

// FUNCTION: 0x0020F830 SetEditableVars__13CeilingDebrisFPc
void CeilingDebris::SetEditableVars(char *pSrc) {
    memcpy((char *)this + 0x1B0, pSrc, 0x8);
}

// FUNCTION: 0x0020F840 Execute__13CeilingDebrisFv
void CeilingDebris::Execute() {
    switch (m_unk20) {
    case -1: {
        void *pInst = InstanceIsValid(m_unk1B4);
        if (m_unk1B4 == 0) {
            SetState(-2);
            return;
        }
        if (pInst == 0) {
            return;
        }
        if (*(int *)((char *)pInst + 0x20) <= -1) {
            return;
        }
        SetState(0);
        break;
    }
    case 0:
        if (*((unsigned char *)this + 0xE9) != 0) { // 0xE9 is unnamed padding in EntityBaseClass.h
            switch (m_unk1B0) {
            case 0:
                PlaySequence(ChurchCeilingDebris_FallSeq);
                break;
            case 1:
                PlaySequence(DeadseaCeilingDebris_FallSeq);
                break;
            default:
                ((!m_unk1B0) ? (void)0 : CdsAssert("CeilingDebris.cpp", 0x41, "!mEVars.m_iDebrisType"));
                break;
            }
        } else if ((m_unk160 != 0) ^ 1) {
            SetState(-2);
        }
        break;
    case -2:
        break;
    }
}

// FUNCTION: 0x0020F970 __ct__13CeilingDebrisFv
CeilingDebris::CeilingDebris() : EntityBaseClass((EntityBaseClass::LoadClass)2, 0) {
}
