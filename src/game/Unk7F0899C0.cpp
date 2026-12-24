// Unit 0x7F0899C0-0x7F089CDC: a player component derived from TUnk7F08861C
// (include/game/TUnk7F08861C.h).

#include <new>
#include "toshi/TRenderName.h"
#include "game/TUnk7F0899C0.h"
#include "game/ANTWorldEntity.h"
#include "game/AEnemy.h"
#include "game/AFriendEntity.h"
#include "game/AZombieBase.h"
#include "game/TUnk80195C40.h"
#include "toshi/TMemory.h"
#include "toshi/TPString8.h"

// The 0x40-byte object slot 4 allocates (constructor fn_7F087768, in
// game/Unk7F0873E0.cpp).
class TUnk7F087768 {
public:
    TUnk7F087768(TINT a_iUnk, TFLOAT a_fUnk, TPString8 a_oName) __asm__("__12TUnk7F087768iG9TPString8f");
    TUINT8 m_aUnk00[0x40];
};

extern TPString8 g_strUnk80196D14 __asm__("lbl_80196D14");

TUnk7F0899C0::TUnk7F0899C0(ANTWorldEntity *a_pOwner)
    : TUnk7F08861C(a_pOwner)
{
}

TUnk7F0899C0::~TUnk7F0899C0() {}

void *TUnk7F0899C0::CreateMarker()
{
    return new TUnk7F087768(0, 0.87f, g_strUnk80196D14);
}

TINT TUnk7F0899C0::GetMode()
{
    TUnk80195C40 *pManager = TUnk80195C40::ms_pSingleton;
    if (pManager->IsUnlocked(TUnk80195C40::GetWeaponOwner(1), 1))
        return GetOwner() == GetDanny() ? 2 : 1;
    return 0;
}

TINT TUnk7F0899C0::RateTarget(ANTWorldEntity &a_rTarget)
{
    if (a_rTarget.IsA(&AEnemy::ms_oClass)) {
        AEnemy *pEnemy = (AEnemy *)((TUINT8 *)&a_rTarget - 0x10);
        if (pEnemy->IsKnockedDown() && pEnemy->CanBeControlled())
            return 2;
    } else if (a_rTarget.IsA(&AFriendEntity::ms_oClass)) {
        if (((AFriendEntity &)a_rTarget).CanBeControlled() && ((AFriendEntity &)a_rTarget).m_iUnk2B4 == 0)
            return 2;
    } else if (a_rTarget.IsA(&AZombieBase::ms_oClass)) {
        if (((AZombieBase &)a_rTarget).CanBeControlled())
            return 2;
    }
    return 0;
}
