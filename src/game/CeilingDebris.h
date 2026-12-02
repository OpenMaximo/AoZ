#ifndef CEILINGDEBRIS_H
#define CEILINGDEBRIS_H

#include "types.h"
#include "EntityBaseClass.h"

// CeilingDebris derives from EntityBaseClass at offset 0; members are named by their offset.
class CeilingDebris : public EntityBaseClass {
public:
    CeilingDebris();
    virtual ~CeilingDebris();
    virtual void Execute();
    virtual const char *GetClassName();
    virtual void SetEditableVars(char *);

    // EntityBaseClass occupies 0x000..0x18F; m_unk20 (state: -2 done, -1 waiting on linked entity,
    // 0 falling), m_unkE9 (nonzero selects the debris sequence by type) and m_unk160 (nonzero keeps
    // the debris alive) are inherited.
    char _pad190[0x20];
    int m_unk1B0;               // 0x1B0 debris type: 0 church, 1 deadsea
    unsigned int m_unk1B4;      // 0x1B4 linked entity instance id
};

#endif
