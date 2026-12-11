// Unit 0x7F1F6E18-0x7F1F700C: TUnk7F1F6E64.
#include <new>
#include "toshi/TMemory.h"
#include "game/AWalkerShield.h"

TUnk7F1F6E64::TUnk7F1F6E64()
    : TUnk7F1F69B8(), m_fUnkC(0.0f), m_fUnk10(0.0f)
{
}

TUnk7F1F6E64::TUnk7F1F6E64(TFLOAT a_fUnk0, TFLOAT a_fUnk4)
    : TUnk7F1F69B8(), m_fUnkC(a_fUnk0), m_fUnk10(a_fUnk4)
{
}

void TUnk7F1F6E64::Set(TFLOAT a_fFirst, TFLOAT a_fSecond)
{
    m_fUnkC = a_fFirst;
    m_fUnk10 = a_fSecond;
}

TFLOAT TUnk7F1F6E64::GetUnkC() const
{
    return m_fUnkC;
}

void TUnk7F1F6E64::Unk7F1F6ED4(TFLOAT a_fDelta)
{
    if (m_fUnkC != 0.0f) {
        m_fUnk0 = m_fUnkC * a_fDelta + m_fUnk0;
        if (!(m_fUnk0 <= 1.0f)) {
            TFLOAT fValue = m_fUnk0;
            do {
                fValue -= 1.0f;
            } while (fValue > 1.0f);
            m_fUnk0 = fValue;
        }
        if (!(m_fUnk0 >= 0.0f)) {
            TFLOAT fValue = m_fUnk0;
            do {
                fValue += 1.0f;
            } while (fValue < 0.0f);
            m_fUnk0 = fValue;
        }
    }
    if (m_fUnk10 != 0.0f) {
        m_fUnk4 = m_fUnk10 * a_fDelta + m_fUnk4;
        if (!(m_fUnk4 <= 1.0f)) {
            TFLOAT fValue = m_fUnk4;
            do {
                fValue -= 1.0f;
            } while (fValue > 1.0f);
            m_fUnk4 = fValue;
        }
        if (!(m_fUnk4 >= 0.0f)) {
            TFLOAT fValue = m_fUnk4;
            do {
                fValue += 1.0f;
            } while (fValue < 0.0f);
            m_fUnk4 = fValue;
        }
    }
}
