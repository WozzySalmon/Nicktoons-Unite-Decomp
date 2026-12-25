// Unit 0x7F08AB2C-0x7F08ADB0: a player component derived from ATargetMarkers
// (include/game/ATargetMarkers.h).

#include <new>
#include "toshi/TSkeleton.h"
#include "game/ASnapToMarkers.h"
#include "game/ANTWorldEntity.h"
#include "game/APropSnapTo.h"
#include "game/APlayerEntity.h"
#include "toshi/TMemory.h"
#include "toshi/TPString8Static.h"

// The 0x40-byte object slot 4 of the second component allocates
// (constructor AModelMarker::AModelMarker, in game/ACharacterVoice.cpp).
class AModelMarker {
public:
    AModelMarker(TINT a_iUnk, TFLOAT a_fUnk, TPString8 a_oName) __asm__("__12AModelMarkeriG9TPString8f");
    TUINT8 m_aUnk00[0x40];
};

// The "Interaction" name (the static at 0x80126D4C).
static TPString8Static s_strInteraction = "Interaction";

ASnapToMarkers::ASnapToMarkers(ANTWorldEntity *a_pOwner)
    : ATargetMarkers(a_pOwner)
{
}

ASnapToMarkers::~ASnapToMarkers() {}

// The original's .rodata has a 0.0f before the 1.0f of Unk4 and no code
// that reads it: a function the linker removed.
TFLOAT ASnapToMarkers_Stripped() TSTRIPPED;
TFLOAT ASnapToMarkers_Stripped() { return 0.0f; }

void *ASnapToMarkers::CreateMarker()
{
    return new AModelMarker(5, 1.0f, s_strInteraction.m_oString);
}

TINT ASnapToMarkers::GetMode()
{
    return ((APlayerEntity *)GetOwner())->m_iHoldingProp == 1 ? 2 : 0;
}


TINT ASnapToMarkers::RateTarget(ANTWorldEntity &a_rTarget)
{
    if (a_rTarget.IsA(&APropSnapTo::ms_oClass)) {
        APropSnapTo &rSnap = (APropSnapTo &)a_rTarget;
        TBOOL bActive = (rSnap.m_iActive != 0 || rSnap.m_iActiveOnce == 0);
        if (bActive)
            return 2;
    }
    return 0;
}
