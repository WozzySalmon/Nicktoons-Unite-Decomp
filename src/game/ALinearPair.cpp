// Unit 0x7F1F6E18-0x7F1F700C: ALinearPair.
#include <new>
#include "toshi/TMemory.h"
#include "game/AWalkerShield.h"

ALinearPair::ALinearPair()
    : AAnimatedPair(), m_fUnkC(0.0f), m_fUnk10(0.0f)
{
}

ALinearPair::ALinearPair(TFLOAT a_fUnk0, TFLOAT a_fUnk4)
    : AAnimatedPair(), m_fUnkC(a_fUnk0), m_fUnk10(a_fUnk4)
{
}

void ALinearPair::Set(TFLOAT a_fFirst, TFLOAT a_fSecond)
{
    m_fUnkC = a_fFirst;
    m_fUnk10 = a_fSecond;
}

TFLOAT ALinearPair::GetUnkC() const
{
    return m_fUnkC;
}

void ALinearPair::Update(TFLOAT a_fDelta)
{
    if (m_fUnkC != 0.0f) {
        m_fUnk0 = m_fUnkC * a_fDelta + m_fUnk0;
        while (m_fUnk0 > 1.0f) {
            m_fUnk0 -= 1.0f;
        }
        while (m_fUnk0 < 0.0f) {
            m_fUnk0 += 1.0f;
        }
    }
    if (m_fUnk10 != 0.0f) {
        m_fUnk4 = m_fUnk10 * a_fDelta + m_fUnk4;
        while (m_fUnk4 > 1.0f) {
            m_fUnk4 -= 1.0f;
        }
        while (m_fUnk4 < 0.0f) {
            m_fUnk4 += 1.0f;
        }
    }
}
