#include <new>
// Nothing here uses it, but the original's .rodata has its
// "[ERROR] %s is to long..." after "bad_alloc".
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "toshi/TPString8.h"
#include "toshi/TStringManager.h"
#include "game/APropMiniGameTrigger.h"
#include "game/ADPL1RatCatchingState.h"
#include "game/ASBL1RebelFindingState.h"
#include "game/ASBL1SandyEscortState.h"
#include "game/AWorldStateView.h"
#include "game/AEntityParams.h"

// The three mini-game names, followed by one more string in another unit.
extern const TCHAR *g_apszMiniGameNames[4];

TDEFINE_CLASS(APropMiniGameTrigger, APropTrigger, 0x10000, 16);

APropMiniGameTrigger::APropMiniGameTrigger() : m_iMiniGame(4), m_iStarted(0) {}

APropMiniGameTrigger::~APropMiniGameTrigger() {}

void APropMiniGameTrigger::OnTouched(TObject &a_rObject, TVector4 *a_pUnk, void *a_pUnk2, void *a_pUnk3)
{
    if (!m_iStarted && AcceptsObject(a_rObject) && m_iMiniGame != 4) {
        OnTriggered(TNULL, TNULL);
        m_iStarted = 1;
    }
}

void APropMiniGameTrigger::OnTriggered(ANTWorldEntity *a_pUnk, void *a_pUnk2)
{
    AGameState *pState = (AGameState *)AWorldStateView::ms_pSingleton;

    switch (m_iMiniGame) {
    case 0:
        pState->AddChildState(new ADPL1RatCatchingState());
        break;
    case 1:
        pState->AddChildState(new ASBL1RebelFindingState());
        break;
    case 2:
        pState->AddChildState(new ASBL1SandyEscortState());
        break;
    }
}

void APropMiniGameTrigger::ProcessParams(AEntityParams *a_pProperties)
{
    APropTrigger::ProcessParams(a_pProperties);

    TPString8 strName;
    a_pProperties->GetValue(strName, "MiniGame");
    m_iMiniGame = GetMiniGameType(strName.GetString8().m_pBuffer);
}

TINT APropMiniGameTrigger::GetMiniGameType(const TCHAR *a_szName)
{
    for (TINT i = 0; i < 3; i++) {
        if (TStringManager::String8CompareNoCase(g_apszMiniGameNames[i], a_szName, -1) == 0)
            return i;
    }
    return 4;
}

// The original's .rodata has these three property names after "MiniGame" and
// before the vtables, and its mini-game name table in .data points at them.
// They are named so that table can still refer to them after this unit is
// linked (the original labels are renamed to these names in link.json).
extern const TCHAR g_szRatCatching[] = "rat_catching";
extern const TCHAR g_szRebelFinding[] = "rebel_finding";
extern const TCHAR g_szSandyEscort[] = "sandy_escort";
