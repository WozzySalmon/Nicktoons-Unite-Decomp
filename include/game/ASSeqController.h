#ifndef GAME_ASSEQCONTROLLER_H
#define GAME_ASSEQCONTROLLER_H

#include "toshi/Defines.h"

class TUnk7F23AC6C;

// Placeholder for the scripted-sequence controller, the object in
// lbl_80195F00 (its unit is game/Unk7F23A0D8.cpp, not decompiled yet).
// OpenBarnyard has a class of this name; only the two functions this unit
// calls are declared here.
class ASSeqController {
public:
    TBOOL Unk7F23AC40() __asm__("fn_7F23AC40");
    TUnk7F23AC6C *Unk7F23AC6C(const TCHAR *a_szName) __asm__("fn_7F23AC6C");

    static ASSeqController *ms_pSingleton __asm__("lbl_80195F00");
};

#endif
