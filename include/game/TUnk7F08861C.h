#ifndef GAME_TUNK7F08861C_H
#define GAME_TUNK7F08861C_H

#include "toshi/Defines.h"

class ANTWorldEntity;

// The base of the five player components (APlayerEntity's constructor builds
// them with fn_7F0895D8, fn_7F087F70, fn_7F08A78C, fn_7F0899C0 and
// fn_7F08B260, each followed by fn_7F08875C): 0x3C bytes with the vtable at
// 0x38. Its constructor is fn_7F08861C. Each component picks, for the
// entity it belongs to, the best targets (up to Unk8() of them). Slots 3, 4
// and 10 are pure. The names are guesses from the code.
class TUnk7F08861C {
public:
    TUnk7F08861C(ANTWorldEntity *a_pOwner) __asm__("fn_7F08861C");
    virtual ~TUnk7F08861C();

    // fn_7F089508: returns the owner.
    virtual ANTWorldEntity *GetOwner() __asm__("fn_7F089508");
    virtual TINT Unk3() = 0;
    virtual void *Unk4() = 0;
    // fn_7F089510 returns 2.
    virtual TINT Unk5() __asm__("fn_7F089510");
    // fn_7F089518 returns 0.
    virtual TINT Unk6() __asm__("fn_7F089518");
    // fn_7F089520 returns 5.
    virtual TINT Unk7() __asm__("fn_7F089520");
    // fn_7F089528 returns Unk7().
    virtual TINT Unk8() __asm__("fn_7F089528");
    // fn_7F08955C returns a float constant.
    virtual TFLOAT Unk9() __asm__("fn_7F08955C");
    virtual TINT Unk10(ANTWorldEntity &a_rTarget) = 0;

    // fn_7F0892D8: the second player (lbl_80195D14's 0x4). The four
    // functions fn_7F0892CC to fn_7F0892F0 ignore this.
    ANTWorldEntity *Unk7F0892D8() __asm__("fn_7F0892D8");

    ANTWorldEntity *m_pOwner;           // 0x00
    TUINT8 m_aUnk04[0x18];              // 0x04..0x1B: a dynamic vector of 8-byte entries (vtable lbl_80055B08 at 0x18)
    TINT m_iUnk1C;                      // 0x1C: count - 1 of the five entries below
    void *m_apUnk20[5];                 // 0x20..0x33
    TINT m_iUnk34;                      // 0x34
};

#endif
