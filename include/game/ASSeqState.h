#ifndef GAME_ASEQSTATE_H
#define GAME_ASEQSTATE_H

#include "toshi/TMemory.h"
#include "toshi/TString8.h"

// The 0x3ac-byte sequence state whose vtable is lbl_800A82F8 (unit
// game/Unk7F23D16C.cpp is still the original's code). Its constructor
// (fn_7F23D190) takes a level name and a flag; the name comes from the
// TClass in that unit. The opaque array gives it the size the constructor's
// callers allocate; TMemory.h supplies the game's global operator new.
class ASSeqState {
public:
    ASSeqState(const TString8 &a_rName, TINT a_iUnk) __asm__("fn_7F23D190");

    TUINT8 m_aUnk[0x3ac];
};

#endif
