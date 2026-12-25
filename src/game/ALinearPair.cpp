// Unit 0x7F1F6E18-0x7F1F700C: ALinearPair.
#include <new>
#include "toshi/TMemory.h"
#include "game/AWalkerShield.h"

ALinearPair::ALinearPair()
    : AAnimatedPair(), m_fSpeed1(0.0f), m_fSpeed2(0.0f)
{
}

ALinearPair::ALinearPair(TFLOAT a_fSpeed1, TFLOAT a_fSpeed2)
    : AAnimatedPair(), m_fSpeed1(a_fSpeed1), m_fSpeed2(a_fSpeed2)
{
}

void ALinearPair::Set(TFLOAT a_fFirst, TFLOAT a_fSecond)
{
    m_fSpeed1 = a_fFirst;
    m_fSpeed2 = a_fSecond;
}

TFLOAT ALinearPair::GetSpeed1() const
{
    return m_fSpeed1;
}

void ALinearPair::Update(TFLOAT a_fDelta)
{
    if (m_fSpeed1 != 0.0f) {
        m_fValue1 = m_fSpeed1 * a_fDelta + m_fValue1;
        while (m_fValue1 > 1.0f) {
            m_fValue1 -= 1.0f;
        }
        while (m_fValue1 < 0.0f) {
            m_fValue1 += 1.0f;
        }
    }
    if (m_fSpeed2 != 0.0f) {
        m_fValue2 = m_fSpeed2 * a_fDelta + m_fValue2;
        while (m_fValue2 > 1.0f) {
            m_fValue2 -= 1.0f;
        }
        while (m_fValue2 < 0.0f) {
            m_fValue2 += 1.0f;
        }
    }
}
