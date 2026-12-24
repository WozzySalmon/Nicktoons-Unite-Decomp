// Unit 0x7F14717C-0x7F14746C (game/Unk7F14717C.cpp): APickupPower.

#include <new>
#include "toshi/TRenderName.h" // its inline SetName puts "[ERROR] ..." in .rodata
#include "toshi/TString8.h"
#include "game/APickupPower.h"

TDEFINE_CLASS(APickupPower, APickupSmall, 0x10000, 16);

APickupPower::APickupPower()
    : APickupSmall(0x7a, TString8("powerupsmall"), TString8("powerupsmallrays"),
                   TString8("powerupsmallrays"), TVector4(0.965f, 0.369f, 1.0f, 1.0f),
                   1.0f, 0.1f, 0.02f)
{
    m_uiUnk15C = 3;
}

// Inline: the original emits it after the static initialiser and the inline
// APickupSmall destructor.
inline TINT APickupPower::GetAmount()
{
    return 10;
}
