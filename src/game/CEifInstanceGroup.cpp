// FLAGS: -str readonly
#include "CEifInstanceGroup.h"
#include "Debug.h"
#include "CEifInstance.h"
#include "CBefEntityData.h"
#include "PCDFile.h"
#include "types.h"

// The game's assert evaluates the condition at runtime, so the message is passed as text.
#define CDS_ASSERT(line, cond, text) ((cond) ? (void)0 : CdsAssert("CEifInstanceGroup.cpp", line, text))

// FUNCTION: 0x172650 Cleanup__17CEifInstanceGroupFv
void CEifInstanceGroup::Cleanup()
{
    if (mpInstances) {
        for (int i = 0; i < miNumInstances; i++) {
            if (mpInstances[i]) {
                delete mpInstances[i];
            }
        }
        delete[] mpInstances;
        mpInstances = 0;
        miNumInstances = 0;
    }
    if (mpEntityData) {
        delete mpEntityData;
        mpEntityData = 0;
    }
}

// FUNCTION: 0x001726F0 GetNumInstances__17CEifInstanceGroupFv
int CEifInstanceGroup::GetNumInstances() {
    return miNumInstances;
}

// FUNCTION: 0x172700 GetInstanceData__17CEifInstanceGroupFi
CEifInstance *CEifInstanceGroup::GetInstanceData(int iInstanceIndex)
{
    CDS_ASSERT(0x93, iInstanceIndex < miNumInstances, "iInstanceIndex < miNumInstances");
    CDS_ASSERT(0x94, mpInstances, "mpInstances");
    return mpInstances[iInstanceIndex];
}

// FUNCTION: 0x172780 Read__17CEifInstanceGroupFP8PPakFileUi
int CEifInstanceGroup::Read(PPakFile *pFile, unsigned int nVersion)
{
    CDS_ASSERT(0x27, pFile, "pFile");
    Cleanup();
    if (((PCDFile *)pFile)->Read(&miNumInstances, 4) != 4) {
        return 0;
    }
    CDS_ASSERT(0x34, miNumInstances > 0, "miNumInstances > 0");
    mpEntityData = new CBefEntityData;
    CDS_ASSERT(0x38, mpEntityData, "mpEntityData");
    unsigned int nFlag = (nVersion < 0x10003) ? 0x10000 : 0x10001;
    if (mpEntityData->Read(pFile, nFlag) == 0) {
        Cleanup();
        return 0;
    }
    mpInstances = new CEifInstance *[miNumInstances];
    CDS_ASSERT(0x47, mpInstances, "mpInstances");
    for (int i = 0; i < miNumInstances; i++) {
        CEifInstance *apoInstance = new CEifInstance;
        CDS_ASSERT(0x4C, apoInstance, "apoInstance");
        if (apoInstance->Read(pFile, nVersion) == 0) {
            delete apoInstance;
            Cleanup();
            return 0;
        }
        mpInstances[i] = apoInstance;
    }
    return 1;
}

// FUNCTION: 0x1729A0 __dt__17CEifInstanceGroupFv
CEifInstanceGroup::~CEifInstanceGroup()
{
    Cleanup();
}

// FUNCTION: 0x172A00 __ct__17CEifInstanceGroupFv
CEifInstanceGroup::CEifInstanceGroup()
{
    mpInstances = 0;
    mpEntityData = 0;
    miNumInstances = 0;
}
