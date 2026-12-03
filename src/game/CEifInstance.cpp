// FLAGS: -str readonly
#include "CEifInstance.h"
#include "Debug.h"
#include "types.h"
#include "PPakFile.h"

// TODO(header): foreign declarations
extern "C" void *memset(void *pDst, int nValue, unsigned int nSize); // libc/SDK, no game owner

// The game's assert evaluates the condition at runtime, so assert(!"msg") keeps the literal-address test.
#define CDS_ASSERT(line, cond) ((cond) ? (void)0 : CdsAssert("CEifInstance.cpp", line, #cond))

// FUNCTION: 0x00172A20 SetStartPosition__12CEifInstanceFfff
void CEifInstance::SetStartPosition(float fA, float fB, float fC) {
    m_unk10C = fA;
    m_unk110 = fB;
    m_unk114 = fC;
}

// FUNCTION: 0x00172A30 GetInstanceID__12CEifInstanceFv
int CEifInstance::GetInstanceID() {
    return *(int *)((char *)this + 0x108);
}

// FUNCTION: 0x00172A40 GetFlags__12CEifInstanceFv
int CEifInstance::GetFlags() {
    return *(int *)((char *)this + 0x100);
}

// FUNCTION: 0x172A50 GetEditVarData__12CEifInstanceFi
tagEditableVariableData *CEifInstance::GetEditVarData(int iVarIndex)
{
    if (iVarIndex >= m_unk124) {
        CdsAssert("CEifInstance.cpp", 0x104, "iVarIndex < mData.iNumEditVars");
    }
    return (tagEditableVariableData *)((char *)mpEditVarsData + iVarIndex * 0x38);
}

// FUNCTION: 0x00172AC0 GetNumEditVars__12CEifInstanceFv
int CEifInstance::GetNumEditVars() {
    return m_unk124;
}

// FUNCTION: 0x172AD0 GetStartOrientation__12CEifInstanceFRfRfRf
void CEifInstance::GetStartOrientation(float &fX, float &fY, float &fZ)
{
    fX = m_unk118;
    fY = m_unk11C;
    fZ = m_unk120;
}

// FUNCTION: 0x172AF0 GetStartPosition__12CEifInstanceFRfRfRf
void CEifInstance::GetStartPosition(float &fX, float &fY, float &fZ)
{
    fX = m_unk10C;
    fY = m_unk110;
    fZ = m_unk114;
}

// FUNCTION: 0x00172B10 GetInstanceName__12CEifInstanceFv
char *CEifInstance::GetInstanceName() {
    return (char *)this + 0x80;
}

// FUNCTION: 0x00172B20 GetEntityID__12CEifInstanceFv
int CEifInstance::GetEntityID() {
    return *(int *)((char *)this + 0x104);
}

// FUNCTION: 0x172B30 Read__12CEifInstanceFP8PPakFileUi
int CEifInstance::Read(PPakFile *pFile, unsigned int nVersion)
{
    int nCount;

    if (pFile == 0) {
        CdsAssert("CEifInstance.cpp", 0x2B, "pFile");
    }
    if (mpEditVarsData != 0) {
        delete[] mpEditVarsData;
        mpEditVarsData = 0;
    }
    if (pFile->Read(this, 0x104) != 0x104) {
        return 0;
    }
    if (pFile->Read((char *)this + 0x104, 0x24) != 0x24) {
        return 0;
    }
    nCount = m_unk124;
    if (nCount != 0) {
        mpEditVarsData = new tagEditableVariableData[nCount];
        if (mpEditVarsData == 0) {
            CdsAssert("CEifInstance.cpp", 0x6F, "mpEditVarsData");
        }
        memset(mpEditVarsData, 0, m_unk124 * 0x38);
        if (nVersion < 0x10003) {
            CDS_ASSERT(0x76, !"Out of date EIF. Re-save EIF with latest runtime.");
        } else {
            unsigned int nBytes = m_unk124 * 0x38;
            if (nBytes != pFile->Read(mpEditVarsData, nBytes)) {
                delete[] mpEditVarsData;
                mpEditVarsData = 0;
                return 0;
            }
        }
    }
    return 1;
}

// FUNCTION: 0x00172D00 __ct__23tagEditableVariableDataFv
tagEditableVariableData::tagEditableVariableData() {
    memset((char *)this + 8, 0, 0x30);
    *(int *)((char *)this + 4) = 0;
}

// FUNCTION: 0x00172D40 __dt__12CEifInstanceFv
CEifInstance::~CEifInstance() {
    if (mpEditVarsData != 0) {
        delete[] mpEditVarsData;
        mpEditVarsData = 0;
    }
}

// FUNCTION: 0x00172DB0 __ct__12CEifInstanceFv
CEifInstance::CEifInstance() {
    memset(this, 0, 0x104);
    memset(_pad104, 0, 0x24);
    mpEditVarsData = 0;
}
