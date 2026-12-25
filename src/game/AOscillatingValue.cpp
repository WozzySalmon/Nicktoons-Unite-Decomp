// game/AOscillatingValue.cpp (0x7F1E6C70-0x7F1E6E18): the value animators
// AOscillatingValue and AGlowController (include/game/AOscillatingValue.h,
// include/game/AGlowController.h): a spring that pulls a value back to rest,
// advanced in fixed steps.

#include <new>
#include "game/AOscillatingValue.h"
#include "game/AGlowController.h"

AOscillatingValue::AOscillatingValue(TFLOAT a_fMin, TFLOAT a_fChangeAcc, TFLOAT a_fDuration)
{
    Init(a_fMin, a_fChangeAcc, a_fDuration);
}

AGlowController::AGlowController()
{
    m_fStepTime = -1.0f;
}

void AGlowController::Init(TFLOAT a_fMinMax, TFLOAT a_fChangeAcc, TFLOAT a_fDuration)
{
    m_fChangeAcceleration = a_fChangeAcc;
    m_fMinMax = a_fMinMax;
    m_fGlow = a_fMinMax;
    m_fVelocity = 0.0f;
    m_fTimeSinceStep = 0.0f;
    m_fStepTime = 1.0f / a_fDuration;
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

void AGlowController::Update(TFLOAT a_fDelta)
{
    if (m_fMinMax <= 0.0f)
        return;
    m_fTimeSinceStep = m_fTimeSinceStep + a_fDelta;
    if (m_fStepTime > m_fTimeSinceStep)
        return;
    TFLOAT fK = m_fChangeAcceleration;
    TFLOAT fStep = m_fStepTime;
    TFLOAT fTime = m_fTimeSinceStep;
    TFLOAT fVel = m_fVelocity;
    TFLOAT fPos = m_fGlow;
    do {
        fPos += fVel * fStep;
        fTime -= fStep;
        fVel -= fK * (fPos / m_fMinMax);
    } while (fStep <= fTime);
    m_fGlow = fPos;
    m_fVelocity = fVel;
    m_fTimeSinceStep = fTime;
}
