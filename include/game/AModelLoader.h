#ifndef GAME_AMODELLOADER_H
#define GAME_AMODELLOADER_H

#include "toshi/Defines.h"

class TMaterial;

// The model loader (OpenBarnyard's AModelLoader). Only what other units call
// is declared here, with the original's names: its own unit
// (src/game/Unk7F05DBBC.cpp) is still a stub with a placeholder class.
class AModelLoader {
public:
    // Releases a material the loader made (OpenBarnyard's name; what the
    // code does isn't checked).
    static void DestroyMaterial(TMaterial *a_pMaterial) __asm__("fn_7F05E974");
};

#endif
