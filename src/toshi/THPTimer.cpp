// Unit 0x7F28EFB8-0x7F28F0F4: Toshi's high-precision timer (OpenJPOG's
// THPTimer.cpp on the OS's time base; include/toshi/THPTimer.h).

#include <new>
#include "toshi/THPTimer.h"
#include "toshi/TMemory.h"

// The SDK's bus clock, a low-memory global at 0x800000F8 (see CLAUDE.md).
extern "C" TUINT __OSBusClock[];

TBOOL THPTimer::ms_bUseFixedDelta = TFALSE;
TFLOAT THPTimer::ms_fFixedDelta = 0.0f;

THPTimer::THPTimer()
{
    Reset();
}

THPTimer::~THPTimer()
{
}

void THPTimer::Reset()
{
    m_uiCurrentTime = 0;
    m_uiOldTime = 0;
    m_fDelta = 0.0f;
}

void THPTimer::Update()
{
    m_uiOldTime = m_uiCurrentTime;
    TUINT32 uiTime = GetRaw32();
    TUINT32 uiClock = __OSBusClock[0] / 4;
    m_uiCurrentTime = uiTime;
    m_fDelta = (TFLOAT)(uiTime - m_uiOldTime) / (TFLOAT)uiClock;
    m_fCurrent = (TFLOAT)uiTime / (TFLOAT)uiClock;
}

TFLOAT THPTimer::GetDelta() const
{
    return ms_bUseFixedDelta ? ms_fFixedDelta : m_fDelta;
}
