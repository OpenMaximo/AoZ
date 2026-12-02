#ifndef ANIMSEGMENTTRIGGER_H
#define ANIMSEGMENTTRIGGER_H

#include "types.h"
#include "EntityBaseClass.h"

class AnimSegmentTrigger : public EntityBaseClass {
public:
    AnimSegmentTrigger();
    virtual ~AnimSegmentTrigger();
    int PlayerInsideTriggerVolume();
    int OnHitEvent(EntityBaseClass *pOther, int nArg1, unsigned int nFlags, unsigned int nArg3);
    void Execute();
    int GetTallyType();
    const char *GetClassName();
    void SetEditableVars(char *);

    float m_unk190[4];          // 0x190 trigger origin matrix row
    char _pad1A0[0x1B0 - 0x1A0];
    float m_unk1B0;             // 0x1B0 trigger range
    float m_unk1B4[4];          // 0x1B4 trigger box
    char _pad1C4[0x1E4 - 0x1C4];
    int m_unk1E4;               // 0x1E4 volume mode selector
    int m_iTriggerType;         // 0x1E8 hit state (must be 1)
    int m_iMeshType;            // 0x1EC sequence index
    int m_unk1F0;               // 0x1F0 anim ID
    short m_unk1F4;             // 0x1F4 anim data start
    char _pad1F6[2];
    short m_unk1F8;             // 0x1F8 anim data start
    char _pad1FA[2];
    short m_unk1FC;             // 0x1FC anim data end
    char _pad1FE[2];
    short m_unk200;             // 0x200 anim data end
    char _pad202[2];
    float m_unk204;             // 0x204 anim speed, copied to 0x224
    unsigned int m_unk208;      // 0x208 cut camera ID
    int m_unk20C;               // 0x20C cut camera flag
    int m_unk210;               // 0x210 apparition flag
    int m_unk214;               // 0x214 gEng flag selector
    short m_unk218;             // 0x218 AnimData copy
    short m_unk21A;
    short m_unk21C;
    short m_unk21E;
    short m_unk220;
    short m_unk222;
    float m_unk224;             // 0x224 AnimData speed
    unsigned char m_unk228;     // 0x228 anim active flag
    unsigned char m_unk229;     // 0x229 player on trigger flag
    unsigned char m_unk22A;     // 0x22A hit-triggered flag
};

#endif
