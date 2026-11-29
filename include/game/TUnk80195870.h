#ifndef GAME_TUNK80195870_H
#define GAME_TUNK80195870_H

#include "game/TUnk7F059C10.h"
#include "toshi/TString8.h"

// The model manager whose pointer is lbl_80195870. Its function
// fn_7F059F60 registers a mesh under a pooled name; both the class and the
// function are named after the pointer/address, as there is no name for
// either in a Toshi decompilation or in a string.
class TUnk80195870 {
public:
    static TUnk80195870 *ms_pSingleton __asm__("lbl_80195870");

    TBOOL Unk7F059F60(TUnk7F059C10 *a_pNode) __asm__("fn_7F059F60");
};

#endif
