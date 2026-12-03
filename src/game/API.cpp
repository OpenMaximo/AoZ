// FLAGS: -str readonly
#include "types.h"
#include "PArray.h"
#include "PList.h"

// TODO(header): local views of the API singletons; EffectAPI/TimerAPI headers declare no destructor.
class EffectAPI {
public:
    EffectAPI();
    ~EffectAPI();
    void Reset();
    PArray mArray;
    int m_unk10;
};

class TimerAPI {
public:
    TimerAPI();
    ~TimerAPI();
    int m_unk0;
    PList mList;
    unsigned long long m_unk18;
    unsigned long long m_unk20;
};

class CameraAPI {
public:
    CameraAPI();
    void *m_pCamera;
};

class PlayerAPI {
public:
    PlayerAPI();
    int m_unk0;
};

class EntityManager {
public:
    static EffectAPI mEffectAPI;
    static TimerAPI mTimerAPI;
    static CameraAPI mCameraAPI;
    static PlayerAPI mPlayerAPI;
};

// FUNCTION: 0x001B0750 __dt__8TimerAPIFv
TimerAPI::~TimerAPI() {
}

// FUNCTION: 0x001B07B0 __dt__9EffectAPIFv
EffectAPI::~EffectAPI() {
    Reset();
}

// FUNCTION: 0x00270770 __sinit_API.cpp
CameraAPI EntityManager::mCameraAPI;
EffectAPI EntityManager::mEffectAPI;
PlayerAPI EntityManager::mPlayerAPI;
TimerAPI EntityManager::mTimerAPI;
