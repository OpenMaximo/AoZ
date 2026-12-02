#ifndef ANIMTRIGGERONDEATH_H
#define ANIMTRIGGERONDEATH_H

#include "types.h"
#include "EntityBaseClass.h"

class AnimTriggerOnDeath : public EntityBaseClass {
public:
    AnimTriggerOnDeath();
    virtual ~AnimTriggerOnDeath();
    void SetEditableVars(char *pVars);
    int CheckValidAnimID();
    void Execute();
    const char *GetClassName();

    char _pad190[0x20];
    int m_unk1B0;               // 0x1B0 anim ID; SetEditableVars copies 0x18 bytes from here
    unsigned int m_unk1B4;      // 0x1B4 instance checked by InstanceIsValid
    unsigned int m_unk1B8;      // 0x1B8 instance checked by InstanceIsValid
    unsigned int m_unk1BC;      // 0x1BC instance checked by InstanceIsValid
    unsigned int m_unk1C0;      // 0x1C0 instance checked by InstanceIsValid
    unsigned int m_unk1C4;      // 0x1C4 instance id looked up by GetPtrToInstance
};

#endif
