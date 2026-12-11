// Unit 0x7F1F6A24-0x7F1F6C94: TUnk7F1F6A24.
#include <new>
#include "toshi/TMemory.h"
#include "game/TUnk7F1F6A24.h"

// ---------------------------------------------------------------------------
// The value driven by a vector of (duration, value) pairs.

// Unread constants (1/30 s and 0.0f) of a function the linker removed.
static TSTRIPPED TFLOAT TUnk7F1F6A24_StrippedConstants(TBOOL a_bUnk) { return a_bUnk ? 1.0f / 30.0f : 0.0f; }

TUnk7F1F6A24::TUnk7F1F6A24(TFLOAT a_fDuration)
    : TUnk7F1F69B8(), m_oVector(&lbl_80197624, 4, 4),
      m_fDuration(a_fDuration), m_fElapsed(0.0f), m_iIndex(0)
{
}

void TUnk7F1F6A24::SetElapsed(TFLOAT a_fElapsed)
{
    m_fElapsed = a_fElapsed;
}

void TUnk7F1F6A24::Add(TFLOAT a_fFirst, TFLOAT a_fSecond)
{
    TUnk7F1F6A94 oPair;
    oPair.m_fFirst = a_fFirst;
    oPair.m_fSecond = a_fSecond;
    m_oVector.PushBack(oPair);
}

void TUnk7F1F6A24::SetIndex(TINT a_iIndex)
{
    m_iIndex = a_iIndex;
}

void TUnk7F1F6A24::Unk7F1F6ED4(TFLOAT a_fDelta)
{
    m_fElapsed += a_fDelta;
    while (!(m_fDuration > m_fElapsed)) {
        m_fElapsed -= m_fDuration;
        m_iIndex = (m_iIndex + 1) % m_oVector.Size();
    }
    m_fUnk0 = m_oVector.At(m_iIndex).m_fFirst;
    m_fUnk4 = m_oVector.At(m_iIndex).m_fSecond;
}
