#ifndef CLOCKWORKREAPERSPEAR_H
#define CLOCKWORKREAPERSPEAR_H

#include "types.h"
#include "EntityBaseClass.h"

// ClockworkReaperSpear derives from EntityBaseClass; the base occupies 0x000..0x18F.
// Inherited members used here: m_unk04, m_unk20, m_unk38 (Physics), m_unk3C (owner node), m_unk10C, m_unk160.
class PMNode;

class ClockworkReaperSpear : public EntityBaseClass {
public:
    ClockworkReaperSpear();
    virtual ~ClockworkReaperSpear();
    void OrientSpear();
    virtual void OnTouchEvent(EntityBaseClass *arg0);
    virtual void Execute();
    virtual const char *GetClassName();
    virtual void OnTimerEvent(unsigned int);

    u_long128 m_unk190;     // 0x190 hit position copied to mHitPos
    u_long128 m_unk1A0;     // 0x1A0 fallback orientation source for OrientSpear
    char _pad1B0[0x1B4 - 0x1B0];
    float m_unk1B4;         // 0x1B4 compared against 0 in the landing case
    char _pad1B8[0x1C0 - 0x1B8];
    u_long128 m_unk1C0;     // 0x1C0 orientation copied by OrientSpear
    int m_unk1D0;           // 0x1D0
    int m_unk1D4;           // 0x1D4 zeroed by the ctor before the Physics allocation
};

#endif
