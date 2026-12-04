// Unit 0x7F14A544-0x7F14A7A4: APickupSubquestToken
// (include/game/APickupSubquestToken.h). Its .rodata starts with the
// "bad_alloc" at 0x8007F7E0.

#include <new>
#include "toshi/TRenderName.h"
#include "game/APickupSubquestToken.h"
#include "toshi/TString8.h"

TDEFINE_CLASS(APickupSubquestToken, APickupSolid, 0x10000, 16);

APickupSubquestToken::APickupSubquestToken()
    : APickupSolid(0x7B, TString8("jw_spanna", TNULL), 0.0f)
{
}
