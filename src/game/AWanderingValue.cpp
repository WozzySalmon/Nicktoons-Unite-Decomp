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
    m_fUnk00 = a_fLimit;
    m_fUnk04 = a_fMaxSpeed;
    m_fUnk08 = a_fStep;
    m_fUnk0C = 1.0f / a_fRate;
    Reset();
}

void AWanderingValue::Reset()
{
    m_fUnk18 = 0.0f;
    m_fUnk10 = 0.0f;
    m_fUnk14 = 0.0f;
}

void AWanderingValue::Update(TFLOAT a_fDeltaTime)
{
    m_fUnk18 += a_fDeltaTime;
    while (m_fUnk0C < m_fUnk18) {
        m_fUnk18 -= m_fUnk0C;
        TINT iSign;
        if (-m_fUnk00 >= m_fUnk10)
            iSign = 1;
        else if (m_fUnk00 > m_fUnk10)
            iSign = ARandom::GetSingleton()->m_oRandom.GetInt(2) == 0 ? -1 : 1;
        else
            iSign = -1;
        m_fUnk14 = (TFLOAT)iSign * m_fUnk08 + m_fUnk14;
    }
    if (m_fUnk04 < m_fUnk14)
        m_fUnk14 = m_fUnk04;
    m_fUnk10 = m_fUnk14 * a_fDeltaTime + m_fUnk10;
}
