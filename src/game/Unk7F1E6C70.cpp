// game/Unk7F1E6C70.cpp (0x7F1E6C70-0x7F1E6E18): the value animators
// TUnk7F1E6C70 and TUnk7F1E6CA0 (include/game/TUnk7F1E6C70.h,
// include/game/TUnk7F1E6CA0.h): a spring that pulls a value back to rest,
// advanced in fixed steps.

#include <new>
#include "game/TUnk7F1E6C70.h"
#include "game/TUnk7F1E6CA0.h"

TUnk7F1E6C70::TUnk7F1E6C70(TFLOAT a_fMin, TFLOAT a_fChangeAcc, TFLOAT a_fDuration)
{
    Unk7F1E6CB4(a_fMin, a_fChangeAcc, a_fDuration);
}

TUnk7F1E6CA0::TUnk7F1E6CA0()
{
    m_fUnk10 = -1.0f;
}

void TUnk7F1E6CA0::Unk7F1E6CB4(TFLOAT a_fMinMax, TFLOAT a_fChangeAcc, TFLOAT a_fDuration)
{
    m_fUnk4 = a_fChangeAcc;
    m_fUnk0 = a_fMinMax;
    m_fUnk8 = a_fMinMax;
    m_fUnkC = 0.0f;
    m_fUnk14 = 0.0f;
    m_fUnk10 = 1.0f / a_fDuration;
}

void TUnk7F1E6C70::Unk7F1E6CE4()
{
    Unk7F1E6D0C(1, m_fUnk0);
}

void TUnk7F1E6C70::Unk7F1E6D0C(TINT a_iMode, TFLOAT a_fValue)
{
    m_fUnk8 = m_fUnk0;
    m_fUnkC = 0.0f;
    m_fUnk14 = 0.0f;
    if (!(a_fValue >= m_fUnk0)) {
        do {
            Unk7F1E6DA4(m_fUnk10);
        } while (a_fValue < m_fUnk8);
    }
    if (a_iMode == 0) {
        while (a_fValue > m_fUnk8)
            Unk7F1E6DA4(m_fUnk10);
    }
}

void TUnk7F1E6CA0::Unk7F1E6DA4(TFLOAT a_fDelta)
{
    if (m_fUnk0 <= 0.0f)
        return;
    m_fUnk14 = m_fUnk14 + a_fDelta;
    if (m_fUnk10 > m_fUnk14)
        return;
    TFLOAT fTime = m_fUnk14;
    TFLOAT fPos = m_fUnk8;
    TFLOAT fVel = m_fUnkC;
    do {
        fPos = fVel * m_fUnk10 + fPos;
        fTime -= m_fUnk10;
        fVel -= m_fUnk4 * (fPos / m_fUnk0);
    } while (m_fUnk10 <= fTime);
    m_fUnk14 = fTime;
    m_fUnk8 = fPos;
    m_fUnkC = fVel;
}
