// Unit 0x7F08A78C-0x7F08ADB0: two player components derived from
// TUnk7F08861C (include/game/TUnk7F08861C.h).

#include <new>
#include "toshi/Defines.h"

// The original's .rodata has an empty string between "bad_alloc" and the
// "[ERROR]..." text: a function the linker removed.
const char *Unk7F08A78CStripped() TSTRIPPED;
const char *Unk7F08A78CStripped() { return ""; }

#include "game/TUnk7F08A78C.h"
#include "toshi/TRenderName.h"
#include "game/ANTEntityManager.h"
#include "game/ANTWorldEntity.h"
#include "game/AEnemy.h"
#include "game/AJellyFishHarvester.h"
#include "game/TUnk80195C40.h"
#include "game/TUnk80195D14.h"
#include "game/TUnk8019599C.h"
#include "toshi/TMemory.h"

// ADanny::ms_oClass. Not through game/ADanny.h: its headers leave the
// TUnk800A6170 effect names in this unit's .rodata, which the original's
// doesn't have.
extern TClass g_oDannyClass __asm__("_6ADanny.ms_oClass");

// The 0x50-byte object slot 4 allocates (constructor fn_7F089CDC, in the
// next unit).
class TUnk7F089CDC {
public:
    TUnk7F089CDC() __asm__("__12TUnk7F089CDC");
    TUINT8 m_aUnk00[0x50];
};

TUnk7F08A78C::TUnk7F08A78C(ANTWorldEntity *a_pOwner)
    : TUnk7F08861C(a_pOwner)
{
}

TUnk7F08A78C::~TUnk7F08A78C() {}

TINT TUnk7F08A78C::GetMaxTargets()
{
    if (TUnk80195C40::ms_pSingleton->GetLevel(TUnk80195C40::GetWeaponOwner(9), 9) != 0)
        return 5;
    return 1;
}

TFLOAT TUnk7F08A78C::GetRange()
{
    TFLOAT fUnk = TUnk8019599C::ms_pSingleton->m_pUnk08->m_fUnk98;
    return fUnk + GetOwner()->m_fUnk80;
}

void *TUnk7F08A78C::CreateMarker()
{
    return new TUnk7F089CDC;
}

TINT TUnk7F08A78C::GetMode()
{
    TUnk80195C40 *pManager = TUnk80195C40::ms_pSingleton;
    if (pManager->IsUnlocked(TUnk80195C40::GetWeaponOwner(9), 9)) {
        ANTWorldEntity *pOwner = GetOwner();
        return pOwner == GetJimmy() ? 2 : 1;
    }
    return 0;
}


TINT TUnk7F08A78C::RateTarget(ANTWorldEntity &a_rTarget)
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

TINT TUnk7F08A78C::GetNumMarkers() { return 5; }

TINT TUnk7F08A78C::GetMarkerSlot() { return 1; }
