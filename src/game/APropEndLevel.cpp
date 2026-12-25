// game/APropEndLevel.cpp (0x7F12ADAC-0x7F12B05C, was game/APropEndLevel.cpp):
// APropEndLevel (include/game/APropEndLevel.h). The DoodleBob state objects
// before it are another source file (game/ADoodleLure.cpp).

#include <new>
// The original's .rodata has TRenderName's "" and "[ERROR]" strings after
// "bad_alloc", as in game/AGameState.cpp.
#include "toshi/TRenderName.h"
#include "game/AEntityParams.h"
#include "game/ANickToonsWorldState.h"
#include "game/APropEndLevel.h"

TDEFINE_CLASS(APropEndLevel, AWorldPropStatic, 0x10000, 16);

APropEndLevel::APropEndLevel()
{
    m_iShowGoddard = 1;
}

APropEndLevel::~APropEndLevel()
{
}

void APropEndLevel::HandleMessage(void *a_pSender, TINT a_iMessage, TVector4 *a_pPosition)
{
    if (a_iMessage == 0x8E)
        ANickToonsWorldState::ms_pSingleton->FinishLevel(m_iShowGoddard);
}

void APropEndLevel::ProcessParams(AEntityParams *a_pProperties)
{
    a_pProperties->GetIntAsBool(m_iShowGoddard, "ShowGoddard");
    AWorldPropStatic::ProcessParams(a_pProperties);
}
