#ifndef TIMERAPI_H
#define TIMERAPI_H

#include "types.h"
#include "PList.h"

// Timer node: 0x10 bytes, allocated with __nw(0x10).
struct TimerNode {
    TimerNode() : nTime(0), nId(0), nSeq(0) {}
    unsigned long long nTime;
    unsigned int nId;
    int nSeq;
};

class EntityManager;

// Timer list owner, embedded as a static (EntityManager::mTimerAPI). Size 0x28:
// sequence counter at 0x00, PList block at 0x04 (list head at 0x08, cursor at 0x10),
// two 8-byte fields at 0x18 and 0x20.
class TimerAPI {
public:
    TimerAPI();
    void KillAllApparitionTimers(unsigned int nId, bool bFlag);
    void ProcessTimers(EntityManager *pEntityManager);
    void KillTimer(unsigned int nSeq);
    int CreateTimer(unsigned int nId, unsigned int nTime, bool bPal);

private:
    int m_unk0;
    PList mList;                // 0x04, head at 0x08, cursor at 0x10
    unsigned long long m_unk18;
    unsigned long long m_unk20;
};

#endif
