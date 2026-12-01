#ifndef GAME_TUNK7F02FA7C_H
#define GAME_TUNK7F02FA7C_H

#include "toshi/Defines.h"
#include "game/TUnk800B7048.h"

// The singleton at lbl_801956BC: the controller button glyphs. It owns an
// array of four 0x18-byte entries allocated with TMalloc.

class TUnk7F2ABEBCEntry {
public:
    void Unk7F2ABEBC() __asm__("fn_7F2ABEBC");
    void Unk7F2ABEE8(TINT a_iUnk) __asm__("fn_7F2ABEE8");
    void Unk7F2ABFF0(TFLOAT a_fValue) __asm__("fn_7F2ABFF0");
    void Unk7F2AC0E0(TINT a_iValue) __asm__("fn_7F2AC0E0");
    void Unk7F2ABFA4(TINT a_iValue) __asm__("fn_7F2ABFA4");
    void Unk7F2ABF2C() __asm__("fn_7F2ABF2C");

    ~TUnk7F2ABEBCEntry() {}

    TINT m_i00;  // 0x0
    TINT m_i04;  // 0x4: nonzero when the button is bound
    TINT m_i08;  // 0x8
    TINT m_i0C;  // 0xC
    TINT m_i10;  // 0x10
    TINT m_i14;  // 0x14
};

class TUnk7F02FA7C {
public:
    TUnk7F02FA7C();
    ~TUnk7F02FA7C();

    TBOOL Unk7F02FAC8();
    void Unk7F02FB6C(TFLOAT a_fValue);
    void Unk7F02FBFC();
    void Unk7F02FC78(TINT a_iValue);
    void Unk7F02FCFC(TINT a_iValue);
    void *Unk7F02FDA0();
    TBOOL Unk7F02FE44(TUINT a_iIndex, const TUnk800B7048Float **a_ppSounds, TINT *a_pCount);

    static TUnk7F02FA7C *ms_pSingleton; // lbl_801956BC, this unit's .sdata

    TUnk7F2ABEBCEntry *m_pEntries; // 0x00: four entries (new[] cookie before them)
    TINT m_iCount;               // 0x04
    TINT m_iFlags;               // 0x08
};

#endif
