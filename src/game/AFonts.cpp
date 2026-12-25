// Unit 0x7F02FE88-0x7F02FF58: loads and releases the five GUI fonts the
// game keeps in .sdata (0x801956C0-0x801956D0). Its .rodata is the
// "bad_alloc" at 0x80048808 and the font names.

#include <new>
#include "game/AFonts.h"
#include "game/ALetterBoxHudElement.h"
#include "game/ALoadingScreenState.h"
#include "game/T2GUIFontManager.h"


T2GUIFont *g_pMenuFont = TNULL;
T2GUIFont *g_pMediumFont = TNULL;
T2GUIFont *g_pElektronFont = TNULL;
T2GUIFont *g_pLargeFont = TNULL;
T2GUIFont *g_pDebugFont = TNULL;

void LoadFonts()
{
    g_pMenuFont = T2GUIFontManager::FindFont("Rekord_16");
    g_pMediumFont = T2GUIFontManager::FindFont("CCThatsAllFolks_18");
    g_pElektronFont = T2GUIFontManager::FindFont("Elektron");
    g_pLargeFont = T2GUIFontManager::FindFont("CCThatsAllFolks_28");
    g_pDebugFont = T2GUIFontManager::FindFont("DebugFont");
}

void FreeFonts()
{
    T2GUIFontManager::ReleaseFont(g_pMenuFont);
    g_pMenuFont = TNULL;
    T2GUIFontManager::ReleaseFont(g_pMediumFont);
    g_pMediumFont = TNULL;
    T2GUIFontManager::ReleaseFont(g_pElektronFont);
    g_pElektronFont = TNULL;
    T2GUIFontManager::ReleaseFont(g_pLargeFont);
    g_pLargeFont = TNULL;
    T2GUIFontManager::ReleaseFont(g_pDebugFont);
    g_pDebugFont = TNULL;
}
