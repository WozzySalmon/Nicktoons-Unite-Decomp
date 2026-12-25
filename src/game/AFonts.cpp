// Unit 0x7F02FE88-0x7F02FF58: loads and releases the five GUI fonts the
// game keeps in .sdata (0x801956C0-0x801956D0). Its .rodata is the
// "bad_alloc" at 0x80048808 and the font names.

#include <new>
#include "game/AMenuFont.h"
#include "game/AElektronFont.h"
#include "game/ALetterBoxHudElement.h"
#include "game/ALoadingScreenState.h"

void *T2GUIFontManager_FindFont(const char *a_szName) __asm__("FindFont__16T2GUIFontManagerPCc");
void T2GUIFontManager_ReleaseFont(void *a_pFont) __asm__("ReleaseFont__16T2GUIFontManagerP9T2GUIFont");

AMenuFont *AMenuFont::ms_pSingleton = TNULL;
void *ATitleFont::ms_pValue = TNULL;
void *AElektronFont::ms_pSingleton = TNULL;
ALargeFont *ALargeFont::ms_pSingleton = TNULL;
void *ADebugFont::ms_pSingleton = TNULL;

void LoadFonts()
{
    AMenuFont::ms_pSingleton = static_cast<AMenuFont *>(T2GUIFontManager_FindFont("Rekord_16"));
    ATitleFont::ms_pValue = T2GUIFontManager_FindFont("CCThatsAllFolks_18");
    AElektronFont::ms_pSingleton = T2GUIFontManager_FindFont("Elektron");
    ALargeFont::ms_pSingleton = static_cast<ALargeFont *>(T2GUIFontManager_FindFont("CCThatsAllFolks_28"));
    ADebugFont::ms_pSingleton = T2GUIFontManager_FindFont("DebugFont");
}

void FreeFonts()
{
    T2GUIFontManager_ReleaseFont(AMenuFont::ms_pSingleton);
    AMenuFont::ms_pSingleton = TNULL;
    T2GUIFontManager_ReleaseFont(ATitleFont::ms_pValue);
    ATitleFont::ms_pValue = TNULL;
    T2GUIFontManager_ReleaseFont(AElektronFont::ms_pSingleton);
    AElektronFont::ms_pSingleton = TNULL;
    T2GUIFontManager_ReleaseFont(ALargeFont::ms_pSingleton);
    ALargeFont::ms_pSingleton = TNULL;
    T2GUIFontManager_ReleaseFont(ADebugFont::ms_pSingleton);
    ADebugFont::ms_pSingleton = TNULL;
}
