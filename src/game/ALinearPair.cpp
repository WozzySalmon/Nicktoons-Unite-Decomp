// Unit 0x7F1F6E18-0x7F1F700C: ALinearPair.
#include <new>
#include "toshi/TMemory.h"
#include "game/AWalkerShield.h"

ALinearPair::ALinearPair()
    : AAnimatedPair(), m_fSpeed1(0.0f), m_fSpeed2(0.0f)
{
}

ALinearPair::ALinearPair(TFLOAT a_fUnk0, TFLOAT a_fUnk4)
    : AAnimatedPair(), m_fSpeed1(a_fUnk0), m_fSpeed2(a_fUnk4)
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
        m_fUnk0 = m_fSpeed1 * a_fDelta + m_fUnk0;
        while (m_fUnk0 > 1.0f) {
            m_fUnk0 -= 1.0f;
        }
        while (m_fUnk0 < 0.0f) {
            m_fUnk0 += 1.0f;
        }
    }
    if (m_fSpeed2 != 0.0f) {
        m_fUnk4 = m_fSpeed2 * a_fDelta + m_fUnk4;
        while (m_fUnk4 > 1.0f) {
            m_fUnk4 -= 1.0f;
        }
        while (m_fUnk4 < 0.0f) {
            m_fUnk4 += 1.0f;
        }
    }
}
