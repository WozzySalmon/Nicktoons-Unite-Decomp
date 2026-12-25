// game/AOscillatingValue.cpp (0x7F1E6C70-0x7F1E6E18): the value animators
// AOscillatingValue and AOscillatingValue (include/game/AOscillatingValue.h,
// include/game/AOscillatingValue.h): a spring that pulls a value back to rest,
// advanced in fixed steps.

#include <new>
#include "game/AOscillatingValue.h"

AOscillatingValue::AOscillatingValue(TFLOAT a_fMin, TFLOAT a_fChangeAcc, TFLOAT a_fDuration)
{
    Init(a_fMin, a_fChangeAcc, a_fDuration);
}

AOscillatingValue::AOscillatingValue()
{
    m_fStep = -1.0f;
}

void AOscillatingValue::Init(TFLOAT a_fMinMax, TFLOAT a_fChangeAcc, TFLOAT a_fDuration)
{
    m_fPull = a_fChangeAcc;
    m_fLimit = a_fMinMax;
    m_fValue = a_fMinMax;
    m_fSpeed = 0.0f;
    m_fTimeLeft = 0.0f;
    m_fStep = 1.0f / a_fDuration;
}

void AOscillatingValue::StartAtMaximum()
{
    StartAt(1, m_fLimit);
}

void AOscillatingValue::StartAt(TINT a_iMode, TFLOAT a_fValue)
{
    m_fValue = m_fLimit;
    m_fSpeed = 0.0f;
    m_fTimeLeft = 0.0f;
    if (a_fValue < m_fLimit) {
        do {
            Update(m_fStep);
        } while (a_fValue < m_fValue);
    }
    if (a_iMode == 0) {
        while (a_fValue > m_fValue)
            Update(m_fStep);
    }
}

void AOscillatingValue::Update(TFLOAT a_fDelta)
{
    if (m_fLimit <= 0.0f)
        return;
    m_fTimeLeft = m_fTimeLeft + a_fDelta;
    if (m_fStep > m_fTimeLeft)
        return;
    TFLOAT fK = m_fPull;
    TFLOAT fStep = m_fStep;
    TFLOAT fTime = m_fTimeLeft;
    TFLOAT fVel = m_fSpeed;
    TFLOAT fPos = m_fValue;
    do {
        fPos += fVel * fStep;
        fTime -= fStep;
        fVel -= fK * (fPos / m_fLimit);
    } while (fStep <= fTime);
    m_fValue = fPos;
    m_fSpeed = fVel;
    m_fTimeLeft = fTime;
}
