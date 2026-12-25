// Unit 0x7F1A1094-0x7F1A1360 (was game/AActorSandy.cpp): AActorSandy
// (include/game/AActorSandy.h).

#include <new>
// Nothing here uses it, but the original's .rodata has TRenderName's
// "[ERROR]" string after "bad_alloc" (at 0x80091010), so the file includes
// it or a header that does.
#include "toshi/TRenderName.h"
#include "game/AActorSandy.h"
#include "game/AApplication.h"
#include "game/ASSeqState.h"
#include "toshi/TPString8Static.h"
#include "game/AGameStateController.h"

// The pooled name is this unit's own TPString8Static at 0x8012C318.
// symbols.txt calls it s_strActorSandy after link_unit.py renames the label.
static TPString8Static s_strActorSandy = "sandy";

TDEFINE_CLASS(AActorSandy, AActorTokenMiniGame, 0x10000, 16);

AActorSandy::AActorSandy()
    : AActorTokenMiniGame(s_strActorSandy.m_oString)
{
}

void AActorSandy::OnTalkFinished(void *a_pSender, TINT a_iMessage, TVector4 *a_pOut)
{
    TString8 oName("L5_CS2", 0);
    AGameStateController *pSingleton = AGameStateController::ms_pSingleton;
    ASSeqState *pState = new ASSeqState(oName, 1);
    pSingleton->PushState(pState);
}
