// Unit 0x7F1F6C94-0x7F1F6E18: TUnk7F1F6C94.
#include <new>
#include "toshi/TMemory.h"
#include "game/AWalkerShield.h"
#include "game/TUnk7F1F6A24.h"

TUnk7F1F6C94::TUnk7F1F6C94(TFLOAT a_fDuration)
    : TUnk7F1F6A24(a_fDuration)
{
}

void TUnk7F1F6C94::Unk7F1F6ED4(TFLOAT a_fDelta)
{
    m_fElapsed += a_fDelta;
    while (!(m_fDuration > m_fElapsed)) {
        m_fElapsed -= m_fDuration;
        TINT iRandom;
        do {
            iRandom = ARandom::ms_pSingleton->m_oRandom.GetInt(m_oVector.Size());
        } while (iRandom == m_iIndex);
        m_iIndex = iRandom;
    }
    m_fUnk0 = m_oVector.At(m_iIndex).m_fFirst;
    m_fUnk4 = m_oVector.At(m_iIndex).m_fSecond;
}

TUnk7F1F6C94::~TUnk7F1F6C94()
{
}
