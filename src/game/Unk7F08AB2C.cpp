// Unit 0x7F08AB2C-0x7F08ADB0: a player component derived from TUnk7F08861C
// (include/game/TUnk7F08861C.h).

#include <new>
#include "toshi/TSkeleton.h"
#include "game/TUnk7F08AB2C.h"
#include "game/ANTWorldEntity.h"
#include "game/APropSnapTo.h"
#include "game/APlayerEntity.h"
#include "toshi/TMemory.h"
#include "toshi/TPString8Static.h"

// The 0x40-byte object slot 4 of the second component allocates
// (constructor fn_7F087768, in game/Unk7F0873E0.cpp).
class TUnk7F087768 {
public:
    TUnk7F087768(TINT a_iUnk, TFLOAT a_fUnk, TPString8 a_oName) __asm__("__12TUnk7F087768iG9TPString8f");
    TUINT8 m_aUnk00[0x40];
};

// The "Interaction" name (the static at 0x80126D4C).
static TPString8Static s_strInteraction = "Interaction";

TUnk7F08AB2C::TUnk7F08AB2C(ANTWorldEntity *a_pOwner)
    : TUnk7F08861C(a_pOwner)
{
}

TUnk7F08AB2C::~TUnk7F08AB2C() {}

// The original's .rodata has a 0.0f before the 1.0f of Unk4 and no code
// that reads it: a function the linker removed.
TFLOAT Unk7F08AB2CStripped() TSTRIPPED;
TFLOAT Unk7F08AB2CStripped() { return 0.0f; }

void *TUnk7F08AB2C::CreateMarker()
{
    return new TUnk7F087768(5, 1.0f, s_strInteraction.m_oString);
}

TINT TUnk7F08AB2C::GetMode()
{
    return ((APlayerEntity *)GetOwner())->m_iUnk340 == 1 ? 2 : 0;
}


TINT TUnk7F08AB2C::RateTarget(ANTWorldEntity &a_rTarget)
{
    if (a_rTarget.IsA(&APropSnapTo::ms_oClass)) {
        APropSnapTo &rSnap = (APropSnapTo &)a_rTarget;
        TBOOL bActive = (rSnap.m_iUnkD0 != 0 || rSnap.m_iUnkD4 == 0);
        if (bActive)
            return 2;
    }
    return 0;
}
