#ifndef REVERSIBLEANIMTRIGGER_H
#define REVERSIBLEANIMTRIGGER_H

#include "types.h"

#include "EntityBaseClass.h"

// EntityBaseClass occupies 0x000..0x18F; ReversibleAnimTrigger adds its fields from 0x1B0 on.
class PMNode;

class ReversibleAnimTrigger : public EntityBaseClass {
public:
    ReversibleAnimTrigger();
    virtual ~ReversibleAnimTrigger();
    void Execute();
    void OnTouchEvent(EntityBaseClass *arg0);
    int OnHitEvent(EntityBaseClass *arg0, int arg1, unsigned int arg2, unsigned int arg3);
    void OnTimerEvent(unsigned int arg0);
    void SetEditableVars(char *pVars);
    void CheckForSound(PMNode *pNode);
    const char *GetClassName();

    char _pad190[0x1B0 - 0x190];
    int m_unk1B0;               // 0x1B0 copied from SetEditableVars arg (0x24 bytes)
    int m_unk1B4;               // 0x1B4 state selector read by OnHitEvent
    int m_unk1B8;               // 0x1B8 index into AnimTable
    int m_unk1BC;               // 0x1BC linked animation node id
    int m_unk1C0;               // 0x1C0 cutscene id started by Execute
    int m_unk1C4;               // 0x1C4 camera cutscene id
    int m_unk1C8;               // 0x1C8 timer duration
    float m_unk1CC;             // 0x1CC end frame (must be >= 0)
    float m_unk1D0;             // 0x1D0 rise speed (must be > 0)
    PMNode *m_unk1D4;           // 0x1D4 linked PMNode
    float m_unk1D8;             // 0x1D8 initialised to 0.5f
    float m_unk1DC;             // 0x1DC initialised to 0.5f
    int m_unk1E0;               // 0x1E0
    unsigned char m_unk1E4;     // 0x1E4 enabled flag (initialised to 1)
    unsigned char m_unk1E5;     // 0x1E5 initialised to 1
    unsigned char m_unk1E6;     // 0x1E6
    unsigned char m_unk1E7;     // 0x1E7
    int m_unk1E8;               // 0x1E8
};

#endif
