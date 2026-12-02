// FLAGS: -str readonly
#include "types.h"
#include "Debug.h"
#include "AnimSegmentTrigger.h"
#include "Camera.h"
#include "EntityManager.h"
#include "PMNode.h"
#include "Player.h"
extern "C" void *memcpy(void *pDst, const void *pSrc, unsigned int nBytes);

// TODO(header): foreign declarations
// Math calls stay raw: MathAPI::Distance is declared non-static (the original has no `this`) and
// PointInBoundBox takes tagBOX by value while the caller passes a float row.
extern "C" float Distance__7MathAPIFPA4_fPA4_f(float (*pA)[4], float (*pB)[4]);
extern "C" int PointInBoundBox__7MathAPIFPA4_f6tagBOX(float (*pM)[4], void *pBox);
extern char *mPlayerAPI__13EntityManager; // static member not declared in EntityManager.h
extern "C" int printf(const char *fmt, ...); // libc/SDK, no game owner
extern unsigned char gEng[0x19B90]; // data symbol, no owning header
extern unsigned char gInterface[2656]; // data symbol, no owning header
extern unsigned int AnimSegmentTriggerInitSeqTable[]; // data symbol, no owning header
extern unsigned int AnimSegmentTriggeredSeqTable[]; // data symbol, no owning header
extern unsigned int AnimSegmentTriggerAnimSeqTable[]; // data symbol, no owning header
extern "C" void *memcpy(void *pDst, const void *pSrc, unsigned int nBytes); // libc/SDK, no game owner

// Assert form of PPakFile.cpp: the ternary keeps the runtime literal-address test.
#define CDS_ASSERT(line, cond, str) ((cond) ? (void)0 : CdsAssert("AnimSegmentTrigger.cpp", line, str))

// FUNCTION: 0x0020F030 __dt__18AnimSegmentTriggerFv
AnimSegmentTrigger::~AnimSegmentTrigger() {
}

// FUNCTION: 0x0020F090 GetTallyType__18AnimSegmentTriggerFv
int AnimSegmentTrigger::GetTallyType() {
    return 0;
}

// FUNCTION: 0x0020F0A0 GetClassName__18AnimSegmentTriggerFv
const char *AnimSegmentTrigger::GetClassName() {
    return "AnimSegmentTrigger";
}

// DRAFT: 0x0020F0B0 PlayerInsideTriggerVolume__18AnimSegmentTriggerFv
// note: 16 words differ. Original ends both paths in one shared epilogue (first path: bc1f slot zero, b slot li 1; second path beqz/nop/b branches) and loads the global into v1 then 0x3C(v1) into v0; ours has movn in the second return and swapped v0/v1. Tried: ?: returns, if/return, swapped decls, r=0 presets, else-nesting, int r if/else with ==0 second test (16, kept), >/<= compare swaps.
int AnimSegmentTrigger::PlayerInsideTriggerVolume()
{
    char *pAlt;
    char *pPlayer;
    char *pTarget;
    char *pOrigin;
    int r;

    if (m_unk1E4 != 0) {
        pTarget = (m_unk3C != 0) ? (m_unk3C + 0x80) : (char *)m_unk190;
        pPlayer = mPlayerAPI__13EntityManager;
        pAlt = *(char **)(pPlayer + 0x3C);
        pOrigin = (pAlt != 0) ? (pAlt + 0x80) : (pPlayer + 0x190);
        if (Distance__7MathAPIFPA4_fPA4_f((float (*)[4])pOrigin, (float (*)[4])pTarget) < m_unk1B0) { r = 1; } else { r = 0; }
        return r;
    }
    pPlayer = mPlayerAPI__13EntityManager;
    pAlt = *(char **)(pPlayer + 0x3C);
    pOrigin = (pAlt != 0) ? (pAlt + 0x80) : (pPlayer + 0x190);
    if (PointInBoundBox__7MathAPIFPA4_f6tagBOX((float (*)[4])pOrigin, m_unk1B4) == 0) { r = 0; } else { r = 1; }
    return r;
}

