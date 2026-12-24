// Unit 0x7F08B260-0x7F08B5CC: a player component derived from TUnk7F08861C
// (include/game/TUnk7F08861C.h).

#include <new>
#include "toshi/TRenderName.h"
#include "game/TUnk7F08B260.h"
#include "game/ANTWorldEntity.h"
#include "game/APropWater.h"
#include "game/ABob.h"
#include "game/TUnk80195C40.h"
#include "toshi/TMemory.h"
#include "toshi/TPString8Static.h"

// The 0x40-byte object slot 4 allocates (constructor fn_7F087768, in
// game/Unk7F0873E0.cpp).
class TUnk7F087768 {
public:
    TUnk7F087768(TINT a_iUnk, TFLOAT a_fUnk, TPString8 a_oName) __asm__("__12TUnk7F087768iG9TPString8f");
    TUINT8 m_aUnk00[0x40];
};

// The "prop_wspray" name (the static at 0x80126D58).
static TPString8Static s_strPropWspray = "prop_wspray";

TUnk7F08B260::TUnk7F08B260(ANTWorldEntity *a_pOwner)
    : TUnk7F08861C(a_pOwner)
{
}

TUnk7F08B260::~TUnk7F08B260() {}

// True while the third player is soaked or holds something.
static inline TBOOL IsBusy(ABob *a_pBob)
{
    return a_pBob->m_iUnk564 != 0 || a_pBob->m_iUnk568 != 0 || a_pBob->m_iUnk55C == 1;
}

TFLOAT TUnk7F08B260::GetRange()
{
    return GetOwner()->m_fUnk80;
}

void *TUnk7F08B260::CreateMarker()
{
    return new TUnk7F087768(3, 1.0f, s_strPropWspray.m_oString);
}

TINT TUnk7F08B260::GetMode()
{
    TUnk80195C40 *pManager = TUnk80195C40::ms_pSingleton;
    if (!pManager->IsUnlocked(TUnk80195C40::GetWeaponOwner(5), 5) || IsBusy((ABob *)GetBob()))
        return 0;
    return GetOwner() == GetBob() ? 2 : 1;
}

TINT TUnk7F08B260::RateTarget(ANTWorldEntity &a_rTarget)
{
    if (a_rTarget.IsA(&APropWater::ms_oClass)) {
        APropWater &rWater = (APropWater &)a_rTarget;
        if (a_rTarget.m_fUnk80 > TVector4::Distance(a_rTarget.m_vTranslation, GetOwner()->m_vTranslation)) {
            TBOOL bUsable = 0;
            if (rWater.m_iUnk11C != 0)
                bUsable = rWater.m_iUnk160 == 0;
            if (bUsable)
                return 2;
        }
    }
    return 0;
}
