// Unit 0x7F1F6A24-0x7F1F6C94: AKeyframedPair.
#include <new>
#include "toshi/TMemory.h"
#include "game/AKeyframedPair.h"

// ---------------------------------------------------------------------------
// The value driven by a vector of (duration, value) pairs.

// Unread constants (1/30 s and 0.0f) of a function the linker removed.
static TSTRIPPED TFLOAT AKeyframedPair_StrippedConstants(TBOOL a_bUnk) { return a_bUnk ? 1.0f / 30.0f : 0.0f; }

AKeyframedPair::AKeyframedPair(TFLOAT a_fDuration)
    : AAnimatedPair(), m_oVector(&g_oGlobalAllocator, 4, 4),
      m_fDuration(a_fDuration), m_fElapsed(0.0f), m_iIndex(0)
{
}

void AKeyframedPair::SetElapsed(TFLOAT a_fElapsed)
{
    m_fElapsed = a_fElapsed;
}

void AKeyframedPair::Add(TFLOAT a_fFirst, TFLOAT a_fSecond)
{
    TUnk7F1F6A94 oPair;
    oPair.m_fFirst = a_fFirst;
    oPair.m_fSecond = a_fSecond;
    m_oVector.PushBack(oPair);
}

void AKeyframedPair::SetIndex(TINT a_iIndex)
{
    m_iIndex = a_iIndex;
}

void AKeyframedPair::Update(TFLOAT a_fDelta)
{
    m_fElapsed += a_fDelta;
    while (m_fDuration <= m_fElapsed) {
        m_fElapsed -= m_fDuration;
        m_iIndex = (m_iIndex + 1) % m_oVector.Size();
    }
    m_fValue1 = m_oVector.At(m_iIndex).m_fFirst;
    m_fValue2 = m_oVector.At(m_iIndex).m_fSecond;
}
