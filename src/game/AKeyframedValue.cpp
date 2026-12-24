// Unit 0x7F1E4F50-0x7F1E50DC: a value moved through keyframes, AKeyframedValue
// (include/game/AKeyframedValue.h).

#pragma implementation "AKeyframedValue.h"

#include <new>
#include "toshi/TMemory.h"
#include "game/AKeyframedValue.h"

AKeyframedValue::AKeyframedValue(TFLOAT a_fStart)
    : m_fStart(a_fStart)
{
    ClearKeys();
}

void AKeyframedValue::AddKey(TFLOAT a_fRate, TFLOAT a_fTarget)
{
    GetKey(m_iNumKeys)->m_fRate = a_fRate;
    GetKey(m_iNumKeys)->m_fTarget = a_fTarget;
    if (m_iNumKeys == 0)
        GetKey(0)->m_bRising = a_fTarget >= m_fStart;
    else
        GetKey(m_iNumKeys)->m_bRising = a_fTarget >= GetKey(m_iNumKeys - 1)->m_fTarget;
    m_iNumKeys++;
}

void AKeyframedValue::ClearKeys()
{
    m_iNumKeys = 0;
    Reset();
}

void AKeyframedValue::Reset()
{
    m_iCurrent = 0;
    m_fUnk38 = m_fStart;
}

void AKeyframedValue::Update(TFLOAT a_fDelta)
{
    TINT iCurrent = m_iCurrent;
    if (m_iNumKeys > iCurrent) {
        Key *pKey = &m_aKeys[iCurrent];
        m_fUnk38 = pKey->m_fRate * a_fDelta + m_fUnk38;
        if (pKey->m_bRising) {
            if (pKey->m_fTarget <= m_fUnk38)
                m_iCurrent = iCurrent + 1;
        } else {
            if (pKey->m_fTarget >= m_fUnk38)
                m_iCurrent = iCurrent + 1;
        }
    }
}
