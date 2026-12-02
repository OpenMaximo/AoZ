#ifndef PPROJECTILERIPPLES_H
#define PPROJECTILERIPPLES_H

#include "types.h"
#include "PParticleSystem.h"

// One ring slot, 0x60 bytes. The flag at +0x50 is zero while the slot is free.
struct PProjectileRing {
    float m_unk00[4];
    float m_unk10[4];
    float m_unk20[4];
    float m_unk30[4];
    float m_unk40;
    float m_unk44;
    float m_unk48;
    float m_unk4C;
    unsigned char m_unk50;
    char _pad51[0x0F];
};

struct tagProjectileRippesParams;

class PFrustrum;
class PProjectileRipples : public PParticleSystem {
public:
    PProjectileRipples();
    ~PProjectileRipples();
    int FindFreeRing();
    void ComputeAxes(float *pSrc, float *pAxis0, float *pAxis1, float *pVec);
    int CreateRingTriStrip(int, float, float, int, int, float (*)[4], float (*)[4], float (*)[4]);
    void *InitRingMeshPacket(int &, int, bool);
    void CreateRing(float *arg0, float *arg1);
    void Create(tagProjectileRippesParams *pParams);
    void FadeAndDie(unsigned int uArg);
    void Render();
    void Animate(float arg0);

    void FrustrumTest(PFrustrum *, float *, float, float);
    // PParticleSystem base ends at 0x0E0; vtable pointer at 0x00 is stored by the constructor and destructor.
    float m_unkE0[4];
    float m_unkF0[4];
    float m_unk100;
    float m_unk104;
    float m_unk108;
    int m_unk10C;
    unsigned char m_unk110;
    char _pad111[0x0F];
    PProjectileRing *m_unk120;
    int m_unk124;
    int m_unk128;
    void *m_unk12C;
    int m_unk130;
    void *m_unk134;
    int m_unk138;
};

#endif
