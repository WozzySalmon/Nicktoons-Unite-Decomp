#ifndef GAME_TUNK7F1E4F50_H
#define GAME_TUNK7F1E4F50_H

#pragma interface

#include "toshi/Defines.h"

// The 0x44-byte keyframed value used by ACrystal (two of them, at 0x100 and
// 0x144). Its code is in game/Unk7F1E4F50.cpp, which is not decompiled yet:
// the entries are 0xC-byte records of (value, time, comparison flag), the
// count is at 0x30, the minimum at 0x34, the current value at 0x38 and the
// cursor at 0x3C. The vtable pointer at 0x40 is that of the class's inline
// destructor (lbl_8009BD18, one slot). The names are the functions' addresses.
// The vtable and the out-of-line destructor (fn_7F1E50A8) are in that unit,
// while ACrystalFireCrack inlines the destructor: #pragma interface gives
// both (that unit will need `#pragma implementation`).
class TUnk7F1E4F50 {
public:
    TUnk7F1E4F50(TFLOAT a_fMinimum) __asm__("fn_7F1E4F50");
    virtual ~TUnk7F1E4F50() {}

    void Unk7F1E4F90(TFLOAT a_fValue, TFLOAT a_fTime) __asm__("fn_7F1E4F90");
    void Unk7F1E5010() __asm__("fn_7F1E5010");
    void Unk7F1E5038() __asm__("fn_7F1E5038");
    void Unk7F1E504C(TFLOAT a_fDelta) __asm__("fn_7F1E504C");

    TUINT8 m_aUnk00[0x34];   // 0x00: the keyframe records and the count
    TFLOAT m_fUnk34;         // 0x34
    TFLOAT m_fUnk38;         // 0x38: the current value
    TUINT32 m_uiUnk3C;       // 0x3C: the cursor
};

#endif
