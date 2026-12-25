#include <new>
// TRenderName.h's two strings follow "bad_alloc" in the original's .rodata.
#include "toshi/TRenderName.h"
#include "game/APropTriggerEndLevel.h"

TDEFINE_CLASS(APropTriggerEndLevel, APropTrigger, 0x10000, 16);

void APropTriggerEndLevel::OnTouched(TObject &a_rObject, TVector4 *a_pUnk, void *a_pUnk2, void *a_pUnk3)
{
    if (AcceptsObject(a_rObject))
        ANickToonsWorldState::ms_pSingleton->FinishLevel(1);
}

void APropTriggerEndLevel::OnTriggered(ANTWorldEntity *a_pUnk, void *a_pUnk2)
{
    ANickToonsWorldState::ms_pSingleton->FinishLevel(1);
}
