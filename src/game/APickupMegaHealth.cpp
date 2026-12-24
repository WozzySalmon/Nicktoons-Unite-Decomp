#include <new>
// Nothing here uses it, but the original's .rodata has its
// "[ERROR] %s is to long..." after "bad_alloc", so the file includes it or
// a header that does.
#include "toshi/TRenderName.h"
#include "game/APickupMegaHealth.h"
#include "toshi/TString8.h"
#include "toshi/TVector4.h"
#include "toshi/TPString8.h"

extern TPString8 g_str8019708C __asm__("g_strHealthmegaorbits");

TDEFINE_CLASS(APickupMegaHealth, APickupMega, 0x10000, 16);

APickupMegaHealth::APickupMegaHealth()
    : APickupMega(0x77, TString8("healthmega"), TString8("healthmegaglow"),
                  TVector4(0.84f, 1.0f, 0.0f, 0.0f), &g_str8019708C,
                  TString8("healthmegarays"), 1.5f, 0.15f, 0.02f)
{
    m_uiCue = 4;
}

// Inline: the original emits it after the static initialiser and the inline
// APickupMegaHealth destructor.
inline TINT APickupMegaHealth::GetAmount()
{
    return 50;
}
