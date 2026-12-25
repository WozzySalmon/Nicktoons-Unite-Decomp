#ifndef GAME_AFONTS_H
#define GAME_AFONTS_H

#include "game/T2GUIFont.h"

// The five GUI fonts (code in game/AFonts.cpp).
extern T2GUIFont *g_pMenuFont;     // "Rekord_16"
extern T2GUIFont *g_pMediumFont;   // "CCThatsAllFolks_18"
extern T2GUIFont *g_pElektronFont; // "Elektron"
extern T2GUIFont *g_pLargeFont;    // "CCThatsAllFolks_28"
extern T2GUIFont *g_pDebugFont;    // "DebugFont"

void LoadFonts();
void FreeFonts();

#endif
