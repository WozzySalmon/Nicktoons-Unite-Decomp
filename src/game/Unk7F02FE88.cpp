// Unit 0x7F02FE88-0x7F02FF58: loads and releases the five GUI fonts the
// game keeps in .sdata (0x801956C0-0x801956D0). Its .rodata is the
// "bad_alloc" at 0x80048808 and the font names.

#include <new>
#include "game/TUnk801956C0.h"
#include "game/TUnk801956C8.h"
#include "game/ALetterBoxHudElement.h"
#include "game/ALoadingScreenState.h"

void *Unk7F2ADD64(const char *a_szName) __asm__("FindFont__16T2GUIFontManagerPCc");
void Unk7F2ADDA4(void *a_pFont) __asm__("ReleaseFont__16T2GUIFontManagerP9T2GUIFont");

TUnk801956C0 *TUnk801956C0::ms_pSingleton = TNULL;
void *TUnk801956C4::ms_pValue = TNULL;
void *TUnk801956C8::ms_pSingleton = TNULL;
TUnk801956CC *TUnk801956CC::ms_pSingleton = TNULL;
void *TUnk801956D0::ms_pSingleton = TNULL;

void Unk7F02FE88()
{
    TUnk801956C0::ms_pSingleton = static_cast<TUnk801956C0 *>(Unk7F2ADD64("Rekord_16"));
    TUnk801956C4::ms_pValue = Unk7F2ADD64("CCThatsAllFolks_18");
    TUnk801956C8::ms_pSingleton = Unk7F2ADD64("Elektron");
    TUnk801956CC::ms_pSingleton = static_cast<TUnk801956CC *>(Unk7F2ADD64("CCThatsAllFolks_28"));
    TUnk801956D0::ms_pSingleton = Unk7F2ADD64("DebugFont");
}

void Unk7F02FEF4()
{
    Unk7F2ADDA4(TUnk801956C0::ms_pSingleton);
    TUnk801956C0::ms_pSingleton = TNULL;
    Unk7F2ADDA4(TUnk801956C4::ms_pValue);
    TUnk801956C4::ms_pValue = TNULL;
    Unk7F2ADDA4(TUnk801956C8::ms_pSingleton);
    TUnk801956C8::ms_pSingleton = TNULL;
    Unk7F2ADDA4(TUnk801956CC::ms_pSingleton);
    TUnk801956CC::ms_pSingleton = TNULL;
    Unk7F2ADDA4(TUnk801956D0::ms_pSingleton);
    TUnk801956D0::ms_pSingleton = TNULL;
}
