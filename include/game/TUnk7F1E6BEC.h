#ifndef GAME_TUNK7F1E6BEC_H
#define GAME_TUNK7F1E6BEC_H

#include "toshi/Defines.h"
#include "toshi/TPString8.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/TUnk7F1DFF10.h"

// The missile's 0xC0-byte helper at projectile +0x80: a TUnk7F1DFF10 base,
// the pooled string at +0xA8, the effect at +0xAC that Unk7F1E6BA4 reads,
// and a vtable at +0xB0 whose slot is fn_7F1E6BEC. Its constructor is
// fn_7F1E69A4; the other functions belong to this class, not to free
// functions taking a void *.
class TUnk7F1E6BEC : public TUnk7F1DFF10 {
public:
    TUnk7F1E6BEC(TINT a_iUnk1, TINT a_iUnk2, void *a_pUnk1, void *a_pUnk2,
                 TINT a_iUnk3, void *a_pUnk3, TFLOAT a_fUnk) __asm__("fn_7F1E69A4");

    void Unk7F1E6A30(TINT a_iFlags) __asm__("fn_7F1E6A30");
    void Unk7F1E6A38(const TVector4 &a_rPos, TINT a_iUnk, TFLOAT a_fUnk) __asm__("fn_7F1E6A38");
    void Unk7F1E6BA4() __asm__("fn_7F1E6BA4");
    virtual ~TUnk7F1E6BEC();

    TUINT8 m_aUnk74[0x34];      // 0x74..0xA7
    TPString8 m_strUnkA8;       // 0xA8
    TUnk7F22CE90 *m_pEffectAC;  // 0xAC
    // 0xB0..0xBF: an embedded object whose own vtable pointer is at 0xB0
    // (the base's vtable pointer is at 0x70). Not declared yet.
    TUINT8 m_aUnkB0[0x10];      // 0xB0..0xBF
};

#endif
