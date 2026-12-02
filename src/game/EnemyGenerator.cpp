#include "types.h"
#include "Debug.h"
#include "EnemyGenerator.h"
#include "EntityManager.h"
#include "TimerAPI.h"
#include "MathAPI.h"
extern "C" void *memcpy(void *pDst, const void *pSrc, unsigned int nBytes);

// TODO(header): foreign declarations
// MathAPI::Distance is declared non-static, but the original calls it without a this pointer.
extern "C" float Distance__7MathAPIFPA4_fPA4_f(float (*pA)[4], float (*pB)[4]);
extern "C" void *memset(void *pDst, int nValue, unsigned int nSize);

// Virtual slots of the apparition object, declared in slot order: virtual number N is
// slot 0x08 + 4 * N. SetInnocentInstanceID (slot 0x30) and GetHealth (slot 0x34) are
// called through $t9 as the original does; SetSpawnedFromEntity is slot 0x68.
class EnemyGeneratorVirtuals {
public:
    virtual ~EnemyGeneratorVirtuals();
    virtual int Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void SetInnocentInstanceID(unsigned int nId);
    virtual int GetHealth();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void SetSpawnedFromEntity(float *pPos, float *pAlt, int nType);
    int m_unk4;
};

// FUNCTION: 0x0020DD90 __dt__14EnemyGeneratorFv
EnemyGenerator::~EnemyGenerator() {
}

// FUNCTION: 0x0020DDF0 GetHealth__14EnemyGeneratorFv
int EnemyGenerator::GetHealth() {
    return 100;
}

// FUNCTION: 0x0020DE00 NeedsToBeWoken__14EnemyGeneratorFv
int EnemyGenerator::NeedsToBeWoken() {
    return *(int *)((char *)this + 0x1FC);
}

// FUNCTION: 0x0020DE10 GetWokenVarPos__14EnemyGeneratorFv
int EnemyGenerator::GetWokenVarPos() {
    return 4;
}

// FUNCTION: 0x0020DE20 GetClassName__14EnemyGeneratorFv
const char *EnemyGenerator::GetClassName() {
    return "EnemyGenerator";
}

// FUNCTION: 0x0020DE30 SetEditableVars__14EnemyGeneratorFPc
void EnemyGenerator::SetEditableVars(char *pSrc) {
    memcpy((char *)this + 0x1EC, pSrc, 0x18);
}

// FUNCTION: 0x0020DE40 OnTimerEvent__14EnemyGeneratorFUi
void EnemyGenerator::OnTimerEvent(unsigned int arg0) {
    if (arg0 == m_unk1B4) {
        m_unk1B0 = 1;
    }
}

// FUNCTION: 0x0020DE60 CheckGeneratedEnemies__14EnemyGeneratorFv
void EnemyGenerator::CheckGeneratedEnemies() {
    for (int i = 0; i < m_iNumEnemies; i++) {
        if (m_iEmptyEnemySlot != -1) {
            return;
        }
        void *pApp = mpEntMgr->GetPtrToApparition(m_EnemyRefs[i]);
        bool bDead = true;
        if (pApp != 0) {
            bDead = ((EnemyGeneratorVirtuals *)pApp)->GetHealth() <= 0;
        }
        if (bDead) {
            m_iNumEnemies--;
            m_iEmptyEnemySlot = i;
            *(int *)((unsigned int)m_EnemyRefs + m_iEmptyEnemySlot * 4) = 0;
            return;
        }
    }
}

