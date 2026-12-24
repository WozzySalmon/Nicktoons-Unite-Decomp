// Unit 0x7F02FE88-0x7F02FF58: loads and releases the five GUI fonts the
// game keeps in .sdata (0x801956C0-0x801956D0). Its .rodata is the
// "bad_alloc" at 0x80048808 and the font names.

#include <new>
#include "game/AMenuFont.h"
#include "game/AElektronFont.h"
#include "game/ALetterBoxHudElement.h"
#include "game/ALoadingScreenState.h"

void *Unk7F2ADD64(const char *a_szName) __asm__("FindFont__16T2GUIFontManagerPCc");
void Unk7F2ADDA4(void *a_pFont) __asm__("ReleaseFont__16T2GUIFontManagerP9T2GUIFont");

AMenuFont *AMenuFont::ms_pSingleton = TNULL;
void *ATitleFont::ms_pValue = TNULL;
void *AElektronFont::ms_pSingleton = TNULL;
ALargeFont *ALargeFont::ms_pSingleton = TNULL;
void *TUnk801956D0::ms_pSingleton = TNULL;

void LoadFonts()
{
    AMenuFont::ms_pSingleton = static_cast<AMenuFont *>(Unk7F2ADD64("Rekord_16"));
    ATitleFont::ms_pValue = Unk7F2ADD64("CCThatsAllFolks_18");
    AElektronFont::ms_pSingleton = Unk7F2ADD64("Elektron");
    ALargeFont::ms_pSingleton = static_cast<ALargeFont *>(Unk7F2ADD64("CCThatsAllFolks_28"));
    TUnk801956D0::ms_pSingleton = Unk7F2ADD64("DebugFont");
}

void FreeFonts()
{
    Unk7F2ADDA4(AMenuFont::ms_pSingleton);
    AMenuFont::ms_pSingleton = TNULL;
    Unk7F2ADDA4(ATitleFont::ms_pValue);
    ATitleFont::ms_pValue = TNULL;
    Unk7F2ADDA4(AElektronFont::ms_pSingleton);
    AElektronFont::ms_pSingleton = TNULL;
    Unk7F2ADDA4(ALargeFont::ms_pSingleton);
    ALargeFont::ms_pSingleton = TNULL;
    Unk7F2ADDA4(TUnk801956D0::ms_pSingleton);
    TUnk801956D0::ms_pSingleton = TNULL;
}
