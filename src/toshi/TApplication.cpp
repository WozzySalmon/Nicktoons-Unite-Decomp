// Unit 0x7F28E1AC-0x7F28E3DC (split from game/Unk7F28DF4C.cpp): Toshi's
// application base class, as in OpenJPOG.

#include "toshi/TApplication.h"
#include "toshi/TKernelInterface.h"
#include "toshi/TMemory.h"

// OpenJPOG's inline TApplication::IsDestroyed, as a static function: see the
// note in TApplication.h. Execute's loop and OnUpdate's 0/1 only match when
// the test goes through an inline function.
static inline TBOOL IsDestroyed(const TApplication *a_pApp)
{
    return a_pApp->m_uiState & TApplication::TApplicationFlag_Destroyed;
}

TApplication::TApplication()
{
    m_uiState = 0;
    m_bVerbose = TTRUE;
    m_bShowConsole = TTRUE;
}

TApplication::~TApplication()
{
}

TBOOL TApplication::Execute()
{
    // The kernel's Update returns nothing here (OpenJPOG's returns TTRUE and
    // is the loop's test). GCC lays the loop out like the original's only
    // with the update in the loop's test.
    while (g_pKernel->Update(), OnUpdate(g_pKernel->GetSystemTimer()->GetDelta())) {
        if (IsDestroyed(this))
            break;
    }
    if (!OnDestroy())
        return TFALSE;
    return TTRUE;
}

TBOOL TApplication::Create(const TCHAR *a_szName, TINT argc, TCHAR **argv)
{
    m_oName = a_szName;
    if (!OnCreate(argc, argv))
        return TFALSE;
    return TTRUE;
}

void TApplication::Destroy()
{
    m_uiState |= TApplicationFlag_Destroyed;
}

TBOOL TApplication::OnCreate(TINT argc, TCHAR **argv)
{
    m_uiState |= TApplicationFlag_Created;
    return TTRUE;
}

TBOOL TApplication::OnUpdate(TFLOAT a_fDeltaTime)
{
    return !IsDestroyed(this);
}

TBOOL TApplication::OnDestroy()
{
    m_oName = TString8();
    return TTRUE;
}