// DRAFT: 0x0020DF30 GenerateEnemy__14EnemyGeneratorFv
// note: 209 words differ: loop-head compare uses $v1 not original $a0/$at, arm-end b targets and pointer-select layout differ; combined continue, reversed case order (211) and reversed upper-bound compare tried, no gain
void EnemyGenerator::GenerateEnemy() {
    if (m_iNumEnemyTypes == 0) {
        CdsAssert("EnemyGenerator.cpp", 0x7A, "m_iNumEnemyTypes");
    }
    if (m_iNumEnemies >= 3) {
        CdsAssert("EnemyGenerator.cpp", 0x7B, "m_iNumEnemies < MAX_GENERATED_ENEMIES");
    }
    int nRoll = MathAPI::RandomIntRange(0, 100);
    int nStep = 100 / m_iNumEnemyTypes;
    for (int i = 0; i < m_iNumEnemyTypes; i++) {
        if (nRoll < nStep * i) {
            continue;
        }
        if (nStep * m_iNumEnemyTypes < nRoll) {
            continue;
        }
        void *pEnt;
        switch (i) {
        case 0:
            pEnt = mpEntMgr->Spawn(0x17, false, 0);
            if (pEnt == 0) {
                CdsAssert("EnemyGenerator.cpp", 0x90, "apEntity");
            }
            if (MathAPI::RandomIntRange(0, 4) == 0) {
                void *pApp = m_unk3C;
                float *pAlt = pApp ? (float *)((char *)pApp + 0x90) : (float *)((char *)this + 0x1A0);
                float *pPos = pApp ? (float *)((char *)pApp + 0x80) : m_unk190;
                ((EnemyGeneratorVirtuals *)pEnt)->SetSpawnedFromEntity(pPos, pAlt, 1);
            } else {
                void *pApp = m_unk3C;
                float *pAlt = pApp ? (float *)((char *)pApp + 0x90) : (float *)((char *)this + 0x1A0);
                float *pPos = pApp ? (float *)((char *)pApp + 0x80) : m_unk190;
                ((EnemyGeneratorVirtuals *)pEnt)->SetSpawnedFromEntity(pPos, pAlt, 0);
            }
            break;
        case 1:
            pEnt = mpEntMgr->Spawn(0x22, false, 0);
            if (pEnt == 0) {
                CdsAssert("EnemyGenerator.cpp", 0x9E, "apEntity");
            }
            if (MathAPI::RandomIntRange(0, 4) == 0) {
                void *pApp = m_unk3C;
                float *pAlt = pApp ? (float *)((char *)pApp + 0x90) : (float *)((char *)this + 0x1A0);
                float *pPos = pApp ? (float *)((char *)pApp + 0x80) : m_unk190;
                ((EnemyGeneratorVirtuals *)pEnt)->SetSpawnedFromEntity(pPos, pAlt, 1);
            } else {
                void *pApp = m_unk3C;
                float *pAlt = pApp ? (float *)((char *)pApp + 0x90) : (float *)((char *)this + 0x1A0);
                float *pPos = pApp ? (float *)((char *)pApp + 0x80) : m_unk190;
                ((EnemyGeneratorVirtuals *)pEnt)->SetSpawnedFromEntity(pPos, pAlt, 0);
            }
            break;
        case 2:
            pEnt = mpEntMgr->Spawn(0x37, false, 0);
            if (pEnt == 0) {
                CdsAssert("EnemyGenerator.cpp", 0xA7, "apEntity");
            }
            if (MathAPI::RandomIntRange(0, 4) == 0) {
                void *pApp = m_unk3C;
                float *pAlt = pApp ? (float *)((char *)pApp + 0x90) : (float *)((char *)this + 0x1A0);
                float *pPos = pApp ? (float *)((char *)pApp + 0x80) : m_unk190;
                ((EnemyGeneratorVirtuals *)pEnt)->SetSpawnedFromEntity(pPos, pAlt, 1);
            } else {
                void *pApp = m_unk3C;
                float *pAlt = pApp ? (float *)((char *)pApp + 0x90) : (float *)((char *)this + 0x1A0);
                float *pPos = pApp ? (float *)((char *)pApp + 0x80) : m_unk190;
                ((EnemyGeneratorVirtuals *)pEnt)->SetSpawnedFromEntity(pPos, pAlt, 0);
            }
            break;
        default:
            pEnt = 0;
            break;
        }
        if (pEnt == 0) {
            CdsAssert("EnemyGenerator.cpp", 0xB4, "apEntity");
        }
        ((EntityBaseClass *)pEnt)->EnableSleep(false, false);
        if (m_unk200 != 0 && InstanceIsValid(m_unk200)) {
            ((EnemyGeneratorVirtuals *)pEnt)->SetInnocentInstanceID(m_unk200);
        }
        if (m_iEmptyEnemySlot == -1) {
            if (m_EnemyRefs[m_iNumEnemies] != 0) {
                CdsAssert("EnemyGenerator.cpp", 0xC3, "m_EnemyRefs[m_iNumEnemies] == 0");
            }
            m_EnemyRefs[m_iNumEnemies] = ((EnemyGeneratorVirtuals *)pEnt)->m_unk4;
        } else {
            if (m_EnemyRefs[m_iEmptyEnemySlot] != 0) {
                CdsAssert("EnemyGenerator.cpp", 0xC9, "m_EnemyRefs[m_iEmptyEnemySlot] == 0");
            }
            m_EnemyRefs[m_iEmptyEnemySlot] = ((EnemyGeneratorVirtuals *)pEnt)->m_unk4;
            m_iEmptyEnemySlot = -1;
        }
        m_iNumEnemies++;
    }
}

