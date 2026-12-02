#ifndef FIRE_H
#define FIRE_H

#include "types.h"
#include "EntityBaseClass.h"

class PMNode;

// Fire derives from EntityBaseClass; the base occupies 0x000..0x18F. Inherited members used by
// Fire.cpp: m_unk04 (timer id source), m_unk20 (state), m_unk3C (PMNode), m_unk10C, m_unk160.
class Fire : public EntityBaseClass {
public:
    Fire();
    virtual ~Fire();
    virtual void OnAttackEvent(EntityBaseClass *arg0, int arg1);
    virtual void OnTimerEvent(unsigned int arg0);
    virtual void Execute();
    virtual void SetEditableVars(char *);
    virtual const char *GetClassName();

    char _pad190[0x20];
    int m_unk1B0;               // 0x1B0 mode
    int m_unk1B4;               // 0x1B4 anim loop count
    float m_unk1B8;             // 0x1B8
    int m_unk1BC;               // 0x1BC timer sequence id
    int m_unk1C0;               // 0x1C0
    float m_unk1C4;             // 0x1C4
    int m_unk1C8;               // 0x1C8 sound reference
};

#endif
