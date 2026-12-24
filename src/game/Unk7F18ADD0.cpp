// Unit 0x7F18ADD0-0x7F18AE9C: loads and frees the TRB file that holds the
// game's "PowerupData" symbol (APropBubblePlatform calls both). Its .rodata
// (0x8008C848) is "bad_alloc" and "PowerupData"; its .sdata (0x80195C30) the
// file and the symbol's address.

#include <new>
#include "toshi/TTRB.h"
#include "toshi/TMemory.h"
#include "game/ATimmyWeapon.h"

TTRB *s_pTRB __asm__("lbl_80195C30") = TNULL;
void *s_pPowerupData __asm__("lbl_80195C34") = TNULL;

void LoadPowerupData(const TCHAR *a_szFile)
{
    s_pTRB = new TTRB;
    if (s_pTRB->Load(a_szFile, 0) != TTRB::ERROR_OK) {
        if (s_pTRB)
            delete s_pTRB;
        s_pTRB = TNULL;
    } else {
        s_pPowerupData = s_pTRB->GetSymbolAddress("PowerupData");
    }
}

void UnloadPowerupData()
{
    if (s_pTRB)
        delete s_pTRB;
    s_pTRB = TNULL;
    s_pPowerupData = TNULL;
}
