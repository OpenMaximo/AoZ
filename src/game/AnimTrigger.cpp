// FLAGS: -str readonly
#include "types.h"
#include "Debug.h"
#include "AnimTrigger.h"
#include "PArray.h"
#include "EntityBaseClass.h"
#include "EntityManager.h"
#include "TriggerSystem.h"
extern "C" void *memcpy(void *pDst, const void *pSrc, unsigned int nBytes);

#define CDS_ASSERT(line, cond) ((cond) ? (void)0 : CdsAssert("AnimTrigger.cpp", line, #cond))

// FUNCTION: 0x001B0510 __dt__11AnimTriggerFv
AnimTrigger::~AnimTrigger() {
}

// FUNCTION: 0x001B0570 GetClassName__11AnimTriggerFv
const char *AnimTrigger::GetClassName() {
    return "Anim Trigger";
}

// FUNCTION: 0x001B0580 NeedsToBeWoken__11AnimTriggerFv
int AnimTrigger::NeedsToBeWoken() {
    return *(int *)((char *)this + 0x208);
}

// FUNCTION: 0x001B0590 GetWokenVarPos__11AnimTriggerFv
int AnimTrigger::GetWokenVarPos() {
    return 19;
}

// FUNCTION: 0x001B05A0 SetEditableVars__11AnimTriggerFPc
void AnimTrigger::SetEditableVars(char *pSrc) {
    memcpy((char *)this + 0x1B0, pSrc, 0x5C);
}

// FUNCTION: 0x001B05B0 Execute__11AnimTriggerFv
void AnimTrigger::Execute()
{
    TriggerSystem *pTrg;

    switch (m_unk20) {
    case -1:
        pTrg = new TriggerSystem(
            m_unk04, m_unk3C ? (float (*)[4])(m_unk3C + 0x80) : (float (*)[4])m_unk190,
            m_unk1B4, (short)m_unk1B8, (m_unk1B8 >= 0) ? false : true, (short)m_unk1BC, m_unk1B0,
            m_unk1D4 != 0, m_unk1F8, m_unk1FC, m_unk1D8, m_unk1DC, m_unk1E0,
            m_unk1E8, m_unk1EC, m_unk1F0, m_unk1E4, m_unk1F4, m_unk200 != 0,
            m_unk204 != 0);
        CDS_ASSERT(0x2B, pTrg);
        if (m_unk1D0 != 0) {
            pTrg->m_unkA = (signed char)m_unk1D0;
        }
        ((PArray *)&mpEntMgr->m_unk5B60)->Add(pTrg);
        SetState(-2);
    }
}

// FUNCTION: 0x001B0710 __ct__11AnimTriggerFv
AnimTrigger::AnimTrigger() : EntityBaseClass((LoadClass)4, 0) {
}
