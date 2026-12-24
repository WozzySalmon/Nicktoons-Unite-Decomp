#include <new>
// Nothing here uses it, but the original's .rodata has its
// "[ERROR] %s is to long..." after "bad_alloc", so the file includes it or
// a header that does.
#include "toshi/TRenderName.h"
#include "game/APickupMegaPower.h"
#include "toshi/TString8.h"
#include "toshi/TVector4.h"
#include "toshi/TPString8.h"

extern TPString8 g_str801971CC __asm__("g_strPowerupmegaorbits");

TDEFINE_CLASS(APickupMegaPower, APickupMega, 0x10000, 16);

APickupMegaPower::APickupMegaPower()
    : APickupMega(0x78, TString8("powerupmega"), TString8("powerupmegaglow"),
                  TVector4(0.965f, 0.369f, 1.0f, 1.0f), &g_str801971CC,
                  TString8("powerupmegarays"), 1.5f, 0.15f, 0.02f)
{
    m_uiCue = 3;
}

// Inline: the original emits it after the static initialiser and the inline
// APickupMegaPower destructor.
inline TINT APickupMegaPower::GetAmount()
{
    return 50;
}
