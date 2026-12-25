// Unit 0x7F0063EC-0x7F00668C (was game/ALoadTimeProfiler.cpp): ALoadTimeProfiler
// (include/game/ALoadTimeProfiler.h), as in OpenBarnyard.

#include <new>
#include "game/ALoadTimeProfiler.h"

TDEFINE_CLASS(ALoadTimeProfiler, TObject, 0x10000, 4);

// The three members before the array are stored before it, so they are
// set in the initialiser list (OpenBarnyard sets them in the body).
ALoadTimeProfiler::ALoadTimeProfiler()
    : m_pTimer(TNULL), m_iUnk0C(0), m_iUnk10(0), m_aProfiles(10, 0)
{
    m_pTimer = new THPTimer();
    m_bUnkA4 = TTRUE;
}

ALoadTimeProfiler::~ALoadTimeProfiler()
{
    if (m_pTimer)
        delete m_pTimer;

    m_pTimer = TNULL;
}

void ALoadTimeProfiler::Print(const TCHAR *a_szFormat, ...)
{
}
