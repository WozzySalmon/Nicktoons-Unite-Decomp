// Unit 0x7F087F70-0x7F0882E4: a player component derived from ATargetMarkers
// (include/game/ATargetMarkers.h).

#include <new>
// The original's .rodata is "bad_alloc", "" and the error string.
#include "toshi/TRenderName.h"
#include "game/ACleftMarkers.h"
#include "game/ANTWorldEntity.h"
#include "game/APropValve.h"
#include "game/APropInteractable.h"
#include "game/ANTCharEntity.h"
#include "game/AWeaponManager.h"
#include "game/AParticleMarker.h"
#include "toshi/TMemory.h"
#include "toshi/TPString8Static.h"

// The "prop_clef" name (the static at 0x80126CF8).
static TPString8Static s_strPropClef = "prop_clef";

ACleftMarkers::ACleftMarkers(ANTWorldEntity *a_pOwner)
    : ATargetMarkers(a_pOwner)
{
}

ACleftMarkers::~ACleftMarkers() {}

TFLOAT ACleftMarkers::GetRange()
{
    return GetOwner()->m_fEntityRadius + 1.0f;
}

void *ACleftMarkers::CreateMarker()
{
    return new AParticleMarker(4, s_strPropClef.m_oString, 2, 0.333f, 1.0f);
}

TINT ACleftMarkers::GetMode()
{
    AWeaponManager *pManager = AWeaponManager::ms_pSingleton;
    if (!pManager->IsUnlocked(AWeaponManager::GetWeaponOwner(14), 14))
        return 0;
    if (((ANTCharEntity *)GetTimmy())->m_iWeapon != 2 || GetOwner() != GetTimmy())
        return 1;
    return 2;
}

TINT ACleftMarkers::RateTarget(ANTWorldEntity &a_rTarget)
{
    if (a_rTarget.IsA(&APropValve::ms_oClass))
        return a_rTarget.CanInteract() ? 2 : 0;
    if (a_rTarget.IsA(&APropInteractable::ms_oClass))
        return ((APropInteractable &)a_rTarget).CanBePickedUp() ? 2 : 0;
    return 0;
}
