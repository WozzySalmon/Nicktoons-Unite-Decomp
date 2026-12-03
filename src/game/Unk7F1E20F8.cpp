// Unit 0x7F1E20F8-0x7F1E2298: TUnk7F1E20F8 (include/game/TUnk7F1E20F8.h), a
// random-walk value.
#include <new>
#include "game/TUnk7F1E20F8.h"
#include "game/ARandom.h"

TUnk7F1E20F8::TUnk7F1E20F8(TFLOAT a_fLimit, TFLOAT a_fMaxSpeed, TFLOAT a_fStep, TFLOAT a_fRate)
{
    Unk7F1E2128(a_fLimit, a_fMaxSpeed, a_fStep, a_fRate);
}

void TUnk7F1E20F8::Unk7F1E2128(TFLOAT a_fLimit, TFLOAT a_fMaxSpeed, TFLOAT a_fStep, TFLOAT a_fRate)
{
    m_fUnk00 = a_fLimit;
    m_fUnk04 = a_fMaxSpeed;
    m_fUnk08 = a_fStep;
    m_fUnk0C = 1.0f / a_fRate;
    Unk7F1E2168();
}

void TUnk7F1E20F8::Unk7F1E2168()
{
    m_fUnk18 = 0.0f;
    m_fUnk10 = 0.0f;
    m_fUnk14 = 0.0f;
}

void TUnk7F1E20F8::Unk7F1E2180(TFLOAT a_fDeltaTime)
{
    m_fUnk18 += a_fDeltaTime;
    if (!(m_fUnk0C >= m_fUnk18)) {
        do {
            m_fUnk18 -= m_fUnk0C;
            TINT iSign;
            if (m_fUnk10 > -m_fUnk00) {
                if (m_fUnk00 > m_fUnk10)
                    iSign = ARandom::GetSingleton()->m_oRandom.GetInt(2) != 0 ? 1 : -1;
                else
                    iSign = -1;
            } else
                iSign = 1;
            m_fUnk14 = (TFLOAT)iSign * m_fUnk08 + m_fUnk14;
        } while (m_fUnk0C < m_fUnk18);
    }
    if (!(m_fUnk04 >= m_fUnk14))
        m_fUnk14 = m_fUnk04;
    m_fUnk10 = m_fUnk14 * a_fDeltaTime + m_fUnk10;
}
