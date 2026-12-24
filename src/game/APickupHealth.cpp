// Unit 0x7F143A68-0x7F143D58 (game/Unk7F143A68.cpp): APickupHealth.

#include <new>
#include "toshi/TRenderName.h" // its inline SetName puts "[ERROR] ..." in .rodata
#include "toshi/TString8.h"
#include "game/APickupHealth.h"

TDEFINE_CLASS(APickupHealth, APickupSmall, 0x10000, 16);

APickupHealth::APickupHealth()
    : APickupSmall(0x79, TString8("healthsmall"), TString8("healthsmallrays"),
                   TString8("healthsmallrays"), TVector4(0.84f, 1.0f, 0.0f, 0.0f),
                   1.0f, 0.1f, 0.02f)
{
    m_uiUnk15C = 4;
}

// Inline: the original emits it after the static initialiser and the inline
// APickupSmall destructor.
inline TINT APickupHealth::GetAmount()
{
    return 10;
}
