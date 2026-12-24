// Unit 0x7F1E20F8-0x7F1E2298: AWanderingValue (include/game/AWanderingValue.h), a
// random-walk value.
#include <new>
#include "game/AWanderingValue.h"
#include "game/ARandom.h"

AWanderingValue::AWanderingValue(TFLOAT a_fLimit, TFLOAT a_fMaxSpeed, TFLOAT a_fStep, TFLOAT a_fRate)
{
    Init(a_fLimit, a_fMaxSpeed, a_fStep, a_fRate);
}

void AWanderingValue::Init(TFLOAT a_fLimit, TFLOAT a_fMaxSpeed, TFLOAT a_fStep, TFLOAT a_fRate)
{
    m_fLimit = a_fLimit;
    m_fMaxSpeed = a_fMaxSpeed;
    m_fSpeedChange = a_fStep;
    m_fStepTime = 1.0f / a_fRate;
    Reset();
}

void AWanderingValue::Reset()
{
    m_fTimeSinceStep = 0.0f;
    m_fValue = 0.0f;
    m_fSpeed = 0.0f;
}

void AWanderingValue::Update(TFLOAT a_fDeltaTime)
{
    m_fTimeSinceStep += a_fDeltaTime;
    while (m_fStepTime < m_fTimeSinceStep) {
        m_fTimeSinceStep -= m_fStepTime;
        TINT iSign;
        if (-m_fLimit >= m_fValue)
            iSign = 1;
        else if (m_fLimit > m_fValue)
            iSign = ARandom::GetSingleton()->m_oRandom.GetInt(2) == 0 ? -1 : 1;
        else
            iSign = -1;
        m_fSpeed = (TFLOAT)iSign * m_fSpeedChange + m_fSpeed;
    }
    if (m_fMaxSpeed < m_fSpeed)
        m_fSpeed = m_fMaxSpeed;
    m_fValue = m_fSpeed * a_fDeltaTime + m_fValue;
}
