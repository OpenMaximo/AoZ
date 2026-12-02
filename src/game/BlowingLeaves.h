#ifndef BLOWINGLEAVES_H
#define BLOWINGLEAVES_H

#include "types.h"
#include "EntityBaseClass.h"

class BlowingLeaves : public EntityBaseClass {
public:
    BlowingLeaves();
    virtual ~BlowingLeaves();
    void Execute();
    void OutputDebug();
    const char *GetClassName();
    int NeedsToBeWoken();
    void SetEditableVars(char *);

    char _pad190[0x20];
    int m_unk1B0;               // 0x1B0
    float m_unk1B4;             // 0x1B4
    int m_unk1B8;               // 0x1B8
    char _pad1BC[0x1CC - 0x1BC];
    float m_unk1CC[3];          // 0x1CC
    char _pad1D8[4];
    float m_unk1DC[3];          // 0x1DC
    char _pad1E8[4];
    int m_unk1EC;               // 0x1EC returned by NeedsToBeWoken
    unsigned int m_unk1F0;      // 0x1F0 handle of the particle system created by CreateBlowingLeaves
};

#endif