// FUNCTION: 0x0020F150 SetEditableVars__18AnimSegmentTriggerFPc
void AnimSegmentTrigger::SetEditableVars(char *pSrc) {
    memcpy(&m_unk1B0, pSrc, 0x68);
}

// FUNCTION: 0x0020F160 OnHitEvent__18AnimSegmentTriggerFP15EntityBaseClassiUiUi
int AnimSegmentTrigger::OnHitEvent(EntityBaseClass *pOther, int nArg1, unsigned int nFlags, unsigned int nArg3)
{
    int nResult;

    nResult = 0;
    if (pOther->m_unk10C & 1) {
        switch (m_iTriggerType) {
        case 1:
            switch (nFlags & ~0x100) {
            case 0x41:
            case 0x42:
                PlaySound(0x84);
                m_unk22A = 1;
                if (m_unk210 != 0) {
                    m_unk10C &= 0xFDFFFFFF;
                    WriteApparitionData(2, 1, 0);
                }
                nResult = 1;
                break;
            }
            break;
        }
    }
    return nResult;
}

// DRAFT: 0x0020F210 Execute__18AnimSegmentTriggerFv
// note: 345 words differ, size 0x5ac vs 0x570; delay slots filled with nop where the original puts lui a0 (0x44, 0x68, 0x90, 0x98), switch and case 2/3 layout shifted. Tried: case -2 entry (345), signed char flag byte (345, kept unsigned).
void AnimSegmentTrigger::Execute()
{
    static float vHitBoxHalfSize[4] = { 2.4f, 0.6f, 2.4f, 5.0f };
    PMNode *pRoot;
    PMNode *pNode;

    pRoot = *(PMNode **)gEng;
    if (pRoot == 0) {
        CdsAssert("AnimSegmentTrigger.cpp", 0x35, "pRoot");
    }
    switch (m_unk20) {
    case -2:
        break;
    case -1:
        if (m_unk1F0 < 0) {
            printf("AnimSegmentTrigger shut down as anim ID not set up\n");
            SetState(-2);
            return;
        }
        if (m_iMeshType != 0) {
            CDS_ASSERT(0x45, m_iMeshType >= 0, "mEVars.m_iMeshType >= 0");
            CDS_ASSERT(0x46, m_iMeshType <= 1, "mEVars.m_iMeshType <= 1");
        }
        m_unk10C &= 0xFDFFFFFF;
        SetState(0);
        return;
    case 0:
        if (m_iMeshType != 0) {
            if (ReadApparitionData(2, 0) == 0) {
                PlaySequence((unsigned int *)AnimSegmentTriggerInitSeqTable[m_iMeshType - 1]);
            } else {
                PlaySequence((unsigned int *)AnimSegmentTriggerInitSeqTable[m_iMeshType - 1]);
                PlaySequence((unsigned int *)AnimSegmentTriggeredSeqTable[m_iMeshType - 1]);
                ((PMNode *)m_unk3C)->DestroyFxTriggers(1, 1, 1);
            }
        }
        SetState(1);
        return;
    case 1:
        if (*(unsigned char *)&_pad0E9[0] != 0) {
            if (ReadApparitionData(2, 0) == 0) {
                if (m_iTriggerType != 0) {
                    if (m_iTriggerType == 1) {
                        m_unk10C |= 0x02000000;
                        *(u_long128 *)(m_unk3C + 0x120) = *(u_long128 *)vHitBoxHalfSize;
                    } else if (m_iTriggerType != 0) {
                        CdsAssert("AnimSegmentTrigger.cpp", 0x7A, "!mEVars.m_iTriggerType");
                    }
                }
                if (((EntityManager *)(gEng + 0x137E0))->BGAnimIsReset(m_unk1F0) == 0) {
                    pRoot->RecurseResetAnimByID(m_unk1F0);
                    ((EntityManager *)(gEng + 0x137E0))->BGAnimAdd(m_unk1F0);
                }
                m_unk22A = 0;
            }
            m_unk228 = 0;
            m_unk229 = 0;
        }
        if (PlayerInsideTriggerVolume() != 0) {
            EnableSleep(0, 0);
            if (m_iTriggerType != 0) {
                switch (m_iTriggerType) {
                case 0:
                    if ((*(Player **)(gEng + 0x1883C))->IsPlayerOnAnimNode(m_unk1F0) != 0) {
                        goto block_39;
                    }
                    goto block_40;
                case 1:
                    if (m_unk22A != 0) {
                        PlaySequence((unsigned int *)AnimSegmentTriggerAnimSeqTable[m_iMeshType - 1]);
                        m_unk22A = 0;
                        goto block_39;
                    }
                    goto block_40;
                default:
                    printf("AnimSegmentTrigger shut down as trigger type not set up\n");
                    SetState(-2);
                    return;
                }
            } else {
block_39:
                m_unk229 = 1;
block_40:
                if (m_unk229 != 0) {
                    if (m_unk208 != 0) {
                        ((Camera *)(gEng + 0x19760))->StartCutCamera(m_unk208, m_unk20C != 0);
                        *(int *)(gInterface + 0x414) = 0x1E;
                        *(int *)(gInterface + 0x1C0) &= ~0xE;
                    }
                    if (m_unk214 != 0) {
                        *(int *)(gEng + 0x19A18) = 1;
                    }
                    SetState(2);
                    return;
                }
            }
        } else {
default:
            return;
        }
        break;
    case 2:
        if (*(unsigned char *)&_pad0E9[0] != 0) {
            m_unk228 = 1;
            m_unk218 = m_unk1F4;
            m_unk21A = m_unk1F8;
            m_unk21C = m_unk1F4;
            m_unk21E = m_unk1F8;
            m_unk220 = 1;
            m_unk222 = 0;
            m_unk224 = m_unk204;
            pRoot->RecurseSetAnimFlagsByID(m_unk1F0, (AnimData *)&m_unk218);
        }
        if (m_unk228 != 0) {
            pNode = pRoot->FindAnimNode(m_unk1F0);
            if (pNode != 0 && (((unsigned char *)pNode)[0x3F] & 7) == 0 && PlayerInsideTriggerVolume() == 0 && (*(Player **)(gEng + 0x1883C))->IsPlayerOnAnimNode(m_unk1F0) == 0) {
                m_unk228 = 0;
                SetState(3);
                return;
            }
        }
        break;
    case 3:
        if (*(unsigned char *)&_pad0E9[0] != 0) {
            if (m_unk210 != 0) {
                WriteApparitionData(2, 1, 0);
            }
            m_unk228 = 0;
            m_unk218 = m_unk1FC;
            m_unk21A = m_unk200;
            m_unk21C = m_unk1FC;
            m_unk21E = m_unk200;
            m_unk220 = 1;
            m_unk222 = 0;
            m_unk224 = m_unk204;
            if (m_unk218 == -1) {
                EnableSleep(1, 0);
                SetState(1);
                return;
            }
            pRoot->RecurseSetAnimFlagsByID(m_unk1F0, (AnimData *)&m_unk218);
            goto block_60;
        }
block_60:
        pNode = pRoot->FindAnimNode(m_unk1F0);
        if (pNode != 0 && (((unsigned char *)pNode)[0x3F] & 7) == 0) {
            if (m_unk214 != 0) {
                *(int *)(gEng + 0x19A18) = 0;
            }
            EnableSleep(1, 0);
            SetState(1);
        }
        break;
    }
}

// FUNCTION: 0x0020F780 __ct__18AnimSegmentTriggerFv
AnimSegmentTrigger::AnimSegmentTrigger() : EntityBaseClass((LoadClass)2, 0) {
}
