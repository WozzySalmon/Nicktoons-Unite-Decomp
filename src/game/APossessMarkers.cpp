// Unit 0x7F0899C0-0x7F089CDC: a player component derived from ATargetMarkers
// (include/game/ATargetMarkers.h).

#include <new>
#include "toshi/TRenderName.h"
#include "game/APossessMarkers.h"
#include "game/ANTWorldEntity.h"
#include "game/AEnemy.h"
#include "game/AFriendEntity.h"
#include "game/AZombieBase.h"
#include "game/AWeaponManager.h"
#include "toshi/TMemory.h"
#include "toshi/TPString8.h"

// The 0x40-byte object slot 4 allocates (constructor AModelMarker::AModelMarker, in
// game/ACharacterVoice.cpp).
class AModelMarker {
public:
    AModelMarker(TINT a_iUnk, TFLOAT a_fUnk, TPString8 a_oName) __asm__("__12AModelMarkeriG9TPString8f");
    TUINT8 m_aUnk00[0x40];
};

extern TPString8 g_strOvershadowIcon __asm__("g_strOvershadowIcon");

APossessMarkers::APossessMarkers(ANTWorldEntity *a_pOwner)
    : ATargetMarkers(a_pOwner)
{
}

APossessMarkers::~APossessMarkers() {}

void *APossessMarkers::CreateMarker()
{
    return new AModelMarker(0, 0.87f, g_strOvershadowIcon);
}

TINT APossessMarkers::GetMode()
{
    AWeaponManager *pManager = AWeaponManager::ms_pSingleton;
    if (pManager->IsUnlocked(AWeaponManager::GetWeaponOwner(1), 1))
        return GetOwner() == GetDanny() ? 2 : 1;
    return 0;
}

TINT APossessMarkers::RateTarget(ANTWorldEntity &a_rTarget)
{
    if (a_rTarget.IsA(&AEnemy::ms_oClass)) {
        AEnemy *pEnemy = (AEnemy *)((TUINT8 *)&a_rTarget - 0x10);
        if (pEnemy->IsKnockedDown() && pEnemy->CanBeControlled())
            return 2;
    } else if (a_rTarget.IsA(&AFriendEntity::ms_oClass)) {
        if (((AFriendEntity &)a_rTarget).CanBeControlled() && ((AFriendEntity &)a_rTarget).m_iPossessed == 0)
            return 2;
    } else if (a_rTarget.IsA(&AZombieBase::ms_oClass)) {
        if (((AZombieBase &)a_rTarget).CanBeControlled())
            return 2;
    }
    return 0;
}
