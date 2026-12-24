#ifndef GAME_TUNK7F1D3A94_H
#define GAME_TUNK7F1D3A94_H

#include "game/TUnk7F1D08E0.h"

// The four upgrade lists of the weapon upgrade screen, one for each character
// (each 0xCC bytes, as TUnk7F1D08E0; code in game/Unk7F1D3A94.cpp). Each fills
// its list with four items in Unk5 (the text id, the picture's name, the slot
// and whether the player has no upgrade yet). The classes are named after
// their constructors, and defined in the order of the original, which sets the
// order of the out-of-line inline functions and of the vtables.
// The names of the characters are in the header so the unit that makes the
// lists has them after its "bad_alloc" as the original has.

class TUnk7F1D3A94 : public TUnk7F1D08E0 {
public:
    TUnk7F1D3A94(TINT a_iUnk6C, TINT a_iUnk70, TINT a_iUnk5C, TINT a_iUnk60, TFLOAT a_fWidth,
                 TFLOAT a_fHeight) __asm__("fn_7F1D3A94");
    virtual TINT GetPlayerIndex();
    virtual TINT CreateItems();
    virtual const TCHAR *GetPictureName() { return "Jimmy"; }
    virtual const TWCHAR *GetTitle();
};

class TUnk7F1D3B0C : public TUnk7F1D08E0 {
public:
    TUnk7F1D3B0C(TINT a_iUnk6C, TINT a_iUnk70, TINT a_iUnk5C, TINT a_iUnk60, TFLOAT a_fWidth,
                 TFLOAT a_fHeight) __asm__("fn_7F1D3B0C");
    virtual TINT GetPlayerIndex();
    virtual TINT CreateItems();
    virtual const TCHAR *GetPictureName() { return "Danny"; }
    virtual const TWCHAR *GetTitle();
};

class TUnk7F1D3AD0 : public TUnk7F1D08E0 {
public:
    TUnk7F1D3AD0(TINT a_iUnk6C, TINT a_iUnk70, TINT a_iUnk5C, TINT a_iUnk60, TFLOAT a_fWidth,
                 TFLOAT a_fHeight) __asm__("fn_7F1D3AD0");
    virtual TINT GetPlayerIndex();
    virtual TINT CreateItems();
    virtual const TCHAR *GetPictureName() { return "Timmy"; }
    virtual const TWCHAR *GetTitle();
};

class TUnk7F1D3B48 : public TUnk7F1D08E0 {
public:
    TUnk7F1D3B48(TINT a_iUnk6C, TINT a_iUnk70, TINT a_iUnk5C, TINT a_iUnk60, TFLOAT a_fWidth,
                 TFLOAT a_fHeight) __asm__("fn_7F1D3B48");
    virtual TINT GetPlayerIndex();
    virtual TINT CreateItems();
    virtual const TCHAR *GetPictureName() { return "Bob"; }
    // Removed by the linker; only its (empty) string stays in .rodata after
    // the four names.
    const TCHAR *UnkEmpty() TSTRIPPED;
    virtual const TWCHAR *GetTitle();
};

#endif
