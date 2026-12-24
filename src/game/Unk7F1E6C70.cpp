// game/Unk7F1E6C70.cpp (0x7F1E6C70-0x7F1E6E18): the value animators
// AOscillatingValue and TUnk7F1E6CA0 (include/game/AOscillatingValue.h,
// include/game/TUnk7F1E6CA0.h): a spring that pulls a value back to rest,
// advanced in fixed steps.

#include <new>
#include "game/AOscillatingValue.h"
#include "game/TUnk7F1E6CA0.h"

AOscillatingValue::AOscillatingValue(TFLOAT a_fMin, TFLOAT a_fChangeAcc, TFLOAT a_fDuration)
{
    Init(a_fMin, a_fChangeAcc, a_fDuration);
}

TUnk7F1E6CA0::TUnk7F1E6CA0()
{
    m_fUnk10 = -1.0f;
}

void TUnk7F1E6CA0::Init(TFLOAT a_fMinMax, TFLOAT a_fChangeAcc, TFLOAT a_fDuration)
{
    m_fUnk4 = a_fChangeAcc;
    m_fUnk0 = a_fMinMax;
    m_fUnk8 = a_fMinMax;
    m_fUnkC = 0.0f;
    m_fUnk14 = 0.0f;
    m_fUnk10 = 1.0f / a_fDuration;
}

void AOscillatingValue::StartAtMaximum()
{
    StartAt(1, m_fUnk0);
}

void AOscillatingValue::StartAt(TINT a_iMode, TFLOAT a_fValue)
{
    m_fUnk8 = m_fUnk0;
    m_fUnkC = 0.0f;
    m_fUnk14 = 0.0f;
    if (a_fValue < m_fUnk0) {
        do {
            Update(m_fUnk10);
        } while (a_fValue < m_fUnk8);
    }
    if (a_iMode == 0) {
        while (a_fValue > m_fUnk8)
            Update(m_fUnk10);
    }
}

void TUnk7F1E6CA0::Update(TFLOAT a_fDelta)
{
    if (m_fUnk0 <= 0.0f)
        return;
    m_fUnk14 = m_fUnk14 + a_fDelta;
    if (m_fUnk10 > m_fUnk14)
        return;
    TFLOAT fK = m_fUnk4;
    TFLOAT fStep = m_fUnk10;
    TFLOAT fTime = m_fUnk14;
    TFLOAT fVel = m_fUnkC;
    TFLOAT fPos = m_fUnk8;
    do {
        fPos += fVel * fStep;
        fTime -= fStep;
        fVel -= fK * (fPos / m_fUnk0);
    } while (fStep <= fTime);
    m_fUnk8 = fPos;
    m_fUnkC = fVel;
    m_fUnk14 = fTime;
}
