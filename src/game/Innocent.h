#ifndef INNOCENT_H
#define INNOCENT_H

#include "types.h"
#include "EntityBaseClass.h"

class Pickup;
struct tagWaypointGroup;

// EntityBaseClass occupies 0x000..0x18F; Innocent adds its fields from 0x190 on.
class Innocent : public EntityBaseClass {
public:
    void OnAttackEvent(EntityBaseClass *pAttacker, int nDamage);
    Innocent();
    virtual ~Innocent();
    int AnimationViewer(int arg0);
    void OnWakeEvent();
    void *FindClosestEnemy(float (*pBox)[4]);
    int EnemiesInCheckRadius();
    int ActivatedEnemiesDead();
    int TrappedEntityRemoved();
    void OutputDebug();
    void SetEditableVars(char *pText);
    void OnTimerEvent(unsigned int nTimer);
    int OnHitEvent(EntityBaseClass *pEnt, int nDamage, unsigned int nHitId, unsigned int nUnused);
    int IsEnemyReady(unsigned int *pOut);
    void ActivateAttackingEnemies();
    int GetNextPosition(float (&pos)[4]);
    int AwardCheck();
    int IsAlive();
    int BuildDialogTable();
    void Execute();
    int GetHealth();
    const char *GetClassName();
    int GetTallyType();
    int NeedsToBeWoken();
    int GetWokenVarPos();

    float m_unk190;                 // 0x190 default box, read by SetEditableVars when no box is set
    float m_unk194;                 // 0x194 default box, y
    float m_unk198;                 // 0x198 default box, z
    char _pad19C[0x1B0 - 0x19C];
    int m_unk1B0;                   // 0x1B0 state; 3 selects the wake scale-up
    int m_unk1B4;                   // 0x1B4 must equal 2 for OnHitEvent to continue
    int m_unk1B8;                   // 0x1B8 scaled by SetEditableVars, positive while alive
    int m_unk1BC;                   // 0x1BC waypoint group id
    float m_unk1C0;                 // 0x1C0 editable box, x
    float m_unk1C4;                 // 0x1C4 editable box, y
    float m_unk1C8;                 // 0x1C8 editable box, z
    float m_unk1CC;                 // 0x1CC range
    float m_unk1D0;                 // 0x1D0 search box, x
    float m_unk1D4;                 // 0x1D4 search box, y
    float m_unk1D8;                 // 0x1D8 search box, z
    float m_unk1DC;                 // 0x1DC search radius
    int m_unk1E0;                   // 0x1E0 copied to m_unk294 by SetEditableVars
    int m_unk1E4;                   // 0x1E4 copied to m_unk298 by SetEditableVars
    int m_unk1E8;                   // 0x1E8 copied to m_unk29C by SetEditableVars
    EntityBaseClass *m_unk1EC[3];   // 0x1EC..0x1F7 tracked entity handles
    Pickup *m_unk1F8;               // 0x1F8
    int m_unk1FC;                   // 0x1FC
    char _pad200[0x204 - 0x200];
    int m_unk204;                   // 0x204
    int m_unk208;                   // 0x208 clamped to >= 0 by SetEditableVars
    unsigned int m_unk20C;          // 0x20C cut camera argument
    float m_unk210;                 // 0x210
    EntityBaseClass *m_unk214;      // 0x214 tracked apparition for AwardCheck
    EntityBaseClass *m_unk218;      // 0x218
    float m_unk21C;                 // 0x21C
    float m_unk220[4];              // 0x220 position box
    float m_unk230;                 // 0x230 output box, x, set by SetEditableVars
    float m_unk234;                 // 0x234 output box, y
    float m_unk238;                 // 0x238 output box, z
    char _pad23C[0x240 - 0x23C];
    char m_unk240[0x10];            // 0x240 128-bit value
    int m_unk250;                   // 0x250 timer id that sets m_unk266
    unsigned int m_unk254;          // 0x254 waypoint index
    int m_unk258;                   // 0x258 compared with m_unk254 by OnHitEvent
    int m_unk25C;                   // 0x25C read by ActivatedEnemiesDead
    int m_unk260;                   // 0x260 state at the last hit, written by OnHitEvent
    unsigned char m_unk264;         // 0x264 set by OnHitEvent
    unsigned char m_unk265;         // 0x265
    unsigned char m_unk266;         // 0x266 set by OnTimerEvent
    char _pad267[0x269 - 0x267];
    unsigned char m_unk269;         // 0x269
    char _pad26A[0x26C - 0x26A];
    unsigned char m_unk26C;         // 0x26C awarded flag
    char _pad26D[0x26F - 0x26D];
    unsigned char m_unk26F;         // 0x26F
    unsigned char m_unk270;         // 0x270 read by ActivatedEnemiesDead
    unsigned char m_unk271;         // 0x271 set by OnTimerEvent
    unsigned char m_unk272;         // 0x272 cleared by constructor
    char _pad273[0x274 - 0x273];
    int m_unk274;                   // 0x274 cleared by constructor
    unsigned char m_unk278;         // 0x278 set by OnTimerEvent
    char _pad279[0x27C - 0x279];
    int m_unk27C;                   // 0x27C timer id that sets m_unk278
    int m_unk280;                   // 0x280
    int m_unk284;                   // 0x284 timer id that sets m_unk271
    int m_unk288;                   // 0x288 cleared by constructor
    float m_unk28C;                 // 0x28C
    tagWaypointGroup *m_unk290;     // 0x290 waypoint group
    EntityBaseClass *m_unk294[3];   // 0x294..0x29C tracked entity handles
    int m_unk2A0;                   // 0x2A0 timer id that starts the cut camera
};

#endif
