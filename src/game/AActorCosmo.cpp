// Unit 0x7F19E894-0x7F19EB88 (was game/AActorCosmo.cpp): AActorCosmo
// (include/game/AActorCosmo.h).

#include <new>
// Nothing here uses it, but the original's .rodata has TRenderName's
// "[ERROR]" string after "bad_alloc" (at 0x8008F2F8), so the file includes
// it or a header that does.
#include "toshi/TRenderName.h"
#include "toshi/TPString8Static.h"
#include "game/AActorCosmo.h"
#include "game/AApplication.h"
#include "game/ASSeqState.h"
#include "game/AGameStateController.h"

// The pooled name is this unit's own TPString8Static at 0x8012C0FC.
static TPString8Static s_strActorCosmo = "actor_cosmo";

TDEFINE_CLASS(AActorCosmo, AActorTokenMiniGame, 0x10000, 16);

AActorCosmo::AActorCosmo()
    : AActorTokenMiniGame(s_strActorCosmo.m_oString)
{
    m_strActorName = "cosmo";
}

void AActorCosmo::OnTalkFinished(void *a_pSender, TINT a_iMessage, TVector4 *a_pOut)
{
    TString8 sName("L9_CS2");
    AGameStateController::ms_pSingleton->PushState(new ASSeqState(sName, 1));
}
