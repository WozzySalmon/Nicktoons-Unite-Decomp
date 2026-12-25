// Unit 0x7F08B260-0x7F08B5CC: a player component derived from ATargetMarkers
// (include/game/ATargetMarkers.h).

#include <new>
#include "toshi/TRenderName.h"
#include "game/AWaterMarkers.h"
#include "game/ANTWorldEntity.h"
#include "game/APropWater.h"
#include "game/ABob.h"
#include "game/AWeaponManager.h"
#include "toshi/TMemory.h"
#include "toshi/TPString8Static.h"

// The 0x40-byte object slot 4 allocates (constructor AModelMarker::AModelMarker, in
// game/ACharacterVoice.cpp).
class AModelMarker {
public:
    AModelMarker(TINT a_iUnk, TFLOAT a_fUnk, TPString8 a_oName) __asm__("__12AModelMarkeriG9TPString8f");
    TUINT8 m_aUnk00[0x40];
};

// The "prop_wspray" name (the static at 0x80126D58).
static TPString8Static s_strPropWspray = "prop_wspray";

AWaterMarkers::AWaterMarkers(ANTWorldEntity *a_pOwner)
    : ATargetMarkers(a_pOwner)
{
}

AWaterMarkers::~AWaterMarkers() {}

// True while the third player is soaked or holds something.
static inline TBOOL IsBusy(ABob *a_pBob)
{
    return a_pBob->m_iFloatingUp != 0 || a_pBob->m_iFloatingDown != 0 || a_pBob->m_iSoaked == 1;
}

TFLOAT AWaterMarkers::GetRange()
{
    return GetOwner()->m_fEntityRadius;
}

void *AWaterMarkers::CreateMarker()
{
    return new AModelMarker(3, 1.0f, s_strPropWspray.m_oString);
}

TINT AWaterMarkers::GetMode()
{
    AWeaponManager *pManager = AWeaponManager::ms_pSingleton;
    if (!pManager->IsUnlocked(AWeaponManager::GetWeaponOwner(5), 5) || IsBusy((ABob *)GetBob()))
        return 0;
    return GetOwner() == GetBob() ? 2 : 1;
}

TINT AWaterMarkers::RateTarget(ANTWorldEntity &a_rTarget)
{
    if (a_rTarget.IsA(&APropWater::ms_oClass)) {
        APropWater &rWater = (APropWater &)a_rTarget;
        if (a_rTarget.m_fEntityRadius > TVector4::Distance(a_rTarget.m_vTranslation, GetOwner()->m_vTranslation)) {
            TBOOL bUsable = 0;
            if (rWater.m_iHasWater != 0)
                bUsable = rWater.m_iFrozen == 0;
            if (bUsable)
                return 2;
        }
    }
    return 0;
}
