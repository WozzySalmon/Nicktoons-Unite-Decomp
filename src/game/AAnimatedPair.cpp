// Unit 0x7F1F69B8-0x7F1F6A24: AAnimatedPair (include/game/AWalkerShield.h),
// the first of the five source files that were game/AWalkerShield.cpp.
#include <new>
#include "toshi/TMemory.h"
#include "game/AWalkerShield.h"

// ---------------------------------------------------------------------------
// The value with two floats and a vtable at 0x8.

AAnimatedPair::AAnimatedPair()
    : m_fValue1(0.0f), m_fValue2(0.0f)
{
}

void AAnimatedPair::Reset()
{
    m_fValue1 = 0.0f;
    m_fValue2 = 0.0f;
}
