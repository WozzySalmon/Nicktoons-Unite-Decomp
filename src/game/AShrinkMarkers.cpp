// Unit 0x7F08A78C-0x7F08ADB0: two player components derived from
// ATargetMarkers (include/game/ATargetMarkers.h).

#include <new>
#include "toshi/Defines.h"

// The original's .rodata has an empty string between "bad_alloc" and the
// "[ERROR]..." text: a function the linker removed.
const char *AShrinkMarkers_Stripped() TSTRIPPED;
const char *AShrinkMarkers_Stripped() { return ""; }

#include "game/AShrinkMarkers.h"
#include "toshi/TRenderName.h"
#include "game/ANTEntityManager.h"
#include "game/ANTWorldEntity.h"
#include "game/AEnemy.h"
#include "game/AJellyFishHarvester.h"
#include "game/AWeaponManager.h"
#include "game/APlayerManager.h"
#include "game/AGameplayData.h"
#include "toshi/TMemory.h"

// ADanny::ms_oClass. Not through game/ADanny.h: its headers leave the
// ARibbonParticlesView effect names in this unit's .rodata, which the original's
// doesn't have.
extern TClass g_oDannyClass __asm__("_6ADanny.ms_oClass");

// The 0x50-byte object slot 4 allocates (constructor AShrinkMarker::AShrinkMarker, in the
// next unit).
class AShrinkMarker {
public:
    AShrinkMarker() __asm__("__13AShrinkMarker");
    TUINT8 m_aUnk00[0x50];
};

AShrinkMarkers::AShrinkMarkers(ANTWorldEntity *a_pOwner)
    : ATargetMarkers(a_pOwner)
{
}

AShrinkMarkers::~AShrinkMarkers() {}

TINT AShrinkMarkers::GetMaxTargets()
{
    if (AWeaponManager::ms_pSingleton->GetLevel(AWeaponManager::GetWeaponOwner(9), 9) != 0)
        return 5;
    return 1;
}

TFLOAT AShrinkMarkers::GetRange()
{
    TFLOAT fUnk = AGameplayData::ms_pSingleton->m_pWeapons->m_fShrinkRange;
    return fUnk + GetOwner()->m_fEntityRadius;
}

void *AShrinkMarkers::CreateMarker()
{
    return new AShrinkMarker;
}

TINT AShrinkMarkers::GetMode()
{
    AWeaponManager *pManager = AWeaponManager::ms_pSingleton;
    if (pManager->IsUnlocked(AWeaponManager::GetWeaponOwner(9), 9)) {
        ANTWorldEntity *pOwner = GetOwner();
        return pOwner == GetJimmy() ? 2 : 1;
    }
    return 0;
}


TINT AShrinkMarkers::RateTarget(ANTWorldEntity &a_rTarget)
{
    if (a_rTarget.IsA(&g_oDannyClass))
        return 0;
    if (a_rTarget.IsA(&AEnemy::ms_oClass)) {
        AEnemy &rEnemy = (AEnemy &)a_rTarget;
        if (a_rTarget.IsA(&AJellyFishHarvester::ms_oClass) && !rEnemy.IsDead())
            return a_rTarget.IsResizing() == 0 ? 2 : 0;
        if (rEnemy.IsKnockedDown()) {
            if (!rEnemy.IsDead())
                return !rEnemy.IsResized() && rEnemy.CanBeShrunk() ? 2 : 0;
        }
        return 0;
    }
    return a_rTarget.CanBeShrunk() ? 2 : 0;
}

TINT AShrinkMarkers::GetNumMarkers() { return 5; }

TINT AShrinkMarkers::GetMarkerSlot() { return 1; }
