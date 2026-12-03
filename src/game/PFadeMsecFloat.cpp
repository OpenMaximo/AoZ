class PFadeMsecFloat {
public:
    PFadeMsecFloat();
    bool FadeMsecFloatUpdate(unsigned int nNow);
    bool FadeMsecFloatPrep(float fStart, float fEnd, unsigned int nStartMs, unsigned int nDurMs);

    float m_fCur;                       // 0x00
    float m_fStart;                     // 0x04
    float m_fEnd;                       // 0x08
    unsigned int m_nStartMs;            // 0x0C
    unsigned int m_nDurMs;              // 0x10
    float m_fRate;                      // 0x14, change per msec
    bool m_bActive;                     // 0x18
};

// FUNCTION: 0x00218120 FadeMsecFloatUpdate__14PFadeMsecFloatFUi
bool PFadeMsecFloat::FadeMsecFloatUpdate(unsigned int nNow) {
    if (!m_bActive) {
        return false;
    }
    if (nNow >= m_nStartMs + m_nDurMs) {
        m_fCur = m_fEnd;
        m_bActive = false;
    } else {
        if (nNow <= m_nStartMs) {
            return false;
        }
        unsigned int nElapsed = nNow - m_nStartMs;
        m_fCur = m_fStart + (float)nElapsed * m_fRate;
    }
    return true;
}

// FUNCTION: 0x002181C0 FadeMsecFloatPrep__14PFadeMsecFloatFffUiUi
bool PFadeMsecFloat::FadeMsecFloatPrep(float fStart, float fEnd, unsigned int nStartMs, unsigned int nDurMs) {
    m_fCur = fStart;
    m_fStart = fStart;
    m_fEnd = fEnd;
    m_nStartMs = nStartMs;
    m_nDurMs = nDurMs;
    m_bActive = true;
    if (m_nDurMs == 0) {
        m_nDurMs = 1;
    }
    if (fEnd == fStart) {
        m_bActive = false;
        return false;
    }
    m_fRate = (m_fEnd - m_fStart) / (float)m_nDurMs;
    return true;
}

// FUNCTION: 0x00218260 __ct__14PFadeMsecFloatFv
PFadeMsecFloat::PFadeMsecFloat() {
    m_fCur = 0.0f;
    m_fStart = 0.0f;
    m_fEnd = 0.0f;
    m_bActive = false;
    m_nStartMs = 0;
    m_nDurMs = 0;
    m_fRate = 0.0f;
}
