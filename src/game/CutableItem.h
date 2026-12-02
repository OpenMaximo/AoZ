#ifndef CUTABLEITEM_H
#define CUTABLEITEM_H

#include "types.h"
#include "EntityBaseClass.h"

// CutableItem entity. EntityBaseClass occupies 0x000..0x18F; only the fields read
// by the recovered functions are named.
class CutableItem : public EntityBaseClass {
public:
    CutableItem();
    virtual ~CutableItem();
    virtual void Execute();
    virtual void SetEditableVars(char *pArg);
    virtual void OnTouchEvent(EntityBaseClass *pArg);
    virtual int OnHitEvent(EntityBaseClass *pArg, int nHit, unsigned int nFlagsA, unsigned int nFlagsB);
    virtual const char *GetClassName();

    static unsigned int mstuiShrubCount;

    char _pad190[0x20];
    int m_unk1B0;                   // 0x1B0 item index into ItemTable (36-byte records); the 0x10-byte editable block starts here
    int m_unk1B4;                   // 0x1B4
    int m_unk1B8;                   // 0x1B8
    int m_unk1BC;                   // 0x1BC
};

#endif
