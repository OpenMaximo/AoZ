// FLAGS: -str readonly
#include "PSTAnim.h"
#include "PSTAnimChannel.h"
#include "Debug.h"
#include "types.h"

// TODO(header): foreign declarations
extern "C" void sceVu0UnitMatrix(float *pMatrix);
extern "C" void *__dt__14PSTAnimChannelFv(void *pThis, short nFlag);
extern "C" int Read__7PCDFileFPvUi(void *pThis, void *pBuffer, unsigned int nSize);
extern "C" int Load__14PSTAnimChannelFP8PPakFile(PSTAnimChannel *pThis, PPakFile *pFile);
extern "C" float GetNumFrames__14PSTAnimChannelFv(PSTAnimChannel *pThis);
extern "C" void EvaluateAnim__14PSTAnimChannelFfRf(PSTAnimChannel *pThis, float fTime, float *pOut);
extern "C" void *memset(void *pDst, int nValue, unsigned int nSize);

// DRAFT: 0x00199BE0 Animate__7PSTAnimFfb
// note: 89 words differ from 0x4C: the bnez guarding the muNumChannels assert takes a lui from its fallthrough in its delay slot where the original has nop; the arg copy and first assert match; tried !muNumChannels form (no change).
void PSTAnim::Animate(float fTime, bool bFlag) {
    float fValue;

    if (mpChannelTable == 0) {
        CdsAssert("PSTAnim.cpp", 0xBF, "mpChannelTable");
    }
    if (muNumChannels == 0) {
        CdsAssert("PSTAnim.cpp", 0xC0, "muNumChannels");
    }
    if (m_unk0 != 0) {
        if (m_unk2 != 0) {
            return;
        }
        m_unk2 = m_unk3;
        if (bFlag) {
            m_unkC = fTime;
        } else {
            m_unkC += fTime;
        }
        if (!(m_unkC <= m_unk14)) {
            m_unkC = m_unk10;
            if (m_unk18 > 0) {
                int nLoop = m_unk1C - 1;
                if (nLoop < 0) {
                    nLoop = 0;
                }
                m_unk1C = nLoop;
            }
        }
        if (m_unk1C != 0) {
            for (unsigned int i = 0; i < (unsigned char)muNumChannels; i++) {
                PSTAnimChannel *pChannel = mpChannelTable[i];
                if (pChannel == 0) {
                    CdsAssert("PSTAnim.cpp", 0xE5, "apChannel");
                }
                EvaluateAnim__14PSTAnimChannelFfRf(pChannel, m_unkC, &fValue);
                int nType = *(int *)((char *)pChannel + 8);
                if (nType == 7) {
                    m_unk50 = fValue;
                } else if (nType == 8) {
                    m_unk54 = fValue;
                }
            }
        }
    }
}

// FUNCTION: 0x00199DA0 Load__7PSTAnimFP8PPakFile
int PSTAnim::Load(PPakFile *pFile) {
    unsigned char aHeader[16];
    unsigned int i;

    if (pFile == 0) {
        CdsAssert("PSTAnim.cpp", 0x79, "poFile");
    }
    if (Read__7PCDFileFPvUi(pFile, aHeader, 0x10) != 0x10) {
        return 0;
    }
    muNumChannels = aHeader[0];
    m_unkC = 0.0f;
    m_unkA = 0;
    mpChannelTable = new PSTAnimChannel *[muNumChannels];
    if (mpChannelTable == 0) {
        return 0;
    }
    memset(mpChannelTable, 0, muNumChannels * 4);
    for (i = 0; i < muNumChannels; i++) {
        PSTAnimChannel *pChannel = new PSTAnimChannel;
        mpChannelTable[i] = pChannel;
        if (mpChannelTable[i] == 0) {
            return 0;
        }
        if (Load__14PSTAnimChannelFP8PPakFile(mpChannelTable[i], pFile) == 0) {
            return 0;
        }
        float fFrames = GetNumFrames__14PSTAnimChannelFv(mpChannelTable[i]);
        unsigned int nFrames = (unsigned int)fFrames;
        if ((unsigned int)(unsigned short)m_unkA < (unsigned int)nFrames) {
            m_unkA = (short)nFrames;
        }
    }
    m_unk1 = 1;
    m_unk0 = 1;
    m_unk10 = 0.0f;
    unsigned short nMax = (unsigned short)m_unkA;
    m_unk14 = (float)nMax;
    return 1;
}

// FUNCTION: 0x00199F90 Clone__7PSTAnimFP7PSTAnim
void PSTAnim::Clone(PSTAnim *pSrc) {
    if (pSrc == 0) {
        CdsAssert("PSTAnim.cpp", 0x4C, "poSource");
    }
    m_unkC = 0.0f;
    m_unk18 = -1;
    m_unk1C = -1;
    m_unk2 = 0;
    m_unk3 = 1;
    muNumChannels = pSrc->muNumChannels;
    mpChannelTable = new PSTAnimChannel *[muNumChannels];
    unsigned int i = 0;
    if (mpChannelTable == 0) {
        CdsAssert("PSTAnim.cpp", 0x58, "mpChannelTable");
        i = 0;
    }
    for (i = 0; i < (unsigned char)muNumChannels; i++) {
        PSTAnimChannel *pSrcChannel = pSrc->mpChannelTable[i];
        if (pSrcChannel == 0) {
            CdsAssert("PSTAnim.cpp", 0x5F, "apSrcChannel");
        }
        PSTAnimChannel *pChannel = new PSTAnimChannel(*pSrcChannel);
        mpChannelTable[i] = pChannel;
        if (mpChannelTable[i] == 0) {
            CdsAssert("PSTAnim.cpp", 0x62, "mpChannelTable[auCount]");
        }
        float fFrames = GetNumFrames__14PSTAnimChannelFv(mpChannelTable[i]);
        unsigned int nFrames = (unsigned int)fFrames;
        if ((unsigned int)(unsigned short)m_unkA < (unsigned int)nFrames) {
            m_unkA = (short)nFrames;
        }
    }
    m_unk1 = 1;
    m_unk0 = 1;
    m_unk10 = 0.0f;
    unsigned short nMax = (unsigned short)m_unkA;
    m_unk14 = (float)nMax;
}

// FUNCTION: 0x0019A190 __dt__7PSTAnimFv
extern "C" PSTAnim *__dt__7PSTAnimFv(PSTAnim *pThis, short nFlag) {
    if (pThis != 0) {
        if (pThis->mpChannelTable != 0) {
            if (pThis->m_unk1 != 0) {
                for (unsigned int i = 0; i < pThis->muNumChannels; i++) {
                    PSTAnimChannel *pChannel = pThis->mpChannelTable[i];
                    if (pChannel != 0) {
                        __dt__14PSTAnimChannelFv(pChannel, 1);
                        pThis->mpChannelTable[i] = 0;
                    }
                }
                delete[] pThis->mpChannelTable;
                pThis->mpChannelTable = 0;
                pThis->m_unk1 = 0;
            }
        }
        if (nFlag > 0) {
            delete pThis;
        }
    }
    return pThis;
}

// FUNCTION: 0x0019A260 __ct__7PSTAnimFv
PSTAnim::PSTAnim() {
    sceVu0UnitMatrix(m_unk20);
    m_unkA = 0;
    m_unkC = 0.0f;
    muNumChannels = 0;
    mpChannelTable = 0;
    m_unk1 = 0;
    m_unk10 = 0.0f;
    m_unk14 = -1.0f;
    m_unk18 = -1;
    m_unk1C = -1;
    m_unk0 = 0;
    m_unk2 = 0;
    m_unk3 = 1;
}
