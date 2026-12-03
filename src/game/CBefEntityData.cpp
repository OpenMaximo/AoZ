// FLAGS: -str readonly
#include "CBefEntityData.h"
#include "Debug.h"
#include "types.h"

// TODO(header): foreign declarations
class PPakFile;
class tagBefEditableVariableData {
public:
    tagBefEditableVariableData();
    char _pad00[0x58];
};
extern "C" int Read__7PCDFileFPvUi(void *pThis, void *pBuffer, unsigned int nSize);
extern "C" void __ct__26tagBefEditableVariableDataFv(void *pThis);
extern "C" void __dla__FPv(void *pBlock);
extern "C" void *__nwa__FUi(unsigned int nSize);
extern "C" void *__construct_new_array(void *pArray, void (*pCtor)(void *), void (*pDtor)(void *), unsigned int nElemSize, int nCount);
extern "C" void *memset(void *pDst, int nValue, unsigned int nSize);

// The game's assert evaluates the condition at runtime, so assert(!"msg") keeps the literal-address test.
#define CDS_ASSERT(line, cond) ((cond) ? (void)0 : CdsAssert("CBefEntityData.cpp", line, #cond))

// FUNCTION: 0x00173330 Read__14CBefEntityDataFP8PPakFileUi
int CBefEntityData::Read(PPakFile *pFile, unsigned int nVersion)
{
    int nCount;
    int nBytes;

    if (pFile == 0) {
        CdsAssert("CBefEntityData.cpp", 0x49, "pFile");
    }
    if (Read__7PCDFileFPvUi(pFile, this, 4) != 4) {
        return 0;
    }
    if (Read__7PCDFileFPvUi(pFile, &m_unk4, 4) != 4) {
        return 0;
    }
    if (Read__7PCDFileFPvUi(pFile, _pad008, 0x80) != 0x80) {
        return 0;
    }
    if (Read__7PCDFileFPvUi(pFile, &m_unk88, 4) != 4) {
        return 0;
    }
    nCount = m_unk88;
    if (nCount > 0) {
        mpEditVarsData = (tagBefEditableVariableData *)__construct_new_array(
            __nwa__FUi(nCount * 0x58 + 0x10), __ct__26tagBefEditableVariableDataFv, 0, 0x58, nCount);
        if (mpEditVarsData == 0) {
            CdsAssert("CBefEntityData.cpp", 0x77, "mpEditVarsData");
        }
        memset(mpEditVarsData, 0, m_unk88 * 0x58);
        if (nVersion < 0x10001) {
            CDS_ASSERT(0x7E, !"Out of date BEF. Re-save EIF with latest runtime.");
        } else {
            nBytes = m_unk88 * 0x58;
            if (Read__7PCDFileFPvUi(pFile, mpEditVarsData, nBytes) != nBytes) {
                if (mpEditVarsData != 0) {
                    __dla__FPv((char *)mpEditVarsData - 0x10);
                }
                mpEditVarsData = 0;
                return 0;
            }
        }
    }
    return 1;
}

// FUNCTION: 0x00173530 __ct__26tagBefEditableVariableDataFv
tagBefEditableVariableData::tagBefEditableVariableData() {
    memset(this, 0, 0x20);
    memset((char *)this + 0x28, 0, 0x30);
    *(int *)((char *)this + 0x24) = 0;
}

// FUNCTION: 0x00173580 __dt__14CBefEntityDataFv
CBefEntityData::~CBefEntityData() {
    if (mpEditVarsData != 0) {
        delete[] mpEditVarsData;
        mpEditVarsData = 0;
    }
    m_unk0 = 0;
    m_unk88 = 0;
}

// FUNCTION: 0x001735F0 __ct__14CBefEntityDataFv
CBefEntityData::CBefEntityData() {
    m_unk0 = 0;
    m_unk4 = 0;
    memset(_pad008, 0, 0x80);
    m_unk88 = 0;
    mpEditVarsData = 0;
}
