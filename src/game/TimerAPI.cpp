// FLAGS: -str readonly
#include "TimerAPI.h"

#include "Debug.h"
#include "EntityBaseClass.h"
#include "EntityManager.h"
#include "PList.h"

// TODO(header): foreign declarations
extern char gEng[105360];       // data symbol
extern unsigned char MODE_PAL;  // data symbol
extern float GAME_FPS;          // data symbol

// FUNCTION: 0x00158790 KillAllApparitionTimers__8TimerAPIFUib
void TimerAPI::KillAllApparitionTimers(unsigned int nId, bool bFlag) {
    TimerNode *pNode = (TimerNode *)mList.GetFirst();
    while (pNode != 0) {
        unsigned int nNodeId = pNode->nId;
        if (nNodeId == nId) {
            if (bFlag) {
                EntityBaseClass::mpEntMgr->CallOnTimerEvent(nNodeId, *(unsigned int *)((char *)pNode + 0xC));
            }
            delete pNode;
            mList.RemoveCurrent();
        }
        pNode = (TimerNode *)mList.GetNext();
    }
}

// DRAFT: 0x00158890 ProcessTimers__8TimerAPIFP13EntityManager
// note: 10 words differ; register map is this=s1 EM=s0 nNow=s2 vs original this=s2 EM=s1 nNow=s0; tried nNow/pNode/nId/nSeq declaration orders (14 to 36 words), u64/ulong nNow (23), for-header cursor (35), reversed compare (13), if-break (29), nNow before cursor init (35).
void TimerAPI::ProcessTimers(EntityManager *pEntityManager) {
    TimerNode *pNode = (TimerNode *)mList.GetFirst();
    unsigned int nNow = *(unsigned int *)(gEng + 0x19A80);
    while (pNode != 0 && (unsigned long long)nNow >= pNode->nTime) {
        unsigned int nId = pNode->nId;
        int nSeq = pNode->nSeq;
        delete pNode;
        mList.RemoveCurrent();
        pEntityManager->CallOnTimerEvent(nId, nSeq);
        pNode = (TimerNode *)mList.GetFirst();
    }
}

// FUNCTION: 0x00158960 KillTimer__8TimerAPIFUi
void TimerAPI::KillTimer(unsigned int nSeq) {
    TimerNode *pNode = (TimerNode *)mList.GetFirst();
    while (pNode != 0) {
        if (pNode->nSeq == nSeq) {
            delete pNode;
            mList.RemoveCurrent();
            break;
        }
        pNode = (TimerNode *)mList.GetNext();
    }
}

// DRAFT: 0x00158A30 CreateTimer__8TimerAPIFUiUib
// note: 49 words differ; FPS operand order fixed, but the 0x11C/0x124 loop-entry branches (orig: m_unk8 test jumps straight to exit, extra pCur beqz) and the 0xD8 addu operand order still differ; tried do-while guard, if-form cursor init (56), and addend swap (no change).
int TimerAPI::CreateTimer(unsigned int nId, unsigned int nTime, bool bPal) {
    TimerNode *pNode = new TimerNode();
    if (pNode == 0) {
        CdsAssert("TimerAPI.cpp", 0x1D, "pNewTimer");
    }
    if (bPal) {
        unsigned int nScaled = nTime;
        if (MODE_PAL) {
            nScaled = (nTime * 6) / 5;
        }
        pNode->nTime = nScaled + *(unsigned int *)(gEng + 0x19A80);
    } else {
        pNode->nTime = (int)nTime * (int)GAME_FPS + *(unsigned int *)(gEng + 0x19A80);
    }
    pNode->nId = nId;
    int nSeq = m_unk0;
    m_unk0 = nSeq + 1;
    pNode->nSeq = nSeq;

    TimerNode *pCur = (TimerNode *)mList.GetFirst();
    int bInserted = 0;
    while (pCur != 0) {
        if (!(pCur->nTime < pNode->nTime)) {
            mList.InsertBefore(pNode);
            bInserted = 1;
            break;
        }
        pCur = (TimerNode *)mList.GetNext();
    }
    if (!bInserted) {
        mList.Add(pNode);
    }
    return pNode->nSeq;
}

// FUNCTION: 0x00158C20 __ct__8TimerAPIFv
TimerAPI::TimerAPI() {
    m_unk0 = 1;
    m_unk18 = 0;
    m_unk20 = 0;
}
