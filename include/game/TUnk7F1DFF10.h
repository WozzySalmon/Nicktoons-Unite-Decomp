#ifndef GAME_TUNK7F1DFF10_H
#define GAME_TUNK7F1DFF10_H

#include "toshi/Defines.h"
#include "toshi/TPString8.h"
#include "toshi/TVector4.h"
#include "game/TUnk7F1E6E18.h"

class AParticle;

// The base of the missile's 0xC0-byte helper at +0x80 (TUnk7F1E6BEC): a burst
// effect (the TUnk7F1E6E18 at 0x20, whose vtable pointer is at 0x70) and the
// values of the shot it lays out. It has no virtual functions: its
// destructor (fn_7F1DFFAC, renamed in symbols.txt) stores the effect's
// vtable at 0x70, releases its pooled name and frees the object when bit 0
// of the flag is set. The code is in game/Unk7F1DFF10.cpp.
class TUnk7F1DFF10 {
public:
    // r4 is the mask stored at 0x1C, r5 the effect's pooled name and f1 the
    // value stored at 0x84.
    TUnk7F1DFF10(TINT a_iMask, const TPString8 &a_rName, TFLOAT a_fUnk) __asm__("fn_7F1DFF10");
    ~TUnk7F1DFF10();
    // Starts the shot (a ray cast down from the position lays the effect on
    // the floor); the derived helper calls it with its owner and the
    // particle it made.
    void Unk7F1E0024(void *a_pEntity, AParticle *a_pParticle, TINT a_iUnk1, const TVector4 &a_rPosition,
                     TINT a_iUnk2, TFLOAT a_fUnk1, TFLOAT a_fUnk2, TFLOAT a_fUnk3, TFLOAT a_fUnk4) __asm__("fn_7F1E0024");
    // Advances the shot; TFALSE when it has ended (fn_7F1E03A8).
    TBOOL Unk7F1E03A8() __asm__("fn_7F1E03A8");

    TUINT8 m_aUnk00[0x20];   // 0x00..0x1F
    TUnk7F1E6E18 m_oUnk20;   // 0x20..0x73
    TUINT8 m_aUnk74[0x2C];   // 0x74..0x9F
};

#endif
