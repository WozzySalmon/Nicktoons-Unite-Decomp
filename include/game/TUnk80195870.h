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

    // Made by the model manager (fn_7F05EF50), which calls fn_7F059E14
    // (flags 3: run the destructor, free it) to delete it.
    TUnk80195870() __asm__("fn_7F059DD4");
    void Unk7F059E14(TINT a_iFlags) __asm__("fn_7F059E14");

    // fn_7F059F60 takes the model's name (r4) and the mesh to set up (r5).
    TBOOL Unk7F059F60(const TString8 *a_pName, TUnk7F059C10 *a_pNode) __asm__("fn_7F059F60");
    void Unk7F05A320(void *a_pPlanes, TINT a_iNumPlanes) __asm__("fn_7F05A320");
    void Unk7F059FB8(TUnk7F059C10 *a_pNode) __asm__("fn_7F059FB8");

    TUINT8 m_aUnk00[0x32C];
};

// Square of the nearest-player search radius.
extern TFLOAT lbl_80195BC0;

#endif
