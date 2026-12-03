extern "C" void *memset(void *pDst, int nValue, unsigned int nSize);

class PVec3;

class GameSoundTrigletPawn {
public:
    GameSoundTrigletPawn();
    PVec3 *GetWorldPos();
    char m_unk0[0x150];                 // 0x000, world position first; size from the ctor's memset
};

// FUNCTION: 0x0020CB40 GetWorldPos__20GameSoundTrigletPawnFv
PVec3 *GameSoundTrigletPawn::GetWorldPos() {
    return (PVec3 *)this;
}

// FUNCTION: 0x0020CB50 __ct__20GameSoundTrigletPawnFv
GameSoundTrigletPawn::GameSoundTrigletPawn() {
    memset(this, 0, sizeof(GameSoundTrigletPawn));
}
