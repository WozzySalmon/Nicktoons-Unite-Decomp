#include <new>
// TRenderName.h's two strings follow "bad_alloc" in the original's .rodata.
#include "toshi/TRenderName.h"
#include "game/APropTriggerEndLevel.h"

TDEFINE_CLASS(APropTriggerEndLevel, APropTrigger, 0x10000, 16);

void APropTriggerEndLevel::OnTouched(TObject &a_rObject, TVector4 *a_pPosition, TVector4 *a_pNormal, TPString8 *a_pGroup)
{
    if (AcceptsObject(a_rObject))
        ANickToonsWorldState::ms_pSingleton->FinishLevel(1);
}

void APropTriggerEndLevel::OnTriggered(ANTWorldEntity *a_pActivator, void *a_pData)
{
    ANickToonsWorldState::ms_pSingleton->FinishLevel(1);
}
