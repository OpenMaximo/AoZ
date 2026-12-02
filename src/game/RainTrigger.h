#ifndef RAINTRIGGER_H
#define RAINTRIGGER_H

#include "types.h"
#include "EntityBaseClass.h"

// EntityBaseClass occupies 0x000..0x18F; RainTrigger adds its fields from 0x190 on.
class RainTrigger : public EntityBaseClass {
public:
    RainTrigger();
    virtual ~RainTrigger();
    void Execute();
    const char *GetClassName();
    void SetEditableVars(char *);

    float m_unk190[4];          // 0x190 position (self-side Distance operand)
    char _pad1A0[0x1B0 - 0x1A0];
    float m_unk1B0;             // 0x1B0 rain density
    int m_unk1B4;               // 0x1B4 rain density flag
    float m_unk1B8;             // 0x1B8 lightning density
    char _pad1BC[0x1C8 - 0x1BC];
    float m_unk1C8;             // 0x1C8 trigger range
    unsigned char m_unk1CC;     // 0x1CC armed flag (set by case 1, cleared when out of range)
};

#endif
