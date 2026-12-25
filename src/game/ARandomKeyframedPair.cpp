// Unit 0x7F1F6C94-0x7F1F6E18: ARandomKeyframedPair.
#include <new>
#include "toshi/TMemory.h"
#include "game/AWalkerShield.h"
#include "game/AKeyframedPair.h"

ARandomKeyframedPair::ARandomKeyframedPair(TFLOAT a_fDuration)
    : AKeyframedPair(a_fDuration)
{
}

void ARandomKeyframedPair::Update(TFLOAT a_fDelta)
{
    m_fElapsed += a_fDelta;
    while (m_fDuration <= m_fElapsed) {
        m_fElapsed -= m_fDuration;
        TINT iRandom;
        do {
            iRandom = ARandom::ms_pSingleton->m_oRandom.GetInt(m_oVector.Size());
        } while (iRandom == m_iIndex);
        m_iIndex = iRandom;
    }
    m_fValue1 = m_oVector.At(m_iIndex).m_fFirst;
    m_fValue2 = m_oVector.At(m_iIndex).m_fSecond;
}

ARandomKeyframedPair::~ARandomKeyframedPair()
{
}
