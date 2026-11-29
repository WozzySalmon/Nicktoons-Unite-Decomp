#include <new>
// TRenderName.h's two strings follow "bad_alloc" in the original's .rodata.
#include "toshi/TRenderName.h"
#include "game/APropTriggerEndLevel.h"

TDEFINE_CLASS(APropTriggerEndLevel, APropTrigger, 0x10000, 16);

void APropTriggerEndLevel::Unk7F0836B8(TObject &a_rObject, TVector4 *a_pUnk, void *a_pUnk2, void *a_pUnk3)
{
    if (Unk7F153FCC(a_rObject))
        TUnk80195958::ms_pSingleton->Unk7F06EFE8(1);
}

void APropTriggerEndLevel::Unk7F08467C(ANTWorldEntity *a_pUnk, void *a_pUnk2)
{
    TUnk80195958::ms_pSingleton->Unk7F06EFE8(1);
}