// FUNCTION: 0x0020E380 Execute__14EnemyGeneratorFv
void EnemyGenerator::Execute() {
    switch (m_unk20) {
    case -1:
        memset(m_unk1C8, 0, 0xC);
        memset(m_EnemyRefs, 0, 0xC);
        m_iNumEnemyTypes = 0;
        m_iNumEnemies = 0;
        {
            int *pEntry = m_unk1F0;
            for (int i = 0; i < 3; i++) {
                int v = *pEntry;
                if (v > -1) {
                    m_unk1C8[m_iNumEnemyTypes] = v;
                    m_iNumEnemyTypes++;
                }
                pEntry++;
            }
        }
        if (m_iNumEnemyTypes == 0) {
            CdsAssert("EnemyGenerator.cpp", 0x34, "m_iNumEnemyTypes");
        }
        m_iEmptyEnemySlot = -1;
        if (m_unk1BC != 0) {
            m_unk1B0 = 0;
            m_unk1B4 = EntityManager::mTimerAPI.CreateTimer(m_unk04, *(unsigned int *)((char *)this + 0x1BC), true);
            SetState(0);
            break;
        }
        SetState(1);
        break;
    case 0:
        if (m_unk1B8 != 0) {
            break;
        }
        if (m_unk1B0 != 0 && m_iNumEnemies < 3) {
            char *pApp;
            char *pPos;
            char *pPlayer;
            pPlayer = (char *)EntityManager::mPlayerAPI;
            pApp = *(char **)(pPlayer + 0x3C);
            pPos = pPlayer + 0x190;
            if (pApp != 0) {
                pPos = pApp + 0x80;
            }
            float fDist = Distance__7MathAPIFPA4_fPA4_f((float (*)[4])pPos, &m_unk190);
            if (fDist < m_unk1EC) {
                SetState(1);
                break;
            }
        }
        CheckGeneratedEnemies();
        break;
    case 1:
        if (mpEntMgr->m_unk5058 == 0) {
            GenerateEnemy();
            m_unk1C4++;
            m_unk1B0 = 0;
            m_unk1B4 = EntityManager::mTimerAPI.CreateTimer(m_unk04, *(unsigned int *)((char *)this + 0x1C0), true);
            SetState(0);
        }
        break;
    case -2:
        break;
    }
}

// FUNCTION: 0x0020E580 __ct__14EnemyGeneratorFv
EnemyGenerator::EnemyGenerator() : EntityBaseClass((LoadClass)5, 0) {
    EnableSleep(false, false);
    m_unk1B8 = 0;
    m_unk1BC = 0x1E0;
    m_unk1C0 = 0x1E0;
    m_unk1C4 = 0;
}
