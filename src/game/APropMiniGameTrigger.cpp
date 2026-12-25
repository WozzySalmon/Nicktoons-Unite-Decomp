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
#include "game/ANickToonsWorldState.h"
#include "game/AEntityParams.h"

extern const TCHAR *g_apszMiniGameNames[3];

TDEFINE_CLASS(APropMiniGameTrigger, APropTrigger, 0x10000, 16);

APropMiniGameTrigger::APropMiniGameTrigger() : m_iMiniGame(4), m_iStarted(0) {}

APropMiniGameTrigger::~APropMiniGameTrigger() {}

void APropMiniGameTrigger::OnTouched(TObject &a_rObject, TVector4 *a_pPosition, TVector4 *a_pNormal, TPString8 *a_pGroup)
{
    if (!m_iStarted && AcceptsObject(a_rObject) && m_iMiniGame != 4) {
        OnTriggered(TNULL, TNULL);
        m_iStarted = 1;
    }
}

void APropMiniGameTrigger::OnTriggered(ANTWorldEntity *a_pActivator, void *a_pData)
{
    AGameState *pState = ANickToonsWorldState::ms_pSingleton;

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

// Last in the file: the strings come after the others in .rodata.
// The mini-games' names in the level files.
const TCHAR *g_apszMiniGameNames[3] = {
    "rat_catching",
    "rebel_finding",
    "sandy_escort",
};
