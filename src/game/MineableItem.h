#ifndef MINEABLEITEM_H
#define MINEABLEITEM_H

#include "types.h"
#include "EntityBaseClass.h"

// EntityBaseClass occupies 0x000..0x18F; MineableItem adds its fields from 0x1B0 on.
class MineableItem : public EntityBaseClass {
public:
    MineableItem();
    virtual ~MineableItem();
    int OnHitEvent(EntityBaseClass *arg0, int arg1, unsigned int arg2, unsigned int arg3);
    void SetEditableVars(char *arg0);
    void Execute();
    const char *GetClassName();
    int GetTallyType();

    char _pad190[0x1B0 - 0x190];
    int m_unk1B0;               // 0x1B0 editable variable block (16 bytes copied by SetEditableVars)
    int m_unk1B4;               // 0x1B4
    int m_unk1B8;               // 0x1B8 editable time, zero disables the timer reset
    int m_unk1BC;               // 0x1BC timer sequence id
    unsigned int m_unk1C0;      // 0x1C0 hit counter, compared with 3 in OnHitEvent
    unsigned char m_unk1C4;     // 0x1C4 flag
    char _pad1C5[0x1C8 - 0x1C5];
    unsigned int m_unk1C8;      // 0x1C8 last hit type stored by OnHitEvent
};

#endif
